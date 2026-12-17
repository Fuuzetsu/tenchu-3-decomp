#include "actor_events.h"
#include "em12_actions.h"
#include "knockdown.h"
#include "revival.h"

void em12PatrolStance(Actor *actor)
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
            actor->combatFlags &= ~AlertStance;
            playModelChannel(&actor->lighting, 0, 0, 1);
            playActorAnimation(actor, 10, 8);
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
        if (tryEm12Alert(actor))
            break;
        if (tryEm12PatrolInput(actor))
            actor->combatFlags |= MovementChanging;
        break;
    case 4:
        if (tryEm12Alert(actor))
            break;
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 12, 8);
            playModelChannel(&actor->lighting, 0, 0, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 5:
        ++actor->phase;
    case 6:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 12, 8);
            actor->phase = 2;
        }
    }
}

void em12AlertStance(Actor *actor)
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
            actor->combatFlags |= AlertStance;
            playModelChannel(&actor->lighting, 0, 1, 1);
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
        if (tryEm12Patrol(actor))
            break;
        if (tryEm12AlertInput(actor))
            actor->combatFlags |= MovementChanging;
        break;
    case 4:
        if (tryEm12Patrol(actor)) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            break;
        }
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 8);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 5:
        ++actor->phase;
    case 6:
        approachEnemyHeading(actor, 3.1415927f);
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 0, 10);
            actor->phase = 2;
        }
    }
}
