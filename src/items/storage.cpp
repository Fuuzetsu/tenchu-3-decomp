#include "inventory.h"
#include "loadout.h"

// Slot zero is the default reusable item. Only return the other stacks.
void storeLoadout(int player)
{
    for (int i = 1; i < loadouts[player].size; ++i)
        addStock(player, loadouts[player].slots[i].item + ItemCodeBase,
                 loadouts[player].slots[i].count);

    if (loadouts[player].pendingItem != -1) {
        addStock(player, loadouts[player].pendingItem + ItemCodeBase, 1);
        loadouts[player].pendingItem = -1;
    }
    clearCarriedItems(player);
}

void storeEquipment(int player)
{
    Loadout *list = &loadouts[player];
    int i;
    for (i = 1; i < list->size; ++i) {
        ItemSlot *slot = &list->slots[i];
        if (itemDefaults[slot->item].flags & ExchangeEquipment)
            addStock(player, slot->item + ItemCodeBase, slot->count);
    }
}

void addStock(int player, int code, int count)
{
    code -= ItemCodeBase;
    inventoryStorage.players[player].stock[code].flags |= StockUnlocked;
    inventoryStorage.players[player].stock[code].count += count;
    if (inventoryStorage.players[player].stock[code].count > 99)
        inventoryStorage.players[player].stock[code].count = 99;
}

void clearCarriedItems(int player)
{
    loadouts[player].size = 1;
    loadouts[player].selected = 0;
    loadouts[player].cursor = 0;
    loadouts[player].lastCursor = 0;
}
