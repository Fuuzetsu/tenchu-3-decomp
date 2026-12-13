#include "inventory.h"
#include "loadout.h"
#include "save.h"
#include "results.h"
#include "linkage.h"

DATA_SECTION signed char persistentItems[66] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
    0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0,
    0, 0,
};

void saveInventory(int player)
{
    Inventory *current = &inventoryStorage.players[player];
    unsigned short character = missionStats[player].character;
    int i, write;
    if (!inventoryStorage.players[player].active)
        return;
    write = 0;
    for (i = 0; i < 66; ++i) {
        if ((current->stock[i].flags & StockUnlocked) && persistentItems[i]) {
            progress.inventory[character].items[write].id = (signed char)i;
            progress.inventory[character].items[write].count = (unsigned char)current->stock[i].count;
            ++write;
        }
    }
    for (; write < 32; ++write) {
        progress.inventory[character].items[write].id = -1;
        progress.inventory[character].items[write].count = 0;
    }
}

void grantAllItems()
{
    int player, slot, code, out;
    unsigned char quantity;
    for (player = 0; player < 3; ++player) {
        out = 0;
        for (slot = 0; slot < 32; ++slot) {
            code = itemMenu[player][slot].id;
            if (code >= 0) {
                progress.inventory[player].items[out].id = (signed char)code;
                quantity = itemLimits[code].stockLimit < 100 ? itemLimits[code].stockLimit : 100;
                progress.inventory[player].items[out].count = quantity;
                ++out;
            }
        }
        for (; out < 32; ++out) {
            progress.inventory[player].items[out].id = -1;
            progress.inventory[player].items[out].count = 0;
        }
    }
}
