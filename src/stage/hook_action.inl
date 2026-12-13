    int status;
#if HOOK_ID == 2
    ActorAnimation *animation;
#endif
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 16;
        actor->flags |= 0x20;
        actor->lighting.motionFlags |= 1;
        unlockPlayerView(actor->playerIndex);
        actor->cameraMode = 37;
        playActorAnimation(actor, 103, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, HOOK_ID, 0);
        playActorSound(25, actor);
        actor->grapple.timer = 0;
        ++actor->phase;
        return;
    case 1:
        if (actor->flags & AnimationEnded)
            ++actor->phase;
        break;
    case 2:
        if (actor->grapple.timer++ >= 3)
            ++actor->phase;
        break;
    case 3:
        if (!(actor->buttons & ButtonY)) {
            playActorSound(26, actor);
            playActorSound(53, actor);
            playActorAnimation(actor, 104, 0);
            actor->flags |= 0x100;
            actor->viewHeading = actor->lighting.rotation.y;
            if (actor->playerIndex < 2) {
                lockPlayerView(actor->playerIndex);
                actor->turnGoal = headingTo((*actor->cameraSlot)->target.x, (*actor->cameraSlot)->target.z,
                                            (*actor->cameraSlot)->eye.x, (*actor->cameraSlot)->eye.z);
                turnToAim(actor);
            }
#if HOOK_ID == 2
            actor->phase = 4;
            animation = &actor->animations[102];
            actor->itemMotion.releaseFrame = 13 + (animation->modelId != 6);
#else
            actor->itemMotion.releaseFrame = 16;
            actor->phase = 4;
#endif
            return;
        }
        break;
    case 4:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            releaseHeldItem(actor->interactionItem);
            ++actor->phase;
        }
        return;
    case 5:
        if (actor->lighting.frame >= 22) {
            playActorAnimation(actor, 207, 6);
            actor->phase = 6;
        }
        // The first status check shares the release animation.
    case 6:
        playFrameEvents(actor, hookEvents);
        status = grappleStatus(actor->interactionItem);
        if (status) {
            if (!(actor->buttons & WhiteButton))
                actor->cameraMode = 0;
            actor->flags &= ~0x100;
            playActorAnimation(actor, 204, 2);
            actor->phase = 7 + (status != GrappleAttached);
        }
        return;
    case 7:
        if (actor->lighting.frame >= 20) {
            if (tryQueuedAttack58(actor)) {
                actor->stateFlags |= 2;
                actor->stateFlags &= ~16;
                return;
            }
            if (tryQueuedAttack59(actor)) {
                actor->stateFlags |= 2;
                actor->stateFlags &= ~16;
                return;
            }
            if (actor->buttons & ButtonX) {
                if (actor->buttons & LeftTrigger) {
                    setActorAction(actor, 18);
                    return;
                }
                setActorAction(actor, 60);
                return;
            }
        }
        // Fall through to normal recovery.
    case 8:
        if (actor->flags & AnimationEnded) {
            actor->lighting.motionFlags &= ~1;
            finishActorAction(actor, 31);
        }
        return;
    case 9:
        actor->lighting.motionFlags &= ~1;
        finishActorAction(actor, 32);
        return;
    }
    if (actor->recentButtons & (ButtonX | LeftTrigger)) {
        actor->lighting.motionFlags &= ~1;
        refundHeldItem(actor, ItemCodeBase + HOOK_ID);
        retireHeldItem(actor);
        playActorSound(3007, actor);
#if HOOK_ID == 2
        actor->phase = 9;
#endif
        if (actor->buttons & WhiteButton)
            lockPlayerView(actor->playerIndex);
#if HOOK_ID == 1
        actor->phase = 9;
#endif
    }
    if (actor->cameraMode == 37)
        drawAimMarker(1, 1, actor->playerIndex);
