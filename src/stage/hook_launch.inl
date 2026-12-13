    WorldItem *hook = ITEM;
    float angle;
    Vec4 reverse;
    if (itemOwnerMovedOn(ITEM)) {
        retireWorldItem(ITEM);
        return;
    }
    switch (ITEM->phase) {
    case 0:
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->damageFlags = 4;
        ITEM->collisionFlags |= 5;
        ITEM->damage = 10.0f;
        ITEM->radius = 30.0f;
        ITEM->height = -50.0f;
        registerWorldItem(ITEM);
        if (hook->spawnMode == 6) {
            angle = wrapAngle(ITEM->owner->rotation.y);
            hook->velocity.x = -sine(angle);
            hook->velocity.z = -cosine(angle);
#ifdef COLLECT_ITEMS
            hook->velocity.y = ITEM->owner->category == 3 ? -0.1f : 0.0f;
            hook->velocity.w = 0.0f;
#else
            hook->velocity.w = 0.0f;
            hook->velocity.y = 0.0f;
#endif
            normalizeXYZ(&hook->velocity);
        } else {
            traceItemAim(ITEM, &hook->velocity, 2000.0f);
            subtractPositionInPlace(&hook->velocity, &ITEM->position);
            hook->velocity.w = 0.0f;
            normalizeXYZ(&hook->velocity);
        }
        hook->reel.frames = 800.0f / (gameFlags & Timing50Hz ? 57.6f : 48.0f);
        hook->speed = gameFlags & Timing50Hz ? 57.6f : 48.0f;
        scaleXYZ(&reverse, &hook->velocity, -1.0f);
        directionAngles(&ITEM->lighting.rotation, &reverse);
        hook->rotation.y = hook->lighting.rotation.y;
        hook->reel.frequency = 6.2831855f / hook->reel.frames;
        hook->reel.phase = 0.0f;
        hook->reel.lateral = 2.0f;
        hook->reel.lift = 2.0f;
        ITEM->alternate = redrawOutgoingHook;
        ++ITEM->phase;
        break;
    case 1:
        copyVector(&hook->reel.anchor, &hook->lighting.position);
        ++ITEM->phase;
    }
    hookDisplacement(hook, &hook->displacement, &hook->reel.lateral, &hook->reel.lift);
    stepRetrievingHook(ITEM);
    --hook->reel.frames;
    if (0.0f >= hook->reel.frames) {
        ITEM->flags |= ItemCanBounce;
        setItemAction(hook, returnHook);
    }
#ifdef COLLECT_ITEMS
    else {
        tryHookPickup(hook);
    }
#endif
    drawOutgoingHook(ITEM);
