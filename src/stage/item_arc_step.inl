    s.hit = moveWorldItem(s.body, &ITEM->displacement, &s.body->lighting.position,
                          &s.body->surfaceNormal, 10.0f, &FLAG_OWNER->lowFlags);
    copyVector(&s.body->position, &s.body->lighting.position);
    if (s.hit & ItemHitFloor) {
        setItemAction(ITEM, GROUND);
    } else if (s.hit) {
#ifndef KEEP_CEILING_SPEED
        if (s.hit & ItemHitCeiling)
            ITEM->displacement.y = 0.0f;
#endif
        setItemAction(ITEM, OBSTACLE);
    } else {
#ifdef RATE_ADJUSTED_DRAG
        ITEM_GRAVITY(ITEM);
#else
        ITEM->displacement.y += 0.5f;
        ITEM->speed -= 0.06f;
        if (0.0f >= ITEM->speed)
            ITEM->speed = 0.0f;
#endif
    }
    drawItemModel(ITEM);
