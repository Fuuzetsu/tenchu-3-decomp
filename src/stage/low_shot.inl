// Action 8 keeps its low pose throughout the shot. Camera mode 41
// supplies the marker while the item button is held.
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 16;
#if !defined(FIRE_ARROW) && !defined(BLOWPIPE)
        actor->flags |= 32;
#endif
        actor->cameraMode = 41;
        actor->itemMotion.aimTime = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->itemMotion.aimTime++ < (gameFlags & Timing50Hz ? 50 : 60) / 6)
            break;
        ++actor->phase;
    case 2:
        if (!(actor->buttons & ButtonY)) {
            if (actor->cameraMode == 41)
                lockPlayerView(actor->playerIndex);
            actor->itemMotion.aimTime = 0;
#if defined(FIRE_ARROW) || defined(BLOWPIPE)
            actor->phase = 3;
#else
            ++actor->phase;
#endif
        } else if (actor->recentButtons & (ButtonX | LeftTrigger)) {
#ifdef FIRE_ARROW
            actor->lighting.motionFlags &= ~1;
#ifdef EQUIPPED_BOW
            refundHeldItem(actor, ItemCodeBase + ItemId::Bow);
#else
            refundHeldItem(actor, ItemCodeBase + 18);
            retireHeldItem(actor);
#endif
#elif defined(BLOWPIPE)
            actor->lighting.motionFlags &= ~1;
            refundHeldItem(actor, ItemCodeBase + 7);
#else
            refundHeldItem(actor, shot->item + ItemCodeBase);
#endif
            actor->itemMotion.aimTime = (gameFlags & Timing50Hz ? 50 : 60) / 6;
            actor->phase = 4;
        }
        break;
    case 3:
        if (actor->itemMotion.aimTime++ > (gameFlags & Timing50Hz ? 50 : 60) / 6) {
#ifdef FIRE_ARROW
            range = 2000.0f;
#ifdef EQUIPPED_BOW
            action->arrow = allocateWeaponEffect(23, 1, &actor->lighting, actor);
#else
            action->arrow = allocateWeaponEffect(25, 1, &actor->lighting, actor);
#endif
            bolt = action->arrow;
            jointPosition(&head, &actor->lighting, 1);
            bolt->flags |= 2;
            if (actor->cameraMode == 41) {
                subtractVector(&delta, &(*actor->cameraSlot)->target, &(*actor->cameraSlot)->eye);
                normalizeXYZ(&delta);
                scaleXYZ(&bolt->target, &delta, range);
                addPosition(&bolt->target, &head);
            } else {
                bolt->target.x = -sine(actor->lighting.rotation.y) * range;
                bolt->target.z = -cosine(actor->lighting.rotation.y) * range;
                bolt->target.y = 0.0f;
                addPosition(&bolt->target, &head);
            }
            actor->lighting.renderFlags |= 0x20000000;
#elif defined(BLOWPIPE)
            playActorSound(12, actor);
            actor->interactionItem = spawnItem(actor, 55, 3);
#else
            playActorSound(shot->releaseSound, actor);
            actor->interactionItem = spawnItem(actor, shot->item, 3);
#endif
            actor->flags |= 0x100;
            actor->viewHeading = actor->lighting.rotation.y;
            actor->lighting.rotation.y = headingTo((*actor->cameraSlot)->target.x, (*actor->cameraSlot)->target.z,
                                                   (*actor->cameraSlot)->eye.x, (*actor->cameraSlot)->eye.z);
            actor->itemMotion.aimTime = 0;
            actor->phase = 4;
        }
        return;
    case 4:
        if (actor->itemMotion.aimTime++ < (gameFlags & Timing50Hz ? 50 : 60) / 3)
            return;
        actor->stateFlags &= ~16;
        actor->flags &= ~0x100;
        resumeLowStance(actor);
        return;
    }
    if (actor->cameraMode == 41)
        drawAimMarker(1, 1, actor->playerIndex);
