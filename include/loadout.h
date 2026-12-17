#pragma once

#include "items.h"

enum {
    ItemCodeBase = 10000,
    MaxCarriedTypes = 7,
    MaxStack = 25
};

enum ItemFlags {
    Reusable = 1,
    StockUnlocked = 2,
    ExchangeEquipment = 0x80,
    RequiresStageAction = 0x100
};

struct ItemSlot {
    short item;
    unsigned char count;
    union { unsigned char radius; signed char blink; };
};

struct Loadout {
    unsigned char size;
    signed char selected;
    signed char cursor;
    signed char lastCursor;
    signed char previous;
    signed char pending;
    short pendingItem;
    int unknown08, quickItem;
    int equipped;
    int (*stageAction)(int item);
    union {
        ItemSlot slots[MaxCarriedTypes + 1];
        struct {
            ItemSlot carried[MaxCarriedTypes];
            short pickupTimer, pickupStatus;
        };
    };
};

struct ItemList {
    unsigned char size;
    ItemSlot slots[MaxCarriedTypes];
};

extern Stock itemDefaults[66];
extern Loadout loadouts[2];
extern ItemList extraItems[2];

void resetInventory(int player);
void resetLoadout(int player);
void setupLoadout(int player, int reset);
int useSelectedItem(int state, Loadout *bag);
int consumeItem(int code, Loadout *bag);
void discardItem(int code, Loadout *bag);
int addItem(int code, Loadout *bag, int count);
int playerHasItem(int player, int code);
int removePlayerItem(int player, int code);
void setExtraItem(int player, int item);
int takeItem(int code, Loadout *bag);
int carriedCount(int code, Loadout *bag);
int canCarryItem(int code, Loadout *bag);
void restoreItem(int code, Loadout *bag);
void storeLoadout(int player);
void storeEquipment(int player);
void addStock(int player, int code, int count);
void clearCarriedItems(int player);
void giveStartingItems(int player);
void saveInventory(int player);
