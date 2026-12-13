#pragma once

#include "stage.h"

struct WorldItem : CollisionBody {
    unsigned flags;
    short phase, unknownA6;
    int timer;
    unsigned char unknownAC[0x104 - 0xac];
    void *attachment;
    unsigned char unknown108[0x2cc - 0x108];
    struct CompoundBody *compound;
    unsigned char unknown2D0[0x18];
};

struct ItemManager : Task {
    Task *first, *last, *available;
    short count, ringIndex;
    unsigned short phase, unknown32;
    unsigned char unknown34, frame, contactIndex, unknown37;
    void *timedSource;
    short time;
    unsigned short flags;
    WorldItem slots[64];
    unsigned char unknownBA40[0x1500];
    WorldItem *ring[16];
    short soundDelay[8];
};

extern ItemManager *itemManager;
int staggerItemContact(CollisionBody *body, signed char type, signed char shape);
