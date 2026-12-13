#include "body_list.h"
#include "enemy.h"
#include "item_manager.h"
#include "model_motion.h"

void initWorldItem(WorldItem *item, const Vec4 *position, int category, unsigned flags)
{
    zeroVector(&item->lighting.rotation);
    item->lighting.position.w = 1.0f;
    item->ripplePhase = 0;
    initBody(item, position, &item->lighting.rotation, 5.0f, -10.0f, category);
    item->bodyType = 2;
    item->shape = 0;
    item->collisionFlags = 0;
    item->flags9a = 0;
    item->flags9b = 0;
    item->impactTime = 160;
    item->areaLayer = 0;
    item->flags = flags;
    item->floorTimer = 0;
    item->joint = 7;
    item->postAction = emptyTask;
    initItemShadow(&item->shadow, position, 1.0f);
}

void activateWorldItem(WorldItem *item)
{
    item->bodyType = 2;
    item->shape = 0;
    item->flags |= ActiveItem;
}

void setItemAction(WorldItem *item, TaskCallback action)
{
    item->action = action;
    item->phase = 0;
}

void setItemOwnerAction(WorldItem *item, short action)
{
    item->ownerAction = action;
}

void registerWorldItem(WorldItem *item)
{
    if (!(item->flags & ItemRegistered)) {
        int result = registerActor(item);
        item->flags |= ItemRegistered;
        assignActorSerial(item);
    }
}

void unregisterWorldItem(WorldItem *item)
{
    if (item->flags & ItemRegistered) {
        unregisterActor(item);
        item->flags &= ~ItemRegistered;
    }
}

void makeItemNoticeable(WorldItem *item)
{
    if (!(item->flags & ItemNoticeable)) {
        int result = registerNoticeableItem(item);
        item->flags |= ItemNoticeable;
    }
}

void stopItemNotice(WorldItem *item)
{
    if (item->flags & ItemNoticeable) {
        unregisterNoticeableItem(item);
        // The game keeps just this bit, even after removal from the list.
        item->flags &= ItemNoticeable;
    }
}

void retireWorldItem(WorldItem *item)
{
    item->flags |= RetireItem;
    item->bodyType = 0;
    item->shape = 0;
}

void shutdownWorldItem(void *data)
{
    WorldItem *current = (WorldItem *)data;
    WorldItem *component;
    CompoundBody *attachment;
    switch (current->phase) {
    case 0:
        current->alternate = 0;
        current->lighting.renderFlags |= 0x400;
        switch (current->category) {
        case ItemCodeBase + 9:
            unregisterWorldItem(current);
            break;
        case ItemCodeBase + 12:
        case ItemCodeBase + 25:
            unregisterWorldItem(current);
            stopItemNotice(current);
            break;
        case ItemCodeBase + 23:
            untrackWorldItem(current, current->ringIndex);
            unregisterWorldItem(current);
            break;
        case ItemCodeBase + 8:
            component = current;
            attachment = component->compound;
            if (attachment)
                attachment->parts[component->part] = 0;
            break;
        case ItemCodeBase + 5:
        case ItemCodeBase + 6:
        case ItemCodeBase + 55:
            untrackWorldItem(current, current->alternateRingIndex);
        default:
            unregisterWorldItem(current);
        }
        ++current->phase;
        break;
    case 1:
        if (!(current->flags & SkipItemModelRelease))
            releaseLegacyModel(&current->lighting);
    case 2:
        current->phase = 3;
    case 3:
        releaseWorldItem((Task *)data);
    }
}

void updateWorldItem(void *data)
{
    Task *slot = (Task *)data;
    WorldItem *instance = (WorldItem *)data;
    if ((instance->flags & (RetireItem | FallenItem)) || (stageSignals & EndStage) ||
        instance->lighting.position.y >= 200.0f) {
        slot->update = shutdownWorldItem;
        instance->phase = 0;
        shutdownWorldItem(data);
        return;
    }
    instance->action(instance);
    instance->postAction(instance);
    if (instance->category != ItemCodeBase + 2 && !(instance->flags & (FallenItem | ItemAttached))) {
        instance->areaLayer = enemyAreaLayer(&instance->position, instance->areaLayer);
        if (inFallZone(&instance->position, instance->areaLayer))
            instance->flags |= FallenItem;
    }
}
