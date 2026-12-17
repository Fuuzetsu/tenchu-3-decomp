#include "actor_events.h"
#include "em25_actions.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION ActorFrameEvent em25StrikeEvents[] = {
    {32, FrameRandomSound, 1, 0}, {36, FrameDamage, 10, 10}, {36, FrameBeginAttack, 0, 0x20000},
    {53, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

#define BURST
#define FIRE em25Burst
#include "em25_fire.inl"
#undef BURST
#undef FIRE

#define FIRE em25SingleShot
#include "em25_fire.inl"
#undef FIRE

void em25Strike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        playActorAnimation(actor, 119, 8);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
    case 1:
        playFrameEvents(actor, em25StrikeEvents);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        finishActorAction(actor, 52);
    }
}
