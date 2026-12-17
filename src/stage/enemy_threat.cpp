#include "actor_events.h"
#include "enemy_responses.h"
#include "screen.h"

unsigned guardStartSearch(Actor *actor)
{
    unsigned buttons = 0;
    if (!(actor->combatFlags & MovementChanging)) {
        if (facingTarget(actor, 1.5707964f))
            turnTowardTarget(actor);
        actor->alertState = 2;
        buttons = LeftThumb;
        actor->behaviorPhase = 0;
        actor->behaviorTimer = 0;
        actor->combatFlags &= ~HasSearchPoint;
        recordNoise(&actor->position, 2250000.0f);
    }
    return buttons;
}

unsigned guardAssessThreat(Actor *actor)
{
    unsigned buttons = 0;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorTimer = gameFlags & Timing50Hz
                ? (randomBelow(10) + 10) * 50 / 60 : randomBelow(10) + 10;
            ++actor->behaviorPhase;
        case 1:
            if (actor->behaviorTimer-- > 0)
                break;
            if (actor->combatFlags & TargetVisible) {
                if (rankNearbyEnemy(actor)) {
                    setEnemyAlert(actor, 8);
                    actor->combatFlags &= ~HasSearchPoint;
                    playActorVoice(actor, 1);
                } else {
                    buttons = 0;
                    break;
                }
            } else {
                actor->alertState = 2;
            }
            actor->behaviorPhase = 0;
            actor->behaviorTimer = 0;
        }
    }
    if (actor->combatFlags & TargetVisible)
        turnTowardTarget(actor);
    return buttons;
}

unsigned patrolBoss(Actor *actor)
{
    unsigned buttons = 0;
    if (stageActors.playerEventFlags & 4)
        return buttons;
    if (!(actor->combatFlags & MovementChanging)) {
        if (actor->combatFlags & PlayerContact) {
            turnTowardTarget(actor);
            actor->alertRange = 500.0f;
            setEnemyAlert(actor, 8);
            actor->combatFlags &= ~HasSearchPoint;
            actor->behaviorPhase = 0;
        } else if (!(actor->combatFlags & MovementChanging)) {
            if (stageActors.alertLevel == 8 && actor->targetDistance < 2000.0f) {
                if (actor->combatFlags & TargetVisible)
                    setEnemyAlert(actor, 8);
                else
                    actor->alertState = 2;
                actor->behaviorTimer = 0;
                actor->behaviorPhase = 0;
            } else if (actor->combatFlags & TargetVisible) {
                actor->alertState = 4;
                actor->behaviorPhase = 0;
            }
        }
    }
    turnTowardTarget(actor);
    return buttons;
}

unsigned bossStartSearch(Actor *actor)
{
    unsigned buttons = 0;
    if (!(actor->combatFlags & MovementChanging)) {
        setEnemyAlert(actor, 8);
        actor->combatFlags |= AlertStance;
        setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->behaviorPhase = 0;
    }
    turnTowardTarget(actor);
    return buttons;
}

unsigned bossWatchTarget(Actor *actor)
{
    unsigned buttons = 0;
    playActorVoice(actor, 0);
    setEnemyAlert(actor, 8);
    actor->combatFlags &= ~TurnOnLoss;
    actor->combatFlags |= AlertStance;
    setAttachmentVisibility(&actor->lighting, 1, 0);
    actor->behaviorPhase = 0;
    turnTowardTarget(actor);
    return buttons;
}

unsigned bossAssessThreat(Actor *actor)
{
    unsigned buttons = 0;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorTimer = gameFlags & Timing50Hz
                ? (randomBelow(10) + 10) * 50 / 60 : randomBelow(10) + 10;
            ++actor->behaviorPhase;
        case 1:
            if (actor->behaviorTimer-- > 0)
                break;
            if (actor->combatFlags & TargetVisible) {
                if (rankNearbyEnemy(actor)) {
                    setEnemyAlert(actor, 8);
                    playActorVoice(actor, 1);
                } else {
                    buttons = BlackButton | Up;
                    break;
                }
            }
            actor->behaviorPhase = 0;
        }
    }
    turnTowardTarget(actor);
    return buttons;
}
