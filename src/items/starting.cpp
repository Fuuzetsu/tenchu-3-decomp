#include "loadout.h"
#include "stage.h"

// The middle preset contains six records, but only its first is copied.
struct StartingItems {
    ItemSlot standard[4], stages20To25[6], stage17[4];
};

StartingItems startingItems = {
    {
        {ItemId::Shuriken, 4}, {ItemId::Caltrop, 4},
        {ItemId::FireArrow, 3}, {ItemId::HealingPotion, 1}
    },
    {
        {ItemId::Shuriken, 4}, {ItemId::PoisonedRice, 3},
        {ItemId::HealingPotion, 3}, {ItemId::SpreadShot, 2},
        {ItemId::Disguise, 2}, {ItemId::FireArrow, 3}
    },
    {
        {ItemId::HealingPotion, 1}, {ItemId::Shuriken, 3},
        {ItemId::PoisonedRice, 1}, {ItemId::Caltrop, 3}
    }
};

void giveStartingItems(int player)
{
    ItemSlot *preset;
    int index, size;
    switch (currentStage) {
    default:
        preset = startingItems.standard;
        size = 4;
        break;
    case 17:
        preset = startingItems.stage17;
        size = 4;
        break;
    case 20: case 21: case 22: case 23: case 24: case 25:
        preset = startingItems.stages20To25;
        size = 1;
    }
    for (index = 0; index < size; ++index) {
        loadouts[player].slots[loadouts[player].size].count = preset[index].count;
        loadouts[player].slots[loadouts[player].size].item = preset[index].item;
        loadouts[player].slots[loadouts[player].size].radius = 0x10;
        ++loadouts[player].size;
    }
}
