#include "actor_events.h"
#include "enemy_responses.h"
#include "screen.h"

#define APPROACH_TARGET()                                                        \
    buttons = Up;                                                                \
    angle = headingTo(&actor->enemyTarget->position, &actor->position);           \
    if (turnInput(actor, angle) & Right)                                          \
        buttons |= Right;                                                        \
    else                                                                         \
        buttons |= Left

unsigned guardWatchTarget(Actor *actor)
{
    unsigned buttons = 0;
    float angle, delta;
    switch (actor->behaviorPhase) {
    case 0:
        actor->behaviorTimer = gameFlags & Timing50Hz
            ? (randomBelow(20) + 360) * 50 / 60 : randomBelow(20) + 360;
        actor->commandCounter = 0;
        ++actor->behaviorPhase;
    case 1:
        if (actor->targetDistance < actor->alertRange) {
            actor->behaviorTimer = gameFlags & Timing50Hz ? 16 : 20;
            actor->combatFlags |= TargetVisible;
            ++actor->behaviorPhase;
            break;
        }
        if (--actor->behaviorTimer <= 0) {
            if (!(actor->combatFlags & TargetVisible)) {
                if (actor->combatFlags & TurnOnLoss) {
                    turnTowardTarget(actor);
                    actor->combatFlags &= ~TurnOnLoss;
                }
            } else {
                playActorVoice(actor, 0);
                setEnemyAlert(actor, 8);
                actor->combatFlags &= ~(TurnOnLoss | HasSearchPoint);
                buttons = LeftThumb;
                actor->behaviorPhase = 0;
                return buttons;
            }
        }
        break;
    case 2:
        actor->combatFlags |= TargetVisible;
        if (--actor->behaviorTimer <= 0) {
            playActorVoice(actor, 0);
            setEnemyAlert(actor, 8);
            actor->combatFlags &= ~(TurnOnLoss | HasSearchPoint);
            buttons = LeftThumb;
            actor->behaviorPhase = 0;
            copyVector(&actor->routeTarget, &actor->enemyTarget->position);
            actor->combatFlags |= HasSearchPoint;
            return buttons;
        }
    }

    if (checkEnemyTarget(actor)) {
        actor->combatFlags |= FollowingTarget;
        actor->behaviorPhase = 0;
        actor->alertState = 0;
        return buttons;
    }
    if (actor->combatFlags & TargetVisible) {
        switch ((actor->enemyFlags >> 4) & 3) {
        case 1:
            APPROACH_TARGET();
            break;
        case 2:
            if ((unsigned)actor->commandCounter++ > (actor->enemyFlags >> 16))
                break;
            APPROACH_TARGET();
        }
        if (!((actor->enemyFlags >> 1) & 1)) {
            if (actor->position.y - floorHeightAhead(actor, 120.0f) < -100.0f)
                buttons = 0;
        } else if (actor->combatFlags & RestrictedGround) {
            buttons = 0;
        }
        if (actor->flags & MovementBlocked) {
            if (actor->blockedFrames++ > 60) {
                delta = actor->position.y - floorHeightAhead(actor, 120.0f);
                if (!(actor->enemyFlags & 1)) {
                    if (delta >= 50.0f && delta <= 110.0f)
                        buttons |= ButtonA;
                } else if (!(actor->combatFlags & InhibitAutoJump)) {
                    if (delta >= 50.0f && delta <= 340.0f)
                        buttons |= ButtonA;
                }
            }
        } else {
            actor->blockedFrames = 0;
        }
    }

    if (stageActors.alertLevel == 8 && actor->targetDistance < 2000.0f) {
        if (!(actor->combatFlags & MovementChanging)) {
            buttons = LeftThumb;
            actor->behaviorPhase = 0;
            if (actor->combatFlags & TargetVisible) {
                setEnemyAlert(actor, 8);
                actor->combatFlags &= ~HasSearchPoint;
            } else {
                actor->alertState = 2;
            }
            actor->behaviorTimer = 0;
        }
    } else if (actor->combatFlags & (TargetVisible | TurnOnLoss)) {
        turnTowardTarget(actor);
    } else {
        actor->combatFlags &= ~TurnOnLoss;
        actor->alertState = 0;
        actor->behaviorPhase = 0;
        buttons = 0;
    }
    return buttons;
}

#undef APPROACH_TARGET
