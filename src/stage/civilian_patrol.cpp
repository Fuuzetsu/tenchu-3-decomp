#include "actor_events.h"
#include "civilian.h"
#include "model_draw.h"
#include "screen.h"

unsigned wanderCivilian(Actor *actor)
{
    unsigned buttons = 0;
    float height;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->combatFlags &= ~ForwardPathBlocked;
            if (!checkForwardPath(actor, 180.0f, 0)) {
                actor->behaviorFrame = 0;
                if (randomBelow(100) > 75) {
                    buttons = 0x8000000;
                    break;
                }
            }
            if (randomBelow(100) > 80) {
                actor->behaviorTimer = randomBelow(23) + 45;
                actor->behaviorInput = (randomInt() & 1 ? Left : Right) | Up;
                actor->behaviorPhase = 10;
                break;
            }
            actor->behaviorTimer = randomBelow(120) + 60;
            break;
        case 1:
            if (actor->behaviorTimer-- > 0) {
                if (!(actor->behaviorTimer & 3)) {
                    if (!checkForwardPath(actor, 100.0f, 0))
                        buttons = Up;
                    else {
                        actor->behaviorTimer = randomBelow(23) + 25;
                        actor->behaviorInput = randomInt() & 1 ? Left : Right;
                        actor->behaviorPhase = 10;
                        break;
                    }
                } else {
                    buttons = Up;
                }
            } else {
                actor->behaviorPhase = 0;
            }
            if (actor->flags & MovementBlocked) {
                if ((actor->enemyFlags & 1) && !(actor->combatFlags & InhibitAutoJump)) {
                    height = actor->position.y - floorHeightAhead(actor, 120.0f);
                    if (height >= 50.0f && height <= 340.0f) {
                        buttons |= ButtonA;
                        break;
                    }
                }
                actor->behaviorTimer = gameFlags & Timing50Hz
                    ? (randomBelow(23) + 45) * 50 / 60 : randomBelow(23) + 45;
                actor->behaviorInput = (randomInt() & 1 ? Left : Right) | buttons;
                actor->behaviorPhase = 10;
                break;
            }
            break;
        case 2:
            if (actor->behaviorTimer-- < 0)
                actor->behaviorPhase = 0;
            break;
        case 10:
            if (actor->behaviorTimer-- > 0) {
                buttons = actor->behaviorInput;
                if (actor->flags & MovementBlocked)
                    ++actor->behaviorTimer;
            } else {
                actor->behaviorPhase = 0;
            }
            break;
        case 20:
            if (actor->behaviorTimer-- > 0) {
                buttons = 0;
            } else {
                actor->behaviorTimer = randomBelow(20) + 45;
                playModelChannel(&actor->lighting, 1, 2, 1);
                actor->behaviorPhase = 10;
            }
        }
    }

    if (checkEnemyTarget(actor)) {
        actor->combatFlags |= 32;
        actor->behaviorPhase = 0;
        return buttons;
    }
    // Alternate object and body scans, staggering them by actor index.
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
    if (!(actor->combatFlags & ChangingMovement)) {
        if (actor->combatFlags & PlayerContact) {
            turnTowardTarget(actor);
            actor->alertState = 8;
            buttons = LeftThumb;
            actor->behaviorPhase = 0;
            playActorVoice(actor, 0);
            goto done;
        }
        if (actor->combatFlags & OtherActorContact) {
            // Both durations consume a random number. The second replaces the first.
            actor->behaviorTimer = randomBelow(45) + 23;
            actor->behaviorInput = randomInt() & 1 ? Left : Right;
            actor->behaviorTimer = randomBelow(60) + 120;
            playModelChannel(&actor->lighting, 1, 0, 1);
            actor->behaviorPhase = 20;
        }
        if (!(actor->combatFlags & ChangingMovement)) {
            if (stageActors.alertLevel == 8) {
                buttons = LeftThumb;
                if (actor->combatFlags & TargetVisible)
                    actor->alertState = 8;
                else
                    actor->alertState = 2;
                actor->behaviorPhase = 0;
                actor->behaviorTimer = 0;
                playActorVoice(actor, 0);
            } else if (actor->combatFlags & TargetVisible) {
                actor->alertState = 4;
                actor->behaviorPhase = 0;
            }
        }
    }
done:
    return buttons;
}
