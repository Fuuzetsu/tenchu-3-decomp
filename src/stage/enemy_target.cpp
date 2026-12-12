#include "enemy.h"
#include "linkage.h"
#include "model_draw.h"
#include "screen.h"

DATA_SECTION unsigned activeEnemyVolumes = 0;

int checkEnemyTarget(Actor *actor)
{
    unsigned state = 0;
    state = actorState(actor->enemyTarget);
    if (!(state & 0x80000000))
        return 0;
    if (actor->targetDistance <= actor->type->sightRange && (actor->combatFlags & TargetVisible))
        return 1;
    return 0;
}

int checkEnemyLight(Actor *actor)
{
    int active = 0;
    StageLighting *bank = 0;
    VolumePreset *source = 0;
    Vec4 position;
    float dist;
    int id;
    bank = &stageLighting[currentStage];
    if (bank->volumes) {
        source = bank->volumes;
        for (id = 0; id < bank->volumeCount; ++id) {
            if ((1u << id) & activeEnemyVolumes) {
                position.x = source->x;
                position.y = source->y;
                position.z = source->z;
                position.w = 1.0f;
                dist = distanceXZ(&position, &actor->position);
                if (dist <= source->radius) {
                    actor->combatFlags |= 4;
                    actor->behaviorPhase = 0;
                    active = 1;
                }
            }
            ++source;
        }
        if (inLightVolume(&actor->position))
            actor->combatFlags |= InLightVolume;
        else
            actor->combatFlags &= ~InLightVolume;
    }
    return active;
}

Actor *nearestActiveEnemy(Actor *actor, float radius)
{
    Actor *enemy = 0;
    Actor *match = 0;
    float distance = 0.0f;
    float limit = 3.40282e38f;
    float limitSquared = radius * radius;
    int k;
    k = 0;
    do {
        enemy = stageActors.actors[k];
        if (enemy && (enemy->flags & ActorReady)) {
            if (enemy == actor)
                continue;
            if ((enemy->stateFlags & 0x80) || (enemy->stateFlags & 0x8000))
                continue;
            distance = distanceSquared(&actor->position, &enemy->position);
            if (distance > limitSquared)
                continue;
            if (distance <= limit) {
                limit = distance;
                match = enemy;
            }
        }
    } while (++k < stageActors.count);
    if (match == actor)
        return 0;
    return match;
}

void selectEnemyTarget(Actor *actor)
{
    struct {
        float firstDistance;
        Actor *target;
        int unused;
        float radius, secondDistance;
        int slot;
        float stageDistance;
        int side;
    } s;
    s.target = actor->enemyTarget;
    s.unused = 0;
    if (gameFlags & SplitScreen) {
        if (!(actor->combatFlags & TargetVisible)) {
            if (currentStage != 24) {
                actor->enemyTarget = playerActors[((actor->actorIndex + renderFrame) & 32) >> 5];
            } else {
                s.slot = (actor->actorIndex + renderFrame) % 3;
                if (s.slot > 1)
                    actor->enemyTarget = stageActors.actors[0];
                else
                    actor->enemyTarget = playerActors[s.slot];
            }
        } else {
            if (actor->alertState != 8)
                return;
            s.side = s.target->playerIndex;
            if (currentStage != 24) {
                if (!actor->flags9c && actor->lighting.modelId != 71) {
                    if (actor->playerDistance[s.side & 1] > actor->playerDistance[(s.side + 1) & 1])
                        s.target = playerActors[(s.side + 1) & 1];
                    else
                        s.target = playerActors[s.side & 1];
                    actor->enemyTarget = s.target;
                } else {
                    s.radius = actor->lighting.modelId != 71 ? 800.0f : 900.0f;
                    actor->enemyTarget = nearestActiveEnemy(actor, s.radius);
                    if (!actor->enemyTarget)
                        actor->enemyTarget = playerActors[0];
                }
            } else {
                s.stageDistance = horizontalDistanceSquared(&stageActors.actors[0]->position, &actor->position);
                s.firstDistance = horizontalDistanceSquared(&playerActors[0]->position, &actor->position);
                s.secondDistance = horizontalDistanceSquared(&playerActors[1]->position, &actor->position);
                // The comparison uses 600 directly against squared XZ distance.
                if (s.stageDistance < 600.0f) {
                    actor->enemyTarget = stageActors.actors[0];
                    return;
                }
                if (s.stageDistance < s.firstDistance) {
                    if (s.stageDistance < s.secondDistance)
                        actor->enemyTarget = stageActors.actors[0];
                    else
                        actor->enemyTarget = playerActors[1];
                } else if (s.firstDistance < s.secondDistance) {
                    actor->enemyTarget = playerActors[0];
                } else {
                    actor->enemyTarget = playerActors[1];
                }
            }
        }
    } else {
        if (!actor->flags9c && actor->lighting.modelId != 71) {
            actor->enemyTarget = playerActors[0];
            return;
        }
        s.radius = actor->lighting.modelId != 71 ? 800.0f : 900.0f;
        actor->enemyTarget = nearestActiveEnemy(actor, s.radius);
        if (!actor->enemyTarget)
            actor->enemyTarget = playerActors[0];
    }
}
