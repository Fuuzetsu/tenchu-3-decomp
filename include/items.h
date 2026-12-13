#pragma once

struct ItemLimit {
    short price;
    signed char carryLimit;
    signed char stockLimit;
};

struct Stock {
    unsigned short flags;
    unsigned short count;
};

struct Inventory {
    Stock stock[66];
    unsigned active;
};

struct Reward {
    short item;
    unsigned char count;
    unsigned char unknown03;
};

extern Inventory inventories[2];
extern ItemLimit itemLimits[60];

void addReward(int player, Reward *rewards, short item, signed char count);

struct ItemMenuEntry {
    int id;
    signed char up, down, left, right;
};

extern ItemMenuEntry itemMenu[3][32];

struct ItemIcon { signed char column, row; };
extern ItemIcon itemIcons[60];
