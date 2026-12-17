#include "inventory.h"
#include "loadout.h"
#include "stage.h"

extern "C" void *memset(void *dest, int value, unsigned size);

Loadout loadouts[2];

void resetInventory(int player)
{
    memset(&inventoryStorage.players[player], 0, sizeof(Inventory));
    for (int i = 0; i < 66; ++i) {
        inventoryStorage.players[player].stock[i].flags = itemDefaults[i].flags;
        inventoryStorage.players[player].stock[i].count = 0;
    }
    loadouts[player].size = 0;
    loadouts[player].selected = 0;
    loadouts[player].cursor = 0;
    loadouts[player].lastCursor = 0;
    loadouts[player].deferredUse = 0;
}

void resetLoadout(int player)
{
    loadouts[player].size = 1;
    loadouts[player].selected = 0;
    loadouts[player].cursor = 0;
    loadouts[player].lastCursor = 0;
    loadouts[player].previous = -1;
    loadouts[player].deferredUse = 0;
    loadouts[player].slots[0].count = 1;
    loadouts[player].slots[0].item = ItemId::GrapplingHook;
    loadouts[player].slots[0].radius = 0x10;
    extraItems[player].size = 0;
}

void setupLoadout(int player, int reset)
{
    loadouts[player].selected = 0;
    loadouts[player].cursor = 0;
    loadouts[player].lastCursor = 0;
    loadouts[player].deferredUse = 0;
    loadouts[player].stockReward = -1;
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
        loadouts[player].quickItem = ItemId::HealingPotion;
    }
}
