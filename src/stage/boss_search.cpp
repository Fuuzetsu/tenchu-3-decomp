#include "actor_events.h"
#include "enemy_responses.h"
#include "screen.h"

unsigned bossSearchArea(Actor *actor)
{
    unsigned buttons = 0;
    float angle, delta;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorTimer = gameFlags & Timing50Hz
                ? (randomBelow(120) + 600) * 50 / 60 : randomBelow(120) + 600;
            actor->obstacleTimer = 0;
            actor->routeStep = 0;
            actor->behaviorInput = 0;
            ++actor->behaviorPhase;
        case 1:
            turnTowardTarget(actor);
            if ((actor->combatFlags & (TargetVisible | PlayerContact)) && rankNearbyEnemy(actor)) {
                playActorVoice(actor, 1);
                setEnemyAlert(actor, 8);
                actor->combatFlags &= ~HasSearchPoint;
                actor->behaviorPhase = 0;
                break;
            }
            if (actor->combatFlags & HasSearchPoint) {
                buttons = Up;
                angle = headingTo(&actor->routeTarget, &actor->position);
                if (turnInput(actor, angle) & Right)
                    buttons |= Right;
                else
                    buttons |= Left;
            } else {
                // The selected movement begins on the frame after the roll.
                if (actor->routeStep-- <= 0) {
                    switch (randomBelow(5)) {
                    default:
                        actor->behaviorInput = 0;
                        actor->routeStep = gameFlags & Timing50Hz
                            ? (randomBelow(60) + 10) * 50 / 60 : randomBelow(60) + 10;
                        break;
                    case 1:
                        actor->behaviorInput = BlackButton | Up;
                        actor->routeStep = gameFlags & Timing50Hz
                            ? (randomBelow(180) + 180) * 50 / 60 : randomBelow(180) + 180;
                        break;
                    case 2:
                        actor->behaviorInput = BlackButton | Down;
                        actor->routeStep = gameFlags & Timing50Hz
                            ? (randomBelow(90) + 90) * 50 / 60 : randomBelow(90) + 90;
                    }
                } else {
                    buttons = actor->behaviorInput;
                }
            }
            if (actor->flags & MovementBlocked) {
                if (glancingContact(actor))
                    break;
                if (++actor->obstacleTimer > 90) {
                    actor->combatFlags &= ~HasSearchPoint;
                    if (!(actor->combatFlags & InhibitAutoJump)) {
                        delta = actor->position.y - floorHeightAhead(actor, 120.0f);
                        if (delta >= 50.0f && delta <= 340.0f) {
                            if (!(buttons & Down))
                                buttons |= ButtonA;
                            break;
                        }
                    }
                    if (randomInt() & 1)
                        actor->behaviorInput = randomInt() & 1 ? Left : Right;
                    else
                        actor->queuedInput = randomInt() & 1 ? 0x80000 : 0x40000;
                    actor->behaviorPhase = 5;
                    actor->obstacleTimer = gameFlags & Timing50Hz ? 50 : 60;
                    break;
                }
            } else {
                actor->obstacleTimer = 0;
            }
            break;
        case 2:
            break;
        case 5:
            if (--actor->obstacleTimer < 0)
                actor->behaviorPhase = 0;
            else
                buttons = actor->behaviorInput;
            break;
        default:
            actor->behaviorPhase = 0;
        }
    }
    return buttons;
}
