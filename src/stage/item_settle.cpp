#include "item_actions.h"

// Limit the downward support probe to one item per manager update.
// Returns 0 while waiting, 1 with support or 2 after losing the floor.
int checkItemSupport(WorldItem *item)
{
    if ((item->flags & ItemOnSpecialFloor) && !itemManager->floorChecked) {
        ++item->floorTimer;
        if (item->floorTimer > 20) {
            int hit;
            Vec4 delta;
            delta.x = 0.0f;
            delta.y = 40.0f;
            delta.z = 0.0f;
            delta.w = 0.0f;
            itemManager->floorChecked = 1;
            item->floorTimer = 0;
            hit = moveWorldItem(item, &delta, &item->lighting.position, &item->surfaceNormal,
                                10.0f, &item->lowFlags);
            copyVector(&item->position, &item->lighting.position);
            return hit & ItemHitFloor ? 1 : 2;
        }
    }
    return 0;
}

#define ITEM ((WorldItem *)data)

void settleWorldItem(void *data)
{
#define REGISTER_PICKUP
#include "item_settle.inl"
#undef REGISTER_PICKUP
}

void landKey(void *data)
{
    WorldItem *key = ITEM;
#define REGISTER_PICKUP
#define FLASH_KEY
#include "item_settle.inl"
#undef FLASH_KEY
#undef REGISTER_PICKUP
}

void updatePlacedItem(void *data)
{
#include "item_settle.inl"
}

void spinDroppedItem(void *data)
{
    ITEM->lighting.rotation.x = turnHeading(ITEM->lighting.rotation.x, 0.34906587f);
}

void discardBait(WorldItem *item, Actor *owner, ModelLighting *model)
{
    setItemAction(item, tossBaitAside);
    item->owner = owner;
    item->flags &= ~ItemReserved;
}

void waitToReplaceItem(void *data)
{
    switch (ITEM->phase) {
    case 0:
        ITEM->bodyType = 0;
        ++ITEM->phase;
    }
    if ((unsigned short)ITEM->ownerAction != ITEM->owner->action) {
        ITEM->flags &= ~ItemReserved;
        setItemAction(ITEM, updatePlacedItem);
        activateWorldItem(ITEM);
    }
    drawItemModel(ITEM);
}

void waitToTossBait(void *data)
{
    if ((unsigned short)ITEM->ownerAction != ITEM->owner->action) {
        ITEM->flags &= ~(ItemReserved | ActiveItem);
        setItemAction(ITEM, tossBaitAside);
    }
    drawItemModel(ITEM);
}

void reserveWorldItem(WorldItem *item, Actor *owner, ModelLighting *model, int toss)
{
    item->owner = owner;
    item->flags |= ItemReserved;
    item->ownerAction = owner->action;
    setItemAction(item, !toss ? waitToReplaceItem : waitToTossBait);
}
