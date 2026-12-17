#include "item_actions.h"
#include "linkage.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "view.h"

WorldItem *spawnItemByCode(Actor *owner, int code, int mode)
{
    TaskCallback callback = setupWorldItem;
    unsigned flags = 0;
    WorldItem *current;
    switch (code) {
    default:
        break;
    case ItemCodeBase:
    case ItemCodeBase + 2:
    case ItemCodeBase + 17:
    case ItemCodeBase + 20:
    case ItemCodeBase + ItemId::DoorKey:
    case ItemCodeBase + ItemId::PowderBox:
    case ItemCodeBase + 51:
    case ItemCodeBase + 52:
        flags = KeepItem;
        break;
    case ItemCodeBase + 22:
        if (!mode) {
            flags = KeepItem;
            callback = setupRevivalItem;
        }
    }
    current = (WorldItem *)allocateWorldItem(callback, callback, flags);
    if (current) {
        initWorldItem(current, &current->lighting.position, code, flags);
        if (owner) {
            current->owner = owner;
            current->ownerAction = owner->action;
        } else {
            current->owner = 0;
            current->ownerAction = -1;
        }
        current->spawnMode = mode;
        switch (code) {
        case ItemCodeBase:
            resetHookState(current);
            break;
        case ItemCodeBase + 22:
            current->spawnMode = mode;
        }
        current->phase = 0;
    }
    return current;
}

WorldItem *spawnItemVariant(Actor *owner, int id, int mode, short variant)
{
    WorldItem *item = spawnItemByCode(owner, id + ItemCodeBase, mode);
    if (item)
        item->variant = variant;
    return item;
}

WorldItem *spawnItem(Actor *owner, int id, int mode)
{
    return spawnItemByCode(owner, id + ItemCodeBase, mode);
}

void setupWorldItem(void *data)
{
    WorldItem *current = (WorldItem *)data;
    Actor *actor;
    switch (current->phase) {
    case 0:
        initSharedModel(&current->lighting, 0, 0, &legacyItems[current->category - ItemCodeBase], 0);
        ++current->phase;
        current->lighting.unknown166 = 30;
    case 1:
        initBaseMotion(&current->lighting, 0);
        switch (current->spawnMode) {
        default:
            current->action = itemDefinitions[current->category - ItemCodeBase].actions[ItemHeld];
            current->areaLayer = current->owner->areaLayer;
            break;
        case 5:
        case 7:
            current->action = updateDroppedItem;
            zeroVector(&current->lighting.rotation);
            jointPosition(&current->lighting.position, &current->owner->lighting, 9);
            current->lighting.position.w = 1.0f;
            copyVector(&current->position, &current->lighting.position);
            current->areaLayer = current->owner->areaLayer;
            break;
        case 3:
            actor = current->owner;
            current->action = itemDefinitions[current->category - ItemCodeBase].actions[ItemReleased];
            copyVector(&current->position, &(*actor->cameraSlot)->eye);
            copyVector(&current->lighting.position, &current->position);
            current->lighting.position.w = 1.0f;
            attachModel(&current->lighting, 0, 0, 0);
            current->areaLayer = current->owner->areaLayer;
            break;
        case 10:
            current->action = itemDefinitions[current->category - ItemCodeBase].actions[ItemReleased];
        }
        switch (current->category) {
        case ItemCodeBase + 13:
            advanceRiceColor();
            applyRiceColor(&current->lighting);
        default:
            break;
        case ItemCodeBase + 8:
            current->flags |= NoItemShadow;
            break;
        case ItemCodeBase + 30:
            createPinwheelBlade(current);
        case ItemCodeBase + 15:
        case ItemCodeBase + 22:
            current->flags |= NoItemShadow;
        }
        current->update = updateWorldItem;
        current->alternate = current->category == ItemCodeBase + ItemId::DoorKey ? drawWorldKey : drawWorldItem;
        current->lighting.viewDetail[1] = 128;
        current->lighting.viewDetail[0] = 128;
        current->postAction = emptyTask;
        current->phase = 0;
    }
}

void setupRevivalItem(void *data)
{
    Task *task = (Task *)data;
    WorldItem *item = (WorldItem *)data;
    switch (item->phase) {
    case 0:
        initSharedModel(&item->lighting, 0, 0, &legacyItems[66], 0);
        item->lighting.unknown166 = 30;
        ++item->phase;
    case 1:
        initBaseMotion(&item->lighting, 0);
        item->action = itemDefinitions[item->category - ItemCodeBase].actions[ItemHeld];
        task->update = updateWorldItem;
        task->alternate = drawWorldItem;
        item->lighting.viewDetail[1] = 128;
        item->lighting.viewDetail[0] = 128;
        item->postAction = emptyTask;
        item->phase = 0;
        item->flags |= NoItemShadow;
        copyVector(&item->lighting.rotation, &item->owner->rotation);
        copyVector(&item->rotation, &item->lighting.rotation);
    }
}

void releaseHeldItem(void *data)
{
    WorldItem *item = (WorldItem *)data;
    detachWorldItem(item, item->joint);
    setItemAction(item, itemDefinitions[item->category - ItemCodeBase].actions[ItemReleased]);
    item->flags &= ~ItemAttached;
}

void resetHookState(WorldItem *item)
{
    item->grapple.points = 0;
}

DATA_SECTION Vec4 riceColors[5] = {
    {44, 44, 44, 128}, {46, 27, 29, 128}, {6, 23, 33, 128},
    {29, 37, 17, 128}, {48, 46, 27, 128}
};

void applyRiceColor(ModelLighting *model)
{
    int index = itemManager->riceColor % 5;
    copyVector(&model->lightScale, &riceColors[index]);
}

void advanceRiceColor()
{
    ++itemManager->riceColor;
    if (itemManager->riceColor > 99)
        itemManager->riceColor = 0;
}

WorldItem *createPinwheelBlade(WorldItem *item)
{
    unsigned flags = KeepItem;
    WorldItem *current = (WorldItem *)allocateWorldItem(setupPinwheelBlade, setupPinwheelBlade, flags);
    if (current) {
        current->parentItem = item;
        initWorldItem(current, &item->lighting.position, ItemCodeBase + 30, flags);
        current->flags = 0;
        current->phase = 0;
    }
    return current;
}
