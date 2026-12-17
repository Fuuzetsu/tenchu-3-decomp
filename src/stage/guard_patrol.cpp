#include "enemy_responses.h"
#include "screen.h"

// Each expansion rolls once, before the frame-rate conversion.
#define DURATION(base, spread) (gameFlags & Timing50Hz \
    ? (randomBelow(spread) + base) * 50 / 60 : randomBelow(spread) + base)
#define WALK_TIME (actor->behaviorPhase < 2 ? randomBelow(120) + 300 : randomBelow(120) + 120)

unsigned patrolGuard(Actor *actor)
{
    unsigned buttons = 0;
    int gesture;
    float delta;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->combatFlags &= ~ForwardPathBlocked;
            if (!checkForwardPath(actor, 200.0f, 0)) {
                actor->behaviorFrame = 0;
                gesture = randomBelow(100);
                if (gesture > 75) {
                    switch (gesture & 7) {
                    default:
                        buttons = 0x8000000;
                        break;
                    case 1:
                        buttons = 0x10000000;
                        break;
                    case 2:
                        buttons = 0x80000;
                        break;
                    case 0: case 3:
                        goto selectMovement;
                    }
                    break;
                }
            }
        selectMovement:
            if (actor->type->character != 60) {
                if (randomBelow(100) > 80 || actor->position.y - floorHeightAhead(actor, 120.0f) < -100.0f) {
                    actor->behaviorTimer = DURATION(45, 23);
                    actor->behaviorInput = randomInt() & 1 ? Left : Right;
                    actor->behaviorPhase = 10;
                    break;
                }
            }
            actor->behaviorPhase = randomInt() & 1 ? 1 : 2;
            actor->behaviorTimer = gameFlags & Timing50Hz ? WALK_TIME * 50 / 60 : WALK_TIME;
            break;
        case 1:
            if (actor->behaviorTimer-- > 0) {
                if (actor->type->character != 60) {
                    if (!((actor->enemyFlags >> 1) & 1)) {
                        if (actor->position.y - floorHeightAhead(actor, 120.0f) < -100.0f) {
                            actor->behaviorTimer = DURATION(25, 23);
                            actor->behaviorInput = randomInt() & 1 ? Left : Right;
                            actor->behaviorPhase = 10;
                            break;
                        }
                    } else if (fallZoneAhead(actor, 120.0f)) {
                        actor->behaviorTimer = DURATION(25, 25);
                        actor->behaviorInput = Down;
                        actor->behaviorPhase = 30;
                        break;
                    }
                }
                if (!(actor->behaviorTimer & 7)) {
                    if (!checkForwardPath(actor, 120.0f, 0)) {
                        buttons = Up;
                    } else {
                        if ((actor->enemyFlags & 1) && !(actor->combatFlags & InhibitAutoJump)) {
                            delta = actor->position.y - floorHeightAhead(actor, 120.0f);
                            if (delta >= 50.0f && delta <= 340.0f) {
                                buttons |= ButtonA;
                                break;
                            }
                        }
                        actor->behaviorTimer = DURATION(25, 23);
                        actor->behaviorInput = randomInt() & 1 ? Left : Right;
                        actor->behaviorPhase = 10;
                        break;
                    }
                } else {
                    buttons = Up;
                }
                if (actor->flags & MovementBlocked) {
                    if ((actor->enemyFlags & 1) && !(actor->combatFlags & InhibitAutoJump)) {
                        delta = actor->position.y - floorHeightAhead(actor, 120.0f);
                        if (delta >= 50.0f && delta <= 340.0f) {
                            buttons |= ButtonA;
                            break;
                        }
                    }
                    actor->behaviorTimer = DURATION(45, 23);
                    actor->behaviorInput = (randomInt() & 1 ? Left : Right) | buttons;
                    actor->behaviorPhase = 10;
                    break;
                }
            } else {
                actor->behaviorPhase = 0;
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
                actor->behaviorTimer = DURATION(45, 20);
                playModelChannel(&actor->lighting, 1, 2, 1);
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            if (actor->behaviorTimer-- > 0)
                buttons = actor->behaviorInput;
            else
                actor->behaviorPhase = 0;
        }
    }

    if (checkPatrolInterrupts(actor))
        return buttons;
    if (actor->combatFlags & TargetVisible) {
        turnTowardTarget(actor);
        actor->alertRange = 800.0f;
        actor->alertState = 4;
        actor->behaviorPhase = 0;
        return buttons;
    }
    if (actor->combatFlags & PlayerContact) {
        turnTowardTarget(actor);
        actor->alertRange = 500.0f;
        actor->alertState = 4;
        actor->combatFlags |= TurnOnLoss;
        actor->behaviorPhase = 0;
        return buttons;
    }
    if (actor->combatFlags & OtherActorContact) {
        // The first duration advances the generator even though both paths replace it.
        actor->behaviorTimer = DURATION(23, 45);
        actor->behaviorInput = randomInt() & 1 ? Left : Right;
        if (actor->combatFlags & HeadOnContact) {
            actor->behaviorTimer = DURATION(120, 20);
            actor->behaviorPhase = 20;
            buttons = 0x200000;
        } else {
            actor->behaviorTimer = DURATION(23, 45);
            actor->behaviorPhase = 10;
            actor->behaviorInput |= Up;
        }
    }
    if (!(actor->combatFlags & MovementChanging)) {
        if ((stageActors.alertLevel & 8) && actor->targetDistance < 2000.0f) {
            buttons = LeftThumb;
            if (actor->combatFlags & TargetVisible) {
                setEnemyAlert(actor, 8);
                actor->combatFlags &= ~HasSearchPoint;
            } else {
                actor->alertState = 2;
            }
            actor->behaviorTimer = 0;
            actor->behaviorPhase = 0;
        } else if (actor->combatFlags & TargetVisible) {
            actor->alertState = 4;
            actor->behaviorPhase = 0;
        }
    }
    return buttons;
}

#undef DURATION
#undef WALK_TIME
