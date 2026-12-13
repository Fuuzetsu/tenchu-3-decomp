// A live smoke cloud expands the contact volume while the shell keeps
// bouncing. Sweep with the shell radius and restore the contact radius.
#ifndef GRENADE
    SAVED_RADIUS = s.body->radius;
    s.body->radius = 10.0f;
#endif
    s.hit = moveWorldItem(s.body, &ITEM->displacement, &s.body->lighting.position,
                          &s.body->surfaceNormal, 10.0f, &s.body->lowFlags);
    copyVector(&s.body->position, &s.body->lighting.position);
#ifndef GRENADE
    s.body->radius = SAVED_RADIUS;
#endif
    if (s.hit & ItemHitFloor) {
        setItemAction(ITEM, LAND);
    } else if (s.hit) {
        if (s.hit & ItemHitCeiling)
            ITEM->displacement.y = 0.0f;
#ifdef GRENADE
        setItemAction(ITEM, bounceWorldItem);
#else
        setItemAction(ITEM, bounceSmokeBomb);
#endif
    } else {
#ifdef INITIAL_ARC
        ITEM->displacement.y += gameFlags & Timing50Hz ? 0.6f : 0.5f;
#else
        ITEM_GRAVITY(ITEM);
#endif
    }
    drawItemModel(ITEM);
#ifndef INITIAL_ARC
    projectItemShadow(ITEM);
#endif
