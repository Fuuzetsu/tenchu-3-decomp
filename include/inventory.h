#pragma once

#include "loadout.h"

struct InventoryStorage {
    union {
        struct {
            Loadout backup[2];
            Inventory players[2];
        };
        // During the item-room fly-in, empty cells use stock index -1.
        // That word is the end of player two's backup loadout on Xbox.
        struct {
            unsigned char prefix[2 * sizeof(Loadout) - sizeof(Stock)];
            Stock openingStock[67];
        };
    };
};

extern InventoryStorage inventoryStorage;
