#include "item_use.h"
#include "item_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent throwingEvents[] = {
    {40, FrameEffect, 1, 3}, {40, FrameEffect, 1, 2}, {40, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent whistleEvents[] = {
    {52, FrameEffect, 3, 3}, {52, FrameEffect, 3, 2},
    {80, FrameEffect, 3, 3}, {80, FrameEffect, 3, 2},
    {-1, FrameEnd, ~0u, ~0u}
};

void tossHandItem(Actor *actor)
{
    ItemMotion *motion = &actor->itemMotion;
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        playActorAnimation(actor, motion->animation, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, motion->item, 0);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= motion->releaseFrame) {
            playActorSound(40, actor);
            releaseHeldItem(actor->interactionItem);
            actor->interactionItem = 0;
            ++actor->phase;
        }
    case 2:
        playFrameEvents(actor, whistleEvents);
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, actor->landingBlend);
    }
}

void throwHandItem(Actor *actor)
{
    ItemMotion *motion = &actor->itemMotion;
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        playActorAnimation(actor, motion->animation, actor->itemMotion.blendFrames);
        if ((actor->buttons & WhiteButton) && !motion->side) {
            actor->flags |= 0x100;
            actor->viewHeading = actor->lighting.rotation.y;
            actor->turnGoal = headingTo((*actor->cameraSlot)->target.x, (*actor->cameraSlot)->target.z,
                                        (*actor->cameraSlot)->eye.x, (*actor->cameraSlot)->eye.z);
            turnToAim(actor);
        }
        actor->interactionItem = spawnItem(actor, motion->item, motion->side);
        actor->interactionItem->flags |= ItemCulled;
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= motion->showFrame) {
            actor->interactionItem->flags &= ~ItemCulled;
            ++actor->phase;
        }
    case 2:
        if (actor->lighting.frame >= motion->releaseFrame) {
            playActorSound(40, actor);
            releaseHeldItem(actor->interactionItem);
            actor->interactionItem = 0;
            ++actor->phase;
        }
    case 3:
        playFrameEvents(actor, throwingEvents);
        if (actor->flags & AnimationEnded) {
            switch (motion->side) {
            default:
                finishActorAction(actor, actor->landingBlend);
                break;
            case 1: case 2:
                actor->flags &= ~32;
                playActorAnimation(actor, motion->resumeAnimation, 16);
                setActorAction(actor, motion->resumeAction);
                actor->phase = motion->resumeState;
                break;
            case 8:
                playActorAnimation(actor, motion->resumeAnimation, 0);
                setActorAction(actor, 22);
                actor->phase = motion->resumeState;
            }
        }
    }
}
