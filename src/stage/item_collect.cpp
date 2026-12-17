#include "enemy.h"
#include "item_actions.h"

// The enemy reacts to the item it reached, including when the bag
// receives a different code from a bundle.
void alertOnPickup(Actor *actor)
{
    if (actor->category >= 5100 && actor->category <= 5300)
        return;
    switch (actor->interactionItem->category) {
    case ItemCodeBase + 5:
    case ItemCodeBase + 6:
    case ItemCodeBase + 9:
    case ItemCodeBase + 11:
    case ItemCodeBase + 13:
    case ItemCodeBase + 15:
    case ItemCodeBase + 17:
    case ItemCodeBase + 19:
    case ItemCodeBase + 20:
    case ItemCodeBase + 22:
    case ItemCodeBase + 24:
    case ItemCodeBase + 26:
    case ItemCodeBase + 27:
    case ItemCodeBase + 29:
    case ItemCodeBase + 30:
    case ItemCodeBase + 59:
        if (actor->alertState != 8)
            actor->alertState = 2;
    }
}

void collectWorldItem(Actor *actor, WorldItem *item)
{
    unsigned short amount, category;
    WorldItem *bundle;
    switch (item->category) {
    case ItemCodeBase + 56:
    case ItemCodeBase + 57:
        addCollectedFunds(actor, item->variant);
        if (actor->playerIndex < 2)
            setExtraItem(actor->playerIndex, 56);
        break;
    default:
        if (item->category == ItemCodeBase + 53) {
            bundle = item;
            category = bundle->contents;
            amount = bundle->quantity;
        } else {
            category = item->category;
            amount = 1;
        }
        if (category == ItemCodeBase + 45)
            actor->statusFlags |= 0x40;
        // addItem returns zero on a full bag. The caller checks only -1.
        if (addItem(category, &actor->bag, amount) != -1) {
            if (isPlayerActor(actor)) {
                setExtraItem(actor->playerIndex, category - ItemCodeBase);
                if (item->category == ItemCodeBase + ItemId::PowderBox) {
                    actor->bag.pickupStatus = 1;
                    actor->bag.pickupTimer = 60;
                }
            } else {
                alertOnPickup(actor);
            }
        }
    }
}
