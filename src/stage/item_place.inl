    WorldItem *placed = ITEM;
    switch (ITEM->phase) {
    case 0:
#ifdef POWDER_BOX
        if (ITEM->flags & ItemCulled) {
            if (!itemOwnerMovedOn(ITEM))
                break;
            ITEM->flags &= ~ItemCulled;
        }
#else
        if ((ITEM->flags & ItemCulled) && itemOwnerMovedOn(ITEM)) {
            ITEM->flags &= ~ItemCulled;
            dropWorldItem(ITEM);
            break;
        }
#endif
        ITEM->phase = tryPlaceItem(placed);
#ifdef RICE
        break;
#else
        return;
#endif
    case 1:
#ifdef TRAP
        // The 50 Hz path compares an integer counter with a fractional value.
        if (placed->actionTime++ == (gameFlags & Timing50Hz ? 14.4f : 12.0f)) {
#else
        if (placed->actionTime++ == (gameFlags & Timing50Hz ? 10 : 12)) {
#endif
            collectWorldItem(placed->owner, placed);
            retireWorldItem(ITEM);
        }
#ifdef RICE
        break;
#else
        return;
#endif
    case 2:
#ifndef RICE
        playActorSound(23, placed);
#endif
        setItemAction(ITEM, CONTACT_ACTION(ITEM, ItemGround));
#ifdef RICE
        playActorSound(23, placed);
#endif
#ifdef POWDER_BOX
        placed->lighting.rotation.y = placed->owner->rotation.y;
#endif
    }
#ifndef RICE
    drawItemModel(ITEM);
#endif
