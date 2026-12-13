    switch (ITEM->phase) {
    case 0:
        ITEM->shadow.center.x = ITEM->lighting.position.x;
        ITEM->shadow.center.y = ITEM->lighting.position.y;
        ITEM->shadow.center.z = ITEM->lighting.position.z;
        ITEM->shadow.center.w = ITEM->lighting.position.w;
        ITEM->shadow.center.y += 8.0f;
#ifdef REGISTER_PICKUP
        ITEM->radius = 30.0f;
        ITEM->height = -20.0f;
        activateWorldItem(ITEM);
        registerWorldItem(ITEM);
#endif
#ifdef FLASH_KEY
        key->flashTime = 0;
#endif
        ++ITEM->phase;
    }
    if (checkItemSupport(ITEM) == 2) {
        setItemAction(ITEM, throwWorldItem);
        ITEM->spawnMode = 9;
        ITEM->flags &= ~ActiveItem;
    }
#ifdef FLASH_KEY
    flashItemKey(key);
#endif
    drawItemModel(ITEM);
    reuseItemShadow(ITEM);
    staggerItemContact(ITEM, 2, 0);
