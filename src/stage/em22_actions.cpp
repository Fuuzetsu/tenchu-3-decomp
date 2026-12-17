#include "actor_events.h"
#include "em22_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent em22DoubleEvents[] = {
    {30, FrameDamage, 20, 20}, {30, FrameBeginAttack, 0x1040, 0x70000}, {30, FrameVoice, 15, 0},
    {45, FrameEndAttack, 0, 0}, {61, FrameDamage, 20, 20},
    {61, FrameBeginAttack, 0x1040, 0x70000}, {61, FrameVoice, 15, 0},
    {75, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent em22StrikeEvents[] = {
    {26, FrameDamage, 15, 15}, {26, FrameBeginAttack, 0, 0xa0000}, {26, FrameVoice, 15, 0},
    {35, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void em22DoubleStrike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 115, 8);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, em22DoubleEvents);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 53);
    }
}

void em22Strike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 116, 10);
        actor->attack.holdTime = 0;
        ++actor->phase;
        break;
    case 1:
        endAttack(actor);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, em22StrikeEvents);
        if (!(actor->flags & AnimationEnded))
            break;
        releaseActorAnchors(actor);
        finishActorAction(actor, 69);
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}
