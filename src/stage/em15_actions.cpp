#include "actor_events.h"
#include "em15_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent em15LungeEvents[] = {
    {8, FrameSound, 0xf29, 0}, {8, FrameDamage, 10, 20}, {8, FrameBeginAttack, 0x1000, 0x70000},
    {8, FrameVoice, 15, 0}, {13, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent em15ChargeEvents[] = {
    {1, FrameSound, 0xf29, 0}, {1, FrameDamage, 10, 20},
    {1, FrameBeginAttack, 0xf0200, 0x70000}, {1, FrameVoice, 15, 0}, {9, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

// The four approaches share the same attack and recovery clips.
#define LUNGE em15Lunge
#include "em15_lunge.inl"

#define LUNGE em15BackLunge
#define BACKSTEP
#include "em15_lunge.inl"
#undef BACKSTEP

#define LUNGE em15RightLunge
#define SIDESTEP 1.5707964f
#include "em15_lunge.inl"
#undef SIDESTEP

#define LUNGE em15LeftLunge
#define SIDESTEP -1.5707964f
#include "em15_lunge.inl"
#undef SIDESTEP

void em15Charge(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->slideSpeed = 60;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 122, 8);
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 123, 0);
        playActorSound(0xd8b, actor);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, em15ChargeEvents);
        if (actor->lighting.frame > 2) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.92f;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 124, 0);
        ++actor->phase;
    case 3:
        if (actor->lighting.frame < 30) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.92f;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -1.5707964f);
        actor->lighting.motionFlags &= ~16;
        finishActorAction(actor, 69);
    }
}
