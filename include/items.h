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
    unsigned unknown108;
};

struct Reward {
    short item;
    unsigned char count;
    unsigned char unknown03;
};

extern Inventory inventories[2];
extern ItemLimit itemLimits[60];

void addReward(int player, Reward *rewards, short item, signed char count);
