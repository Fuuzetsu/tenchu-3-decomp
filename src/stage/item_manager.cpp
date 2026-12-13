#include "item_manager.h"
#include "controller.h"
#include "linkage.h"
#include "settings.h"

DATA_SECTION unsigned itemRegionValue = 0xdf20;

ItemManager *startItemManager()
{
    Task *current;
    int i;
    if (onlineSessionActive() && !isSessionHost()) {
        itemManager = (ItemManager *)createTask(updateRemoteItemManager, 10000, sizeof(ItemManager), "Items");
        if (itemManager) {
            itemManager->count = 0;
            itemManager->phase = 0;
            itemManager->alternate = updateRemoteItemManager;
            itemManager->group = 17;
        }
    } else {
        itemManager = (ItemManager *)createTask(updateItemManager, 10000, sizeof(ItemManager), "Items");
    }
    if (itemManager) {
        itemManager->first = itemManager->last = 0;
        itemManager->available = &itemManager->slots[0];
        itemManager->count = 0;
        itemManager->phase = 0;
        itemManager->frame = 0;
        itemManager->contactIndex = 0;
        itemManager->ringIndex = 0;
        for (i = 0; i < 8; ++i)
            itemManager->soundDelay[i] = 0;
        for (i = 0; i < 16; ++i)
            itemManager->ring[i] = 0;
        itemManager->unknown32 = 0;
        itemManager->alternate = drawItemManager;
        itemManager->group = 17;
        itemManager->timedSource = 0;
        itemManager->time = 0;
        itemManager->flags = 0;
        for (i = 0; i < 64; ++i) {
            current = &itemManager->slots[i];
            current->next = i == 63 ? 0 : &itemManager->slots[i] + 1;
        }
        startItemShadows();
        itemRegionValue = useDefaultRegionLayout() ? 0xdf20 : 0x4be0;
    }
    return itemManager;
}

void updateItemManager(void *data)
{
    ItemManager *items = (ItemManager *)data;
    unsigned i;
    Task *item;
    for (i = 0; i < 8; ++i)
        if (items->soundDelay[i] > 0)
            --items->soundDelay[i];
    if (items->time > 0)
        --items->time;
    if (stageActors.alertLevel != 2)
        itemManager->flags &= ~0x8000;
    ++items->frame;
    items->contactIndex = items->frame;
    items->unknown37 = 0;
    item = items->last;
    while (item) {
        item->update(item);
        item = item->prev;
    }
    items->unknown34 = 0;
    switch (items->phase) {
    case 0:
        if (!(stageSignals & EndStage))
            break;
        ++items->phase;
    case 1:
        if (!items->count) {
            destroyTask((Task *)data);
            itemManager = 0;
        }
    }
}

void drawItemManager(void *data)
{
    ItemManager *items = (ItemManager *)data;
    Task *item = items->last;
    while (item) {
        if (item->alternate)
            item->alternate(item);
        item = item->prev;
    }
}

void updateRemoteItemManager(void *data)
{
    ItemManager *items = (ItemManager *)data;
    switch (items->phase) {
    case 0:
        if (!(stageSignals & EndStage))
            break;
        ++items->phase;
    case 1:
        if (!items->count) {
            destroyTask((Task *)data);
            itemManager = 0;
        }
    }
}
