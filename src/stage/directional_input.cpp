#include "actor_contact.h"
#include "actor_fall.h"
#include "item_use.h"
#include "player_motion.h"

int tryStrideInput(Actor *actor)
{
    if (!(actor->buttons & WhiteButton) && (actor->recentButtons & ButtonX)) {
        if (!tryJumpAttack(actor)) {
            if (actor->buttons & LeftTrigger)
                setActorAction(actor, 18);
            else
                setActorAction(actor, 60);
        }
        actor->flags &= ~0x40;
        return 1;
    }
    if (actor->recentButtons & ButtonB) {
        if (tryGrabActor(actor))
            return 1;
    }
    if (actor->recentButtons & ButtonA) {
        if (actor->buttons & LeftTrigger) {
            actor->stateFlags &= ~2;
            setActorAction(actor, 17);
        } else if (actor->flags & AnimationBlending) {
            setActorAction(actor, 30);
        } else {
            setActorAction(actor, 31);
        }
        actor->flags &= ~0x40;
        return 1;
    }
    return 0;
}

int tryCrouchStrideInput(Actor *actor)
{
    if (!(actor->buttons & WhiteButton) && (actor->recentButtons & ButtonX)) {
        if (!tryJumpAttack(actor))
            setActorAction(actor, 18);
        return 1;
    }
    if (actor->recentButtons & ButtonA) {
        setActorAction(actor, 17);
        return 1;
    }
    return 0;
}

void directionalRun(Actor *actor)
{
    float scale;
    if (tryStrideInput(actor))
        return;
    if (actor->buttons & LeftTrigger) {
        if (actor->flags & 0x40) {
            applyForwardOffset(actor, &actor->lighting.position);
            actor->flags &= ~0x40;
        }
        playActorAnimation(actor, 135, 4);
        setActorAction(actor, 16);
        return;
    }
    if ((actor->recentButtons & ButtonY) && useActorItem(actor))
        return;
    switch (actor->phase) {
    case 0:
        startForwardOffset(actor, actor->type->strideOffset, 2.0f);
        actor->postAction = advanceForwardOffset;
        actor->flags &= ~AnchorsSet;
        actor->cameraMode = 2;
        playActorAnimation(actor, 6, 8);
        ++actor->phase;
        actor->phaseFrame = 0;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[1]);
        if (!(actor->buttons & Up)) {
            finishActorAction(actor, 29);
            applyForwardOffset(actor, &actor->movement);
            actor->flags &= ~0x40;
            break;
        }
        scale = 1.0f;
        addActorMovement(actor, actor->lighting.rotation.y, actor->type->runSpeed * scale);
        if (actor->buttons & Left)
            turnActor(actor, -actor->type->turnRate);
        if (actor->buttons & Right)
            turnActor(actor, actor->type->turnRate);
    }
}
