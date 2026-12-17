#include "enemy_behavior.h"
#include "model_draw.h"

int checkPatrolInterrupts(Actor *actor)
{
    if (checkEnemyTarget(actor)) {
        actor->combatFlags |= FollowingTarget;
        actor->behaviorPhase = 0;
        return 1;
    }
    if (checkEnemyLight(actor)) {
        actor->behaviorPhase = 0;
        return 1;
    }
    if (itemEffectActive()) {
        switch (actor->lighting.modelId) {
        case 41: case 47: case 48: case 49: case 50:
        case 55: case 56: case 57: case 58:
            break;
        default:
            actor->combatFlags |= ReactingToItem;
            actor->behaviorPhase = 0;
            return 1;
        }
    }
    if (!((actor->actorIndex + renderFrame) & 31)) {
        if ((actor->actorIndex + renderFrame) & 32) {
            if (findNearbyObject(&actor->routeTarget, actor)) {
                actor->combatFlags |= FoundObject;
                actor->behaviorPhase = 0;
            }
        } else {
            if (findNearbyFallen(&actor->routeTarget, actor)) {
                actor->combatFlags |= FoundFallen;
                actor->behaviorPhase = 0;
            }
        }
    }
    return 0;
}

void tryEnemyItemAtRange(Actor *actor)
{
    int i;
    int code = -1;
    // The first eligible slot wins, even when its count is zero.
    for (i = 0; i < MaxCarriedTypes; ++i) {
        if (actor->health <= actor->maxHealth * 0.3 && actor->bag.slots[i].item == 3) {
            code = 10003;
            break;
        }
        if (actor->bag.slots[i].item == 5) {
            code = 10005;
            break;
        }
        if (actor->bag.slots[i].item == 6) {
            code = 10006;
            break;
        }
    }
    if (code < 0)
        return;
    if (actor->targetDistance >= 500.0f && actor->bag.slots[i].count) {
        if (turnToFaceTarget(actor, 0.08726647f)) {
            actor->enemyItemCode = code;
            useEnemyItem(actor);
        }
    }
}

int holdEnemyPosition(Actor *actor)
{
    float distance = 0.0f;
    if (((actor->enemyFlags >> 2) & 3) > 1) {
        distance = horizontalDistanceSquared(&actor->enemyTarget->position, &actor->homePosition);
        if (distance > actor->homeRadiusSquared) {
            turnTowardTarget(actor);
            tryEnemyItemAtRange(actor);
            return 1;
        }
    } else if (!((actor->enemyFlags >> 2) & 3)) {
        turnTowardTarget(actor);
        tryEnemyItemAtRange(actor);
        return 1;
    }
    return 0;
}

int canEngageTarget(Actor *actor)
{
    Actor *enemy = 0;
    float delta = 0.0f;
    unsigned actionState = 0;
    float distance;
    if (!rankNearbyEnemy(actor)) {
        actor->behaviorPhase = 0;
        actor->alertState = 2;
        actor->behaviorTimer = 0;
        return 0;
    }
    if (waitOnRestrictedGround(actor)) {
        if (!(actor->combatFlags & TargetVisible)) {
            actor->behaviorPhase = 0;
            actor->alertState = 2;
            actor->behaviorTimer = 0;
        }
        if (!actor->flags9c)
            tryEnemyItemAtRange(actor);
        if (actor->behaviorTimer > 60)
            actor->behaviorTimer = 0;
        return 0;
    }
    if (actor->enemyTarget) {
        enemy = actor->enemyTarget;
        switch (enemy->action) {
        case 38: case 40: case 42: case 44: case 46:
            return 0;
        }
        actionState = actorState(enemy);
        if ((actionState & 0x80) || (actionState & 0x8000))
            return 0;
        if (actor->flags9c) {
            if (actor->enemyTarget->playerIndex < 2)
                return 0;
            distance = actor->lighting.modelId != 71 ? 800.0f : 900.0f;
            if (actor->targetDistance >= distance)
                return 0;
        }
    }
    return 1;
}
