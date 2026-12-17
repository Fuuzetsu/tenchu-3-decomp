#pragma once

#include "stage.h"

struct LostItems : Task {
    Actor *actor;
    short phase, count, nextItem, delay;
    unsigned short codes[4], scores[4];
};

int tryLoseItems(Actor *actor);
void dropLostItems(void *data);
int dropDefeatedInventory(Actor *actor);
int skipEquipmentDrop(Actor *actor, int code);
