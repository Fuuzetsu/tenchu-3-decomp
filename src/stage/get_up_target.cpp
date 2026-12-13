#include "actor_fall.h"
#include "body_list.h"
#include "item_use.h"
#include "knockdown.h"
#include "screen.h"

Actor *closerGetUpTarget(Actor *actor, Actor *target, float *limit)
{
    Actor *found = 0;
    float dist;
    if (wallTargetInRange(actor, target, &dist, 360000)) {
        if (dist < *limit) {
            *limit = dist;
            found = target;
        }
    }
    return found;
}

Actor *findGetUpTarget(Actor *actor)
{
    Actor *found = 0;
    Actor *candidate = 0;
    float limit = 360000;
    float dist;
    int i;
    if (isVersusStage()) {
        candidate = (Actor *)(actor->playerIndex == 1 ? playerBodies[0] : playerBodies[1]);
        if (wallTargetInRange(actor, candidate, &dist, 360000))
            found = closerGetUpTarget(actor, candidate, &limit);
    }
    if (!found) {
        for (i = 0; i < actorBodyCount; ++i) {
            candidate = (Actor *)actorBodies[i];
            // A later in-range candidate can clear the result even when farther away.
            if (wallTargetInRange(actor, candidate, &dist, 360000))
                found = closerGetUpTarget(actor, candidate, &limit);
        }
    }
    return found;
}

void faceGetUpTarget(Actor *actor, Actor *target, float step)
{
    float angle;
    if (target) {
        if (gameFlags & Timing50Hz)
            step *= 1.2f;
        angle = headingFromOffset(target->position.x - actor->position.x, target->position.z - actor->position.z);
        angle = wrapAngle(angle - actor->rotation.y);
        if (angle < 0) {
            if (angle < -step)
                angle = -step;
        } else if (angle > 0) {
            if (angle > step)
                angle = step;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + angle);
    }
}

void approachEnemyHeading(Actor *actor, float limit)
{
    float angle, rate;
    if (!actor->enemyTarget)
        return;
    angle = headingTo(&actor->enemyTarget->position, &actor->position);
    if (absoluteValue(angle - actor->lighting.rotation.y) < limit) {
        angle -= actor->lighting.rotation.y;
        if (angle > 3.1415927f)
            angle -= 6.2831855f;
        else if (angle < -3.1415927f)
            angle += 6.2831855f;
        if (gameFlags & Timing50Hz)
            rate = 0.1f * 1.2f;
        else
            rate = 0.1f;
        actor->lighting.rotation.y = wrapAngle(angle * rate + actor->lighting.rotation.y);
    }
}
