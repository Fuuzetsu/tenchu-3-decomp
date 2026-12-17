#include "actor_events.h"
#include "enemy.h"
#include "model_draw.h"
#include "screen.h"

void rememberEnemyTarget(Actor *actor)
{
    if ((actor->alertState & 8) && (actor->combatFlags & TargetVisible)) {
        copyVector(&actor->routeTarget, &actor->enemyTarget->position);
        actor->combatFlags |= HasSearchPoint;
    }
}

void playEnemyAmbient(Actor *actor)
{
    switch (actor->lighting.modelId) {
    case 19: case 43:
        if (!(renderFrame % 100))
            playActorSound(3202, actor);
        break;
    case 44:
        if (!(renderFrame % 120))
            playActorSound(3228, actor);
    }
}

int checkEnemyNoise(Actor *actor)
{
    StageActors *source = &stageActors;
    int i;
    float delta;
    if (actor->alertState != 16 && actor->alertState != 8) {
        if (actor->stateFlags & 0x24489bc4)
            return 0;
        if (!stageActors.groupActive[actor->enemyMode]) {
            i = 0;
            do {
                if (source->noiseActive[i]) {
                    delta = absoluteValue(horizontalDistanceSquared(&actor->position, &source->noisePosition[i]));
                    if (delta <= source->noiseRangeSquared[i]) {
                        actor->combatFlags |= RecoverMovement;
                        actor->enemyFlags |= RestartAtNearest;
                        if (actor->commandId != 14) {
                            if (actor->alertState != 2) {
                                actor->behaviorPhase = 0;
                                actor->behaviorTimer = 0;
                            } else {
                                actor->behaviorTimer = gameFlags & Timing50Hz
                                    ? (randomBelow(120) + 480) * 50 / 60 : randomBelow(120) + 480;
                            }
                            actor->alertState = 2;
                            copyVector(&actor->routeTarget, &source->noisePosition[i]);
                            playActorVoice(actor, 0);
                        } else {
                            actor->alertState = 2;
                            actor->behaviorTimer = 0;
                            actor->combatFlags |= TurnOnLoss;
                            actor->combatFlags |= 0x8000;
                            if (actor->behaviorPhase < 200) {
                                if (actor->animation != 196 && actor->animation != 198)
                                    actor->behaviorPhase = 0;
                                else
                                    actor->behaviorPhase = 200;
                            }
                        }
                        return 1;
                    }
                }
            } while (++i < 4);
        }
    }
    return 0;
}

int facingTarget(Actor *actor, float limit)
{
    int facing = 0;
    float angle, delta;
    if (!actor->enemyTarget)
        return facing;
    angle = headingTo(&actor->enemyTarget->position, &actor->position);
    delta = absoluteValue(wrapAngle(angle - actor->lighting.rotation.y));
    if (delta < limit)
        return 1;
    return facing;
}

void turnTowardTarget(Actor *actor)
{
    float angle, rate;
    if (!actor->enemyTarget)
        return;
    angle = headingTo(&actor->enemyTarget->position, &actor->position) - actor->lighting.rotation.y;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    if (gameFlags & Timing50Hz)
        rate = 0.1f * 1.2f;
    else
        rate = 0.1f;
    actor->lighting.rotation.y = angle * rate + actor->lighting.rotation.y;
}

void aimAtTarget(Actor *actor, const Vec4 *target)
{
    Vec4 direction;
    int track = 0;
    float angle;
    track = facingTarget(actor, 1.5707964f);
    if (track && actor->alertState == 8
        && ((actor->combatFlags & TargetVisible) || (enemyMode && enemyMode != 3))
        && !(actor->stateFlags & 0x16081040)) {
        angle = headingTo(target, &actor->position);
        anglesBetween(&direction, target, &actor->stagePosition);
    } else {
        angle = actor->lighting.rotation.y;
        direction.x = 0.0f;
    }
    angle -= actor->lighting.rotation.y;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    // Limit yaw to 50 degrees either way and pitch to -30 through 25.
    if (angle > 0.87266463f)
        angle = 0.87266463f;
    else if (angle < -0.87266463f)
        angle = -0.87266463f;
    actor->lighting.lookYaw += wrapAngle(0.0f - angle - actor->lighting.lookYaw) * 0.08f;
    if (direction.x > 0.43633232f)
        direction.x = 0.43633232f;
    else if (direction.x < -0.52359879f)
        direction.x = -0.52359879f;
    actor->lighting.lookPitch += wrapAngle(direction.x - actor->lighting.lookPitch) * 0.08f;
}
