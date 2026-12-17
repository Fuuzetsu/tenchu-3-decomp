#include "bs21_actions.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs21Attack58Events[] = {
    {6, FrameVisibility, 1, 1}, {8, FrameDamage, 5, 5},
    {8, FrameBeginAttack, 0x101001, 0xa0000}, {9, FrameVoice, 16, 0}, {10, FrameSound, 57, 0},
    {12, FrameEndAttack, 0, 0}, {22, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void bs21Attack59(Actor *actor)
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
        if (actor->lighting.frame >= 0 && actor->lighting.frame <= 36)
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
        if (actor->lighting.frame >= 35 && actor->lighting.frame <= 60)
            if (tryQueuedAttack58(actor))
                return;
    }
    stepCombo(actor);
    if (!actor->animation) {
        actor->flags &= ~64;
        releaseActorAnchors(actor);
    }
}

void bs21Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        endAttack(actor);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->attack.animation = 114;
        actor->attack.startBlend = 3;
        actor->landingBlend = 52;
        actor->events = bs21Attack58Events;
        setActorAnchors(actor, 0);
    }
    stepCombo(actor);
}

void bs21Charge(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->slideSpeed = 15;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 191, 6);
        actor->attachment->captureTrail = 1;
        if (actor->attachment->secondary)
            actor->attachment->secondary->captureTrail = 1;
        ++actor->phase;
    case 1:
        turnTowardTarget(actor);
        playFrameEvents(actor, actor->type->eventLists[13]);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 192, 0);
        actor->attachment->captureTrail = 0;
        if (actor->attachment->secondary)
            actor->attachment->secondary->captureTrail = 0;
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[14]);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (actor->lighting.frame > 13)
            actor->slideSpeed *= 0.9f;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
    }
}
