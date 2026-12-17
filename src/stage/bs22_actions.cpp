#include "bs22_actions.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs22Windup[] = {
    {4, FrameVoice, 21, 0}, {14, FrameVisibility, 1, 1}, {54, FrameVisibility, 1, 0},
    {58, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent bs22Release[] = {
    {15, FrameVoice, 22, 0}, {15, FrameVisibility, 1, 1}, {18, FrameDamage, 40, 40},
    {18, FrameBeginAttack, 0x1081, 0x10000}, {19, FrameSound, 57, 0},
    {25, FrameEndAttack, 0, 0}, {30, FrameVisibility, 1, 0}, {54, FrameSound, 59, 0},
    {89, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void bs22Attack59(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        actor->attack.animation = 115;
        actor->attack.startBlend = 0;
        actor->slideSpeed = 5;
        actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        break;
    case 1:
        if (actor->lighting.frame >= 24 && actor->lighting.frame <= 35)
            if (tryQueuedAttack58(actor))
                return;
    }
    stepCombo(actor);
    if (!actor->animation) {
        actor->flags &= ~64;
        releaseActorAnchors(actor);
    }
}

void bs22Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 114, 8);
        actor->attachment->captureTrail = 1;
        ++actor->phase;
    case 1:
        if (actor->pressedButtons & ButtonB) {
            actor->phase = 100;
            break;
        }
        turnTowardTarget(actor);
        playFrameEvents(actor, bs22Windup);
        if (actor->lighting.frame <= 53)
            break;
        playActorAnimation(actor, 121, 8);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, bs22Release);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
        actor->attachment->captureTrail = 0;
        break;
    case 100:
        playFrameEvents(actor, bs22Windup);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        finishActorAction(actor, 52);
        actor->attachment->captureTrail = 0;
    }
}
