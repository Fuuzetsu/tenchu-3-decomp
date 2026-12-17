#include "enemy_behavior.h"
#include "screen.h"

unsigned reactToItemEffect(Actor *actor)
{
    unsigned buttons = 0;
    switch (actor->behaviorPhase) {
    case 0:
        setActorAction(actor, 3);
        playActorAnimation(actor, 221, 8);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        actor->blockedFrames = 0;
        ++actor->behaviorPhase;
    case 1:
        if (itemEffectActive())
            break;
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 222, 8);
        ++actor->behaviorPhase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        resetActorAction(actor, 8, 8);
        actor->blockedFrames = 0;
        actor->combatFlags |= RecoverMovement;
        actor->combatFlags &= ~(InhibitPatrolAction | MovementChanging | ReactingToItem);
        actor->recoveryFrames = gameFlags & Timing50Hz ? 25 : 30;
    }
    if (!(actor->combatFlags & MovementChanging)) {
        if (actor->combatFlags & PlayerContact) {
            turnTowardTarget(actor);
            actor->alertRange = 500.0f;
            actor->alertState = 8;
            actor->combatFlags &= ~HasSearchPoint;
            buttons = LeftThumb;
            actor->behaviorPhase = 0;
            actor->combatFlags &= ~ReactingToItem;
            return buttons;
        }
    }
    return buttons;
}

unsigned reactToLight(Actor *actor)
{
    unsigned buttons = 0;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            buttons = 0x8000000;
            actor->blockedFrames = 0;
            ++actor->behaviorPhase;
        case 1:
            if (!(actor->flags & AnimationEnded))
                break;
            actor->blockedFrames = 0;
            actor->combatFlags |= RecoverMovement;
            actor->combatFlags &= ~ReactingToLight;
            actor->recoveryFrames = gameFlags & Timing50Hz ? 25 : 30;
        }
    }
    if (actor->combatFlags & PlayerContact) {
        turnTowardTarget(actor);
        actor->alertRange = 500.0f;
        actor->alertState = 8;
        actor->combatFlags &= ~HasSearchPoint;
        buttons = LeftThumb;
        actor->behaviorPhase = 0;
        // Contact preserves just the light bit. The branches below clear it.
        actor->combatFlags &= ReactingToLight;
        return buttons;
    }
    if (stageActors.alertLevel == 8 && actor->targetDistance < 2000.0f) {
        buttons = LeftThumb;
        if (actor->combatFlags & TargetVisible) {
            actor->alertState = 8;
            actor->combatFlags &= ~HasSearchPoint;
        } else {
            actor->alertState = 2;
        }
        actor->behaviorTimer = 0;
        actor->behaviorPhase = 0;
        actor->combatFlags &= ~ReactingToLight;
    } else if (actor->combatFlags & TargetVisible) {
        actor->alertState = 4;
        actor->combatFlags &= ~ReactingToLight;
        actor->behaviorPhase = 0;
    }
    return buttons;
}
