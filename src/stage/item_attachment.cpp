#include "item_manager.h"
#include "model_draw.h"

WorldItem *nextActiveMarker(WorldItem *previous)
{
    ItemManager *manager = itemManager;
    WorldItem *item;
    if (itemManager) {
        item = !previous ? (WorldItem *)manager->last : (WorldItem *)previous->prev;
        while (item) {
            switch (item->category) {
            case ItemCodeBase + 53:
                if (!(item->flags & FromLoadout))
                    break;
            case ItemCodeBase + 13:
            case ItemCodeBase + ItemId::DoorKey:
            case ItemCodeBase + ItemId::PowderBox:
            case ItemCodeBase + 51:
            case ItemCodeBase + 52:
                if (!(item->flags & ActiveItem))
                    break;
                return item;
            }
            item = (WorldItem *)item->prev;
        }
    }
    return 0;
}

void dropAttachedBait(ModelLighting *model)
{
    ItemManager *manager = itemManager;
    ModelLighting *attached;
    Task *item;
    WorldItem *candidate;
    if (!model)
        return;
    item = manager->last;
    while (item) {
        candidate = (WorldItem *)item;
        if (candidate->category == ItemCodeBase + 12) {
            attached = ((WorldItem *)item)->lighting.parent;
            if (attached == model)
                dropWorldItem((WorldItem *)item);
        }
        item = item->prev;
    }
}

void removeAttachedItems(ModelLighting *model)
{
    ItemManager *manager = itemManager;
    ModelLighting *attached;
    Task *item = manager->last;
    WorldItem *candidate;
    while (item) {
        candidate = (WorldItem *)item;
        switch (candidate->category) {
        default:
            break;
#include "attached_items.inl"
            attached = ((WorldItem *)item)->lighting.parent;
            if (attached == model)
                retireWorldItem((WorldItem *)item);
        }
        item = item->prev;
    }
}

void removeItemsByModel(unsigned char id)
{
    ItemManager *manager = itemManager;
    ModelLighting *attached;
    Task *item = manager->last;
    WorldItem *candidate;
    while (item) {
        candidate = (WorldItem *)item;
        switch (candidate->category) {
        default:
            break;
#include "attached_items.inl"
            attached = ((WorldItem *)item)->lighting.parent;
            if (attached && attached->modelId == id)
                retireWorldItem((WorldItem *)item);
        }
        item = item->prev;
    }
}

void removeItemsByCode(int code)
{
    ItemManager *manager = itemManager;
    Task *item = manager->last;
    while (item) {
        if (((WorldItem *)item)->category == code)
            retireWorldItem((WorldItem *)item);
        item = item->prev;
    }
}

void detachWorldItem(WorldItem *item, int joint)
{
    Actor *owner = item->owner;
    jointPosition(&item->position, &owner->lighting, joint);
    attachModel(&item->lighting, 0, 0, 0);
    zeroVector(&item->lighting.rotation);
    copyVector(&item->lighting.position, &item->position);
}

void dropWorldItem(WorldItem *item)
{
    if (item) {
        float angle;
        detachWorldItem(item, item->joint);
        setItemAction(item, updateDroppedItem);
        angle = (randomUnit() + 1.0f) * 1.8849558f;
        item->heading = turnHeading(item->owner->rotation.y, angle);
        item->timer = 0;
        item->flags &= ~ItemAttached;
    }
}

void placeWorldItem(WorldItem *item, const Vec4 *position)
{
    if (item) {
        attachModel(&item->lighting, 0, 0, 0);
        copyVector(&item->lighting.position, position);
        copyVector(&item->position, &item->lighting.position);
        zeroVector(&item->lighting.rotation);
        registerWorldItem(item);
        activateWorldItem(item);
        setItemAction(item, updatePlacedItem);
        item->flags &= ~ItemAttached;
    }
}
