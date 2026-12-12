#include "loadout.h"

extern "C" void *memset(void *dest, int value, unsigned size);
extern short currentStage;
extern int stage2ItemAction(int item);
extern int stage3ItemAction(int item);
extern int stage4ItemAction(int item);
extern int defaultItemAction(int item);

Loadout loadouts[2];

void resetInventory(int player)
{
    memset(&inventories[player], 0, sizeof(Inventory));
    for (int i = 0; i < 66; ++i) {
        inventories[player].stock[i].flags = itemDefaults[i].flags;
        inventories[player].stock[i].count = 0;
    }
    loadouts[player].size = 0;
    loadouts[player].selected = 0;
    loadouts[player].cursor = 0;
    loadouts[player].lastCursor = 0;
    loadouts[player].pending = 0;
}

void resetLoadout(int player)
{
    loadouts[player].size = 1;
    loadouts[player].selected = 0;
    loadouts[player].cursor = 0;
    loadouts[player].lastCursor = 0;
    loadouts[player].previous = -1;
    loadouts[player].pending = 0;
    loadouts[player].slots[0].count = 1;
    loadouts[player].slots[0].item = 0;
    loadouts[player].slots[0].flags = 0x10;
    extraItems[player].size = 0;
}

void setupLoadout(int player, int reset)
{
    loadouts[player].selected = 0;
    loadouts[player].cursor = 0;
    loadouts[player].lastCursor = 0;
    loadouts[player].pending = 0;
    loadouts[player].pendingItem = -1;
    switch (currentStage) {
    case 2:
        loadouts[player].stageAction = stage2ItemAction;
        break;
    case 3:
        loadouts[player].stageAction = stage3ItemAction;
        break;
    case 4:
        loadouts[player].stageAction = stage4ItemAction;
        break;
    default:
        loadouts[player].stageAction = defaultItemAction;
    }
    if (reset == 1) {
        resetLoadout(player);
        loadouts[player].unknown08 = 0;
        loadouts[player].unknown0c = 3;
    }
}
