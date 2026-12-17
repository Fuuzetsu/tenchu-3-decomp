#include "actor_events.h"
#include "em10_actions.h"
#include "enemy.h"
#include "screen.h"

// Also used by EM23 for action 59.
void em10Slide(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 115, 8);
        actor->slideSpeed = 13;
        ++actor->phase;
    case 1:
        if (actor->lighting.frame > 4 && actor->lighting.frame <= 56) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.95f;
        }
        playFrameEvents(actor, actor->type->eventLists[7]);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 53);
    }
}

void em10Rush(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.holdTime = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 126, 5);
        actor->slideSpeed = 6;
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 127, 5);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[13]);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (++actor->attack.holdTime < (gameFlags & Timing50Hz ? 50 : 60))
            break;
        playActorAnimation(actor, 128, 5);
        ++actor->phase;
    case 3:
        if (actor->lighting.frame < 18) {
            actor->slideSpeed -= 0.4f;
            if (0.0f >= actor->slideSpeed)
                actor->slideSpeed = FLOAT_COMPONENT(0.0f);
        }
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->flags &= ~32;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

void em10Hadou(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.holdTime = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 125, 5);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 123, 5);
        createEm10Hadou(actor);
        playActorSound(0xf28, actor);
        ++actor->phase;
    case 2:
        if (++actor->attack.holdTime < (gameFlags & Timing50Hz ? 20 : 24))
            break;
        playActorAnimation(actor, 124, 5);
        ++actor->phase;
    case 3:
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->flags &= ~32;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}
