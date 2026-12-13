#include "actor_events.h"
#include "item_hook.h"

#define ITEM ((WorldItem *)data)

void followRetrievingHook(void *data)
{
    WorldItem *pickup = ITEM;
    switch (ITEM->phase) {
    case 0:
        unregisterWorldItem(ITEM);
        ITEM->owner = pickup->parentItem->owner;
        ++ITEM->phase;
    case 1:
        if (pickup->parentItem->flags & ItemConsumed) {
            playActorSound(21, ITEM->owner);
            collectWorldItem(ITEM->owner, pickup);
            retireWorldItem(ITEM);
            return;
        }
        if (pickup->parentItem->flags & RetireItem) {
            ITEM->flags &= ~ItemReserved;
            setItemAction(ITEM, updateDroppedItem);
            pickup->spawnMode = 5;
        }
    }
    copyVector(&pickup->position, &pickup->parentItem->position);
    pickup->position.w = 1.0f;
    copyVector(&pickup->lighting.position, &pickup->position);
    drawItemModel(ITEM);
}

int tryHookPickup(WorldItem *hook)
{
    float distance;
    int ordinal;
    WorldItem *candidate;
    if (hook->flags & (ItemTriggered | SkipItemModelRelease))
        return 0;
    if (!hook->owner)
        return 0;
    candidate = (WorldItem *)itemManager->first;
    for (ordinal = 0; ordinal < itemManager->count; ++ordinal) {
        if ((candidate->flags & ActiveItem) && !(candidate->flags & ItemReserved)) {
            distance = distanceSquared(&hook->position, &candidate->position);
            if (1728.0f > distance) {
                // A failed inventory check ends the search for this update.
                if (!canPickUpItem(hook->owner, candidate))
                    break;
                hook->flags |= ItemTriggered;
                setItemAction(hook, returnHook);
                setItemAction(candidate, followRetrievingHook);
                candidate->flags |= ItemReserved;
                candidate->parentItem = hook;
                return 1;
            }
        }
        candidate = (WorldItem *)candidate->next;
    }
    return 0;
}
