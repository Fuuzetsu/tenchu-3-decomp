#include "item_use.h"

void useGrapple(Actor *actor)
{
    GrappleTarget *hook = &actor->grapple;
    int found = 0, aiming;
    float pitch;
    Vec4 sight, joint, source;

    subtractPosition(&sight, &(*actor->cameraSlot)->target, &(*actor->cameraSlot)->eye);
    normalizeXYZ(&sight);
    pitch = headingXZ(sight.y, 1.0f);
    aiming = -0.10471976f > pitch ? 1 : 0;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 36;
        actor->flags |= 0x20;
        actor->lighting.motionFlags |= 1;
        actor->stateFlags = 16;
        playActorAnimation(actor, 153, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, 0, 0);
        playActorSound(26, actor);
        hook->progress = 0;
        hook->timer = 0;
        hook->range = 1070;
        ++actor->phase;
        return;
    case 1:
        if (actor->flags & AnimationEnded)
            ++actor->phase;
        break;
    case 2:
        if (hook->timer++ >= 20)
            ++actor->phase;
        break;
    case 3:
        if (aiming)
            found = aimGrapple(actor->interactionItem, hook);
        if (!(actor->buttons & ButtonY)) {
            hook->heading = (*actor->cameraSlot)->angles.y;
            if (found) {
                playActorSound(25, actor);
                playActorSound(53, actor);
                playActorAnimation(actor, 154, 0);
                ++actor->phase;
                lockPlayerView(actor->playerIndex);
                actor->flags |= 0x100;
                actor->viewHeading = actor->lighting.rotation.y;
                actor->turnGoal = headingTo((*actor->cameraSlot)->target.x, (*actor->cameraSlot)->target.z,
                                            (*actor->cameraSlot)->eye.x, (*actor->cameraSlot)->eye.z);
                turnToAim(actor);
            } else {
                if (actor->buttons & WhiteButton)
                    lockPlayerView(actor->playerIndex);
                actor->phase = 6;
            }
            return;
        }
        break;
    case 4:
        playFrameEvents(actor, grappleEvents);
        if (actor->lighting.frame >= 18) {
            jointPosition(&joint, &actor->lighting, 9);
            source.y = FLOAT_COMPONENT(joint.y);
            source.x = FLOAT_COMPONENT(actor->lighting.position.x);
            source.z = FLOAT_COMPONENT(actor->lighting.position.z);
            checkGrapplePath(actor->interactionItem, hook, &source);
            fireGrapple(actor->interactionItem, &source, &hook->position, 30, hook->surface, 0);
            actor->flags |= 0x2000000;
            actor->viewHeight = actor->stagePosition.y;
            actor->interactionItem->lighting.rotation.y = turnHeading(hook->heading, 0);
            ++actor->phase;
        }
        return;
    case 5:
        if (grappleAttached(actor->interactionItem) && (actor->flags & AnimationEnded)) {
            actor->lighting.motionFlags &= ~1;
            actor->stateFlags = 32;
            setActorAction(actor, 62);
            setItemOwnerAction(actor->interactionItem, 62);
            actor->flags &= ~0x100;
        } else if (grappleMissed(actor->interactionItem) || itemShuttingDown(actor->interactionItem)) {
            actor->lighting.motionFlags &= ~1;
            retireHeldItem(actor);
            actor->phase = 7;
        }
        return;
    case 7:
        if (!(actor->flags & AnimationEnded))
            return;
        actor->cameraMode = 0;
        // Fall through to the same exit used for a cancelled aim.
    case 6:
        playActorSound(3007, actor);
        retireHeldItem(actor);
        actor->lighting.motionFlags &= ~1;
        finishActorAction(actor, 30);
        return;
    }
    if (actor->phase < 4) {
        if (actor->recentButtons & (ButtonX | LeftTrigger)) {
            actor->lighting.motionFlags &= ~1;
            retireHeldItem(actor);
            actor->phase = 6;
            if (actor->buttons & WhiteButton)
                lockPlayerView(actor->playerIndex);
        } else if (actor->phase == 3)
            drawAimMarker(aiming, found, actor->playerIndex);
    }
}
