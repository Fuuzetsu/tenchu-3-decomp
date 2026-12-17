#include "actor_events.h"
#include "em06_actions.h"
#include "knockdown.h"
#include "revival.h"

void em06PatrolStance(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        resetActionState(actor);
        actor->stateFlags = 0;
        ++actor->phase;
    case 1:
        if (actor->combatFlags & AlertStance) {
            playModelChannel(&actor->lighting, 0, 0, 1);
            playActorAnimation(actor, 10, 10);
            actor->phase = 5;
            break;
        }
        ++actor->phase;
    case 2:
        if (actor->flags & AnimationBlending)
            break;
        actor->combatFlags &= ~(InhibitPatrolAction | MovementChanging);
        ++actor->phase;
    case 3:
        if (tryEm06Alert(actor))
            break;
        if (tryEm06PatrolInput(actor))
            actor->combatFlags |= MovementChanging;
        break;
    case 4:
        if (tryEm06Alert(actor))
            break;
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 12, 8);
            playModelChannel(&actor->lighting, 0, 0, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 5:
        if (actor->type->attachmentId == 19) {
            ++actor->phase;
        } else if (actor->lighting.frame >= 102 && !(actor->flags & AnimationBlending)) {
            actor->combatFlags &= ~AlertStance;
            if (actor->type->attachmentId)
                playActorSound(45, actor);
            setAttachmentVisibility(&actor->lighting, 0, 0);
            ++actor->phase;
        }
    case 6:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 12, 8);
            actor->combatFlags &= ~AlertStance;
            actor->phase = 2;
        }
    }
}

void em06AlertStance(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        resetActionState(actor);
        actor->stateFlags = 0;
        ++actor->phase;
    case 1:
        if (!(actor->combatFlags & AlertStance)) {
            playModelChannel(&actor->lighting, 0, 1, 1);
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 9, 8);
            actor->phase = 5;
            break;
        }
        ++actor->phase;
    case 2:
        if (actor->flags & AnimationBlending)
            break;
        actor->combatFlags &= ~(InhibitPatrolAction | MovementChanging);
        ++actor->phase;
    case 3:
        if (tryEm06Patrol(actor))
            break;
        if (tryEm06AlertInput(actor)) {
            actor->combatFlags |= MovementChanging;
            break;
        }
        break;
    case 4:
        if (tryEm06Patrol(actor))
            break;
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            playActorAnimation(actor, 0, 8);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 5:
        if (actor->lighting.frame >= 21 && !(actor->flags & AnimationBlending)) {
            if (actor->type->attachmentId)
                playActorSound(41, actor);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->combatFlags |= AlertStance;
            ++actor->phase;
        }
        break;
    case 6:
        approachEnemyHeading(actor, 4.712389f);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            playActorAnimation(actor, 0, 10);
            actor->phase = 2;
        }
    }
}
