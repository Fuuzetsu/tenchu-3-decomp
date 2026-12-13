#include "body_list.h"
#include "item_manager.h"

Task *allocateWorldItem(TaskCallback update, TaskCallback draw, unsigned short flags)
{
    ItemManager *manager = itemManager;
    Task *current;
    WorldItem *record, *component, *item;
    int part;
    CompoundBody *attachment;
    // With four slots left, flag the oldest eligible item for later
    // retirement. This allocation still needs a free slot of its own.
    if (manager->count >= 60) {
        current = manager->last;
        while (current) {
            record = (WorldItem *)current;
            if (!(record->flags & KeepItem) && !(record->flags & (RetireItem | ItemReserved))) {
                if (record->category == ItemCodeBase + 8) {
                    component = (WorldItem *)record;
                    attachment = component->compound;
                    if (attachment) {
                        for (part = 0; part < 4; ++part)
                            if (attachment->parts[part] == component)
                                attachment->parts[part] = 0;
                    }
                }
                record->flags |= RetireItem;
                break;
            }
            current = current->prev;
        }
    }
    if (!manager->available)
        return 0;
    current = manager->available;
    manager->available = current->next ? current->next : 0;
    current->prev = 0;
    current->next = manager->first;
    manager->first = current;
    if (current->next)
        current->next->prev = current;
    else
        manager->last = current;
    current->update = update;
    current->alternate = draw;
    item = (WorldItem *)current;
    item->phase = 0;
    item->owner = 0;
    item->flags = flags;
    ++manager->count;
    return current;
}

void releaseWorldItem(Task *task)
{
    ItemManager *manager = itemManager;
    if (task) {
        if (task->prev)
            task->prev->next = task->next;
        else
            manager->first = task->next;
        if (task->next)
            task->next->prev = task->prev;
        else
            manager->last = task->prev;
        task->next = manager->available;
        manager->available = task;
        --manager->count;
    }
}

short trackWorldItem(WorldItem *item)
{
    ++itemManager->ringIndex;
    if (itemManager->ringIndex >= 16)
        itemManager->ringIndex = 0;
    if (itemManager->ring[itemManager->ringIndex])
        itemManager->ring[itemManager->ringIndex]->flags &= ~ItemInRing;
    itemManager->ring[itemManager->ringIndex] = item;
    item->flags |= ItemInRing;
    return itemManager->ringIndex;
}

void untrackWorldItem(WorldItem *item, short index)
{
    if (item->flags & ItemInRing) {
        item->flags &= ~ItemInRing;
        itemManager->ring[index] = 0;
    }
}
