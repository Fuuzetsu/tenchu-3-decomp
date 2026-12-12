#include "loadout.h"

extern short currentStage;

// The middle preset contains six records, but only its first is copied.
struct StartingItems {
    ItemSlot standard[4], stages20To25[6], stage17[4];
};

StartingItems startingItems = {
    { {5, 4}, {8, 4}, {18, 3}, {3, 1} },
    { {5, 4}, {12, 3}, {3, 3}, {23, 2}, {20, 2}, {18, 3} },
    { {3, 1}, {5, 3}, {12, 1}, {8, 3} }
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
        loadouts[player].slots[loadouts[player].size].flags = 0x10;
        ++loadouts[player].size;
    }
}
