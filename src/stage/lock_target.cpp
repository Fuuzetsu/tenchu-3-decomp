#include "actor_contact.h"
#include "actor_fall.h"
#include "body_list.h"
#include "item_use.h"
#include "screen.h"

void updatePlayerLockOn(Actor *actor)
{
    struct {
        Actor *target;
        float frontRange, sideRange, backRange;
        float angle;
        Actor *front, *side, *back;
        int index;
        float distance;
    } s;
    switch (actor->lockPhase) {
    case 0:
        if (actor->stateFlags & 0x200) {
            actor->lockTarget = 0;
            break;
        }
        if (actor->buttons & RightTrigger) {
            s.target = 0;
            s.front = s.side = s.back = 0;
            s.frontRange = s.sideRange = s.backRange = 360000;
            if (stageActors.alertLevel == 8) {
                for (s.index = 0; s.index < actorBodyCount; ++s.index) {
                    s.target = (Actor *)actorBodies[s.index];
                    if (!wallTargetInRange(actor, s.target, &s.distance, 360000))
                        continue;
                    s.angle = headingFromOffset(s.target->position.x - actor->position.x,
                                                s.target->position.z - actor->position.z);
                    s.angle = absoluteValue(wrapAngle(s.angle - actor->rotation.y));
                    if (s.angle <= 1.0471976f) {
                        if (s.distance < s.frontRange) {
                            s.frontRange = s.distance;
                            s.front = s.target;
                        }
                    } else if (s.angle <= 2.0943952f) {
                        if (s.distance < s.sideRange) {
                            s.sideRange = s.distance;
                            s.side = s.target;
                        }
                    } else {
                        if (s.distance < s.backRange) {
                            s.backRange = s.distance;
                            s.back = s.target;
                        }
                    }
                }
                if (s.front)
                    actor->lockTarget = s.front;
                else if (s.side)
                    actor->lockTarget = s.side;
                else
                    actor->lockTarget = s.back;
            }
            switch (currentStage) {
            case 10: case 11: case 12: case 13: case 14: case 15:
                s.target = (Actor *)playerBodies[!actor->playerIndex];
                if (wallTargetInRange(actor, s.target, &s.distance, 360000))
                    actor->lockTarget = s.target;
            }
            if (actor->lockTarget)
                ++actor->lockPhase;
        }
        break;
    case 1:
        if (!(actor->buttons & RightTrigger)) {
            actor->lockTarget = 0;
            actor->lockPhase = 0;
            break;
        }
        if (!wallTargetInRange(actor, actor->lockTarget, &s.distance, 810000)) {
            actor->lockTarget = 0;
            actor->lockPhase = 0;
        }
    }
}

int turnToLockTarget(Actor *actor, float rate)
{
    int result = 0;
    float angle;
    if (!isPlayerActor(actor))
        return result;
    if (!(actor->buttons & RightTrigger))
        return result;
    if (actor->lockTarget) {
        if (gameFlags & Timing50Hz)
            rate *= 1.2f;
        angle = headingFromOffset(actor->lockTarget->position.x - actor->position.x,
                                  actor->lockTarget->position.z - actor->position.z);
        angle = wrapAngle(angle - actor->rotation.y);
        result = absoluteValue(angle) <= rate ? 2 : 1;
        if (angle < 0.0f) {
            if (angle < -rate)
                angle = -rate;
        } else if (angle > 0.0f) {
            if (angle > rate)
                angle = rate;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + angle);
    }
    return result;
}

// Warp aiming reports the same alignment states as ordinary lock-on,
// but the tolerance only affects the result. Apply the full turn.
int aimAtLockTarget(Actor *actor, float tolerance, float *heading, const Vec4 *origin)
{
    int result = 0;
    float angle;
    if (!isPlayerActor(actor))
        return result;
    if (!(actor->buttons & RightTrigger))
        return result;
    if (actor->lockTarget) {
        angle = headingFromOffset(actor->lockTarget->position.x - origin->x,
                                  actor->lockTarget->position.z - origin->z);
        angle = wrapAngle(angle - *heading);
        result = absoluteValue(angle) <= tolerance ? 2 : 1;
        *heading = wrapAngle(*heading + angle);
    }
    return result;
}
