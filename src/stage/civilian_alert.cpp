#include "actor_events.h"
#include "civilian.h"
#include "screen.h"

unsigned startCivilianSearch(Actor *actor)
{
    unsigned buttons = 0;
    if (!(actor->combatFlags & ChangingMovement)) {
        if (actor->combatFlags & TargetVisible) {
            if (facingTarget(actor, 1.5707964f)) {
                turnTowardTarget(actor);
                actor->alertState = 8;
            }
        } else {
            actor->alertState = 2;
        }
        buttons = LeftThumb;
        actor->behaviorPhase = 0;
        actor->behaviorTimer = 0;
    }
    return buttons;
}

unsigned watchCivilianTarget(Actor *actor)
{
    unsigned buttons = 0;
    switch (actor->behaviorPhase) {
    case 0:
        playActorVoice(actor, 17);
        actor->behaviorTimer = randomBelow(10) + 480;
        ++actor->behaviorPhase;
    case 1:
        if (actor->alertRange > actor->targetDistance + 200.0f)
            actor->behaviorTimer = 0;
        if (actor->targetDistance < 800.0f)
            actor->behaviorTimer -= 6;
        if (actor->behaviorTimer-- < 0) {
            if (!(actor->combatFlags & ChangingMovement)) {
                playActorVoice(actor, 0);
                actor->alertState = 8;
                buttons = LeftThumb;
                actor->behaviorPhase = 0;
            }
        }
    }
    if (stageActors.alertLevel == 8) {
        if (!(actor->combatFlags & ChangingMovement)) {
            buttons = LeftThumb;
            actor->behaviorPhase = 0;
            if (actor->combatFlags & TargetVisible)
                actor->alertState = 8;
            else {
                actor->alertState = 2;
                actor->behaviorTimer = 0;
            }
        }
    } else {
        if (actor->combatFlags & TargetVisible)
            turnTowardTarget(actor);
        else {
            actor->alertState = 0;
            actor->behaviorPhase = 0;
            buttons = 0;
        }
    }
    return buttons;
}

unsigned searchCivilianArea(Actor *actor)
{
    unsigned buttons = 0;
    float height;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorTimer = randomBelow(120) + 180;
            actor->routeStep = 0;
            ++actor->behaviorPhase;
        case 1:
            if (stageActors.alertLevel != 8 && actor->behaviorTimer-- <= 0) {
                if (!(actor->combatFlags & ChangingMovement)) {
                    buttons = LeftThumb;
                    actor->alertState = 0;
                    actor->behaviorPhase = 0;
                    actor->scriptFlags &= ~CommandStarted;
                    actor->commandIndex = 0;
                    actor->combatFlags &= ~RecoverMovement;
                }
                break;
            }
            if (actor->combatFlags & TargetVisible) {
                actor->alertState = 8;
                actor->behaviorPhase = 0;
            }
            if (actor->flags & MovementBlocked) {
                if ((actor->enemyFlags & 1) && !(actor->combatFlags & 0x1000)) {
                    height = actor->position.y - floorHeightAhead(actor, 120.0f);
                    if (height >= 50.0f && height <= 340.0f) {
                        buttons |= ButtonA;
                        break;
                    }
                }
                actor->behaviorTimer = gameFlags & Timing50Hz
                    ? (randomBelow(23) + 45) * 50 / 60 : randomBelow(23) + 45;
                actor->behaviorInput = (randomInt() & 1 ? Left : Right) | buttons;
                break;
            }
            if (actor->routeStep-- <= 0) {
                switch (randomBelow(5)) {
                default:
                    actor->behaviorInput = 0;
                    break;
                case 3:
                    actor->behaviorInput = Right;
                    break;
                case 4:
                    actor->behaviorInput = Left;
                }
                actor->routeStep = randomBelow(90) + 60;
            }
            buttons = actor->behaviorInput;
        case 2:
            break;
        default:
            actor->behaviorPhase = 1;
        }
    }
    return buttons;
}

unsigned checkCivilianThreat(Actor *actor)
{
    unsigned buttons = 0;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorTimer = randomBelow(5) + 10;
            ++actor->behaviorPhase;
        case 1:
            if (actor->behaviorTimer-- > 0)
                break;
            if (actor->combatFlags & TargetVisible) {
                if (rankNearbyEnemy(actor)) {
                    actor->alertState = 8;
                    playActorVoice(actor, 1);
                } else {
                    buttons = 0;
                    break;
                }
            } else {
                actor->alertState = 2;
                actor->behaviorTimer = 0;
            }
            actor->behaviorPhase = 0;
        }
    }
    if (actor->combatFlags & TargetVisible)
        turnTowardTarget(actor);
    return buttons;
}
