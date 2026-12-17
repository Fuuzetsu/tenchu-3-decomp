#pragma once

#include "clear_event.h"
#include "enemy_playback.h"
#include "loadout.h"

struct ItemDisplay : Task {
    unsigned char unknown20[16];
    int player;
    unsigned char unknown34[12];
    Loadout *bag;
};

struct LoadoutFrame {
    signed char cursor, selected, previous;
    unsigned char size;
    signed char items[MaxCarriedTypes], extra;
    unsigned char counts[MaxCarriedTypes];
};

#pragma pack(push, 1)
struct ObjectiveFrame {
    signed char total;
    int value;
};
#pragma pack(pop)

extern LoadoutFrame loadoutFrames[PlaybackFrames];
extern ObjectiveFrame objectiveFrames[PlaybackFrames];

void recordLoadout(void *task);
void playLoadout(void *task, int *pickup);
void recordObjective(void *task);
void playObjective(void *task);
void sendObjectiveSignal(unsigned char result);
unsigned char readObjectiveSignal();
