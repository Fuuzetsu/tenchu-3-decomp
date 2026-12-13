    // Four launches share a short upward arc followed by a drifting fall.
    struct {
        Vec4 next;
        Actor *owner;
        Vec4 tail, left, right, head, step;
        float wave, lift;
        WorldItem *shot;
        Vec4 target;
    } s;
#ifdef DART
    int hit;
#endif
    s.shot = ITEM;
    s.lift = 0.0f;
    switch (ITEM->phase) {
    case 0:
#if defined(MAGAZINE)
        ITEM->bodyType = 2;
        ITEM->shape = 0;
        ITEM->radius = 30.0f;
        ITEM->height = 30.0f;
        ITEM->damage = 0.0f;
        ITEM->flags |= IgnoreItemOwner;
#elif defined(DART)
        ITEM->flags |= IgnoreItemOwner;
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->damageFlags = 0x70100;
        ITEM->collisionFlags |= 5;
        ITEM->damage = 1.0f;
        ITEM->radius = 15.0f;
#else
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->damageFlags = 0x30000;
        ITEM->collisionFlags |= 5;
        ITEM->damage = 10.0f;
#ifdef SHURIKEN
        if (ITEM->owner && ITEM->owner->category == 3)
            ITEM->damage += 2.0f;
        ITEM->radius = 20.0f;
        ITEM->height = 10.0f;
#else
        ITEM->radius = 20.0f;
        ITEM->height = 30.0f;
#endif
#endif
        registerWorldItem(ITEM);
#ifdef DART
        aimDart(ITEM, &s.target);
        copyVector(&ITEM->lighting.rotation, &ITEM->owner->lighting.rotation);
        s.shot->initialYaw = ITEM->lighting.rotation.y;
#else
        aimProjectile(ITEM, &s.target, gameFlags & Timing50Hz ? 28.8f : 24.0f);
#endif
        s.shot->arcFrames = s.target.y - ITEM->lighting.position.y;
        s.shot->arcFrames /= ITEM->displacement.y;
        if (s.shot->arcFrames > 75.0f)
            s.shot->arcFrames = 75.0f;
        ITEM->displacement.w = 0.0f;

        s.left.x = -2; s.left.y = 0; s.left.z = 0; s.left.w = 1;
        s.right.x = 2; s.right.y = 0; s.right.z = 0; s.right.w = 1;
        s.head.x = 32; s.head.y = 32; s.head.z = 32; s.head.w = 128;
        s.tail.x = 32; s.tail.y = 32; s.tail.z = 32; s.tail.w = 0;
        s.shot->alternateRingIndex = trackWorldItem(ITEM);
        initMotionTrail(&itemManager->trails[s.shot->alternateRingIndex],
                        &s.left, &s.right, &s.head, &s.tail);
#ifdef DART
        ITEM->alternate = redrawDart;
#else
        ITEM->alternate = redrawSpinningItem;
#endif
        ++ITEM->phase;
        s.shot->arcAngle = 0.0f;
        s.shot->verticalDrift = -0.8f;
#ifdef NEEDLE
        ITEM->flags |= IgnoreItemOwner;
#endif
        s.shot->travelScale = 1.0f;
#ifdef SHURIKEN
        ITEM->flags |= IgnoreItemOwner;
#endif
    case 1:
        s.shot->arcAngle += 6.2831855f / s.shot->arcFrames;
        if (3.1415927f > s.shot->arcAngle) {
            s.shot->arcAngle = wrapAngle(s.shot->arcAngle);
            s.wave = sine(s.shot->arcAngle);
            s.lift += 0.4f * s.wave;
#if defined(NEEDLE) || defined(DART)
            break;
#endif
        } else {
            ++ITEM->phase;
        }
    case 2:
#ifdef SHURIKEN
        s.shot->verticalDrift += gameFlags & Timing50Hz ? 0.072f : 0.06f;
#elif defined(MAGAZINE)
        s.shot->verticalDrift += gameFlags & Timing50Hz ? 0.2f * 1.2f : 0.2f;
#else
        s.shot->verticalDrift += gameFlags & Timing50Hz ? 0.1f * 1.2f : 0.1f;
#endif
#ifdef MAGAZINE
        s.shot->travelScale -= gameFlags & Timing50Hz ? 0.00012f : 0.0001f;
#else
        s.shot->travelScale -= gameFlags & Timing50Hz ? 0.00006f : 0.00005f;
#endif
        if (0.0f > s.shot->travelScale)
            s.shot->travelScale = 0.0f;
        s.lift += s.shot->verticalDrift;
#ifndef DART
        // Only the dart bypasses the first of the two scale operations.
        scaleXYZInPlace(&ITEM->displacement, s.shot->travelScale);
#endif
        scaleXYZ(&ITEM->displacement, &ITEM->displacement, s.shot->travelScale);
    }

    if (ITEM->flags & ItemInFlight) {
        copyVector(&s.step, &ITEM->displacement);
        s.step.y += s.lift;
        if (s.step.y > (gameFlags & Timing50Hz ? 35.0f : 45.0f))
            s.step.y = gameFlags & Timing50Hz ? 35.0f : 45.0f;
    } else {
        s.owner = s.shot->owner;
        s.next.x = s.shot->position.x + ITEM->displacement.x;
        s.next.z = s.shot->position.z + ITEM->displacement.z;
        s.step.x = s.next.x - s.owner->lighting.position.x;
        s.step.y = FLOAT_COMPONENT(ITEM->displacement.y);
        s.step.z = s.next.z - s.owner->lighting.position.z;
        s.shot->position.x = s.owner->lighting.position.x;
        s.shot->position.z = s.owner->lighting.position.z;
        ITEM->flags |= ItemInFlight;
    }
#ifdef DART
    hit = traceItemStep(s.shot, &s.step, &s.shot->lighting.position);
    copyVector(&s.shot->position, &s.shot->lighting.position);
    if (hit)
        setItemAction(ITEM, hitDart);
    drawDart(ITEM);
#else
#ifdef NEEDLE
    moveNeedle(ITEM, &s.step);
    directionAngles(&s.shot->lighting.rotation, &s.step);
    drawNeedle(ITEM);
#else
#ifdef MAGAZINE
    if (!checkMagazineContact(ITEM))
        moveMagazine(ITEM, &s.step);
#else
    moveShuriken(ITEM, &s.step);
#endif
    directionAngles(&s.shot->lighting.rotation, &ITEM->displacement);
#ifdef SHURIKEN
    if (useDefaultRegionLayout())
#endif
    {
        ITEM->lighting.rotation.z = -0.7853982f;
        ITEM->rotation.y = turnHeading(ITEM->rotation.y, 0.5235988f);
    }
    drawSpinningItem(ITEM);
#endif
    projectItemShadow(ITEM);
#endif
