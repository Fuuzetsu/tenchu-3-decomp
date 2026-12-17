#include "actor_events.h"
#include "enemy_behavior.h"
#include "screen.h"

// Options allow a reaction to the player's aimed item, lateral
// movement and queued evasive actions, in that order of priority.
int respondToTargetAim(Actor *actor, float range, short timeout, int options)
{
    Actor *other = 0;
    Vec4 offset = {0, 0, 0, 1};
    float aim = 0.0f;
    int input = 0;
    if (actor->combatFlags & TargetVisible) {
        actor->lostTargetFrames = 0;
        if (actor->retreatState != 1)
            turnTowardTarget(actor);
        if (actor->behaviorPhase < 30) {
            other = actor->enemyTarget;
            if ((options & 1) && other->cameraMode >= 37 && other->cameraMode <= 40 &&
                (heldButtons[other->playerIndex] & ButtonY) && actor->targetDistance < range) {
                subtractPosition(&offset, &other->position, &actor->position);
                aim = relativeAngle(offset.x, offset.z, FLOAT_COMPONENT(other->rotation.y));
                if (absoluteValue(aim) > 1.4835299f) {
                    actor->behaviorPhase = 40;
                    return 0;
                }
                if (actor->targetDistance < 170.0f) {
                    if (randomBelow(100) > 80) {
                        actor->queuedInput = 0x20000;
                    } else {
                        actor->behaviorPhase = 35;
                        actor->lighting.rotation.y = headingTo(&other->position, &actor->position);
                        actor->behaviorTimer = gameFlags & Timing50Hz ? randomBelow(100) * 50 / 60 : randomBelow(100);
                        input = ButtonX;
                    }
                } else if (options & 2) {
                    actor->behaviorPhase = 30;
                    actor->behaviorTimer = gameFlags & Timing50Hz
                        ? (randomBelow(20) + 100) * 50 / 60 : randomBelow(20) + 100;
                    actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;
                } else if (options & 4) {
                    actor->behaviorPhase = 30;
                    actor->behaviorTimer = gameFlags & Timing50Hz
                        ? (randomBelow(20) + 100) * 50 / 60 : randomBelow(20) + 100;
                    actor->queuedInput = randomInt() & 1 ? 0x80000 : 0x40000;
                }
            }
        }
    } else if (actor->lostTargetFrames > timeout) {
        if (actor->combatFlags & HasSearchPoint) {
            actor->behaviorPhase = 50;
            actor->combatFlags &= ~HasSearchPoint;
        } else {
            actor->behaviorPhase = 0;
        }
        actor->alertState = 2;
        actor->behaviorTimer = 0;
        playActorVoice(actor, 2);
        input = -1;
    }
    return input;
}
