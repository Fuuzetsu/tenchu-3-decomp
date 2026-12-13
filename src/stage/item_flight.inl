    RESULT = moveWorldItem(BODY, &ITEM->displacement, &BODY->lighting.position,
                           &BODY->surfaceNormal, 10.0f, &BODY->lowFlags);
    copyVector(&BODY->position, &BODY->lighting.position);
    if (RESULT & ItemHitFloor) {
        setItemAction(ITEM, CONTACT_ACTION(ITEM, ItemGround));
    } else if (RESULT) {
        if (RESULT & ItemHitCeiling)
            ITEM->displacement.y = 0.0f;
        setItemAction(ITEM, CONTACT_ACTION(ITEM, ItemObstacle));
    } else {
        ITEM_GRAVITY(ITEM);
    }
