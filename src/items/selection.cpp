#include "loadout.h"

ItemList extraItems[2];

int playerHasItem(int player, int code)
{
    int found = 0;
    int i;
    code -= ItemCodeBase;
    for (i = 0; i < loadouts[player].size; ++i) {
        if (code == loadouts[player].slots[i].item)
            break;
    }
    if (i >= loadouts[player].size)
        return 0;
    return 1;
}

int removePlayerItem(int player, int code)
{
    int found = 0;
    int i;
    code -= ItemCodeBase;
    for (i = 0; i < loadouts[player].size; ++i) {
        if (code == loadouts[player].slots[i].item)
            break;
    }
    if (i >= loadouts[player].size)
        return 0;

    // This variant copies one spare slot before reducing the size.
    for (; i < loadouts[player].size; ++i) {
        loadouts[player].slots[i].item = loadouts[player].slots[i + 1].item;
        loadouts[player].slots[i].count = loadouts[player].slots[i + 1].count;
        loadouts[player].slots[i].radius = loadouts[player].slots[i + 1].radius;
    }
    --loadouts[player].size;
    return 1;
}

void setExtraItem(int player, int item)
{
    int i;
    if (extraItems[player].size >= MaxCarriedTypes)
        return;
    for (i = 0; i < extraItems[player].size; ++i) {
        if (extraItems[player].slots[i].item == item)
            break;
    }
    if (i == extraItems[player].size)
        ++extraItems[player].size;
    extraItems[player].slots[i].item = item;
    extraItems[player].slots[i].count = 2;
    extraItems[player].slots[i].blink = 10;
}
