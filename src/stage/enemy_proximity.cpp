#include "enemy.h"
#include "screen.h"

void turnAwayFromTarget(Actor *actor)
{
    float angle, rate;
    if (!actor->enemyTarget)
        return;
    angle = headingTo(&actor->position, &actor->enemyTarget->position) - actor->lighting.rotation.y;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    if (gameFlags & Timing50Hz)
        rate = 0.1f * 1.2f;
    else
        rate = 0.1f;
    actor->lighting.rotation.y += angle * rate;
}

int glancingContact(Actor *actor)
{
    Vec4 angles;
    directionAngles(&angles, &actor->contactNormal);
    if (3.1415927f - absoluteValue(wrapAngle(angles.y - actor->lighting.rotation.y)) > 0.5f)
        return 1;
    return 0;
}

// Each player gets the three closest contenders. Carry the displaced
// actor down the list. A tie leaves the current slot alone, so a
// displaced actor can move behind another actor at the same distance.
int rankNearbyEnemy(Actor *actor)
{
    int i, playerId;
    int active = 0;
    Actor *entry;
    entry = actor->enemyTarget;
    playerId = entry->playerIndex;
    if (actor->flags9c)
        return 1;
    i = 0;
    do {
        if (!stageActors.nearbyEnemies[playerId][i])
            continue;
        if (actor->actorIndex == stageActors.nearbyEnemies[playerId][i]->actorIndex)
            return 1;
    } while (++i < 3);
    i = 0;
    do {
        entry = stageActors.nearbyEnemies[playerId][i];
        if (entry) {
            if (entry->targetDistance < 0)
                entry->targetDistance = 100000.0f;
            if (entry->targetDistance > actor->targetDistance) {
                stageActors.nearbyEnemies[playerId][i] = actor;
                active = 1;
                actor = entry;
            }
        } else {
            stageActors.nearbyEnemies[playerId][i] = actor;
            return 1;
        }
    } while (++i < 3);
    return active;
}
