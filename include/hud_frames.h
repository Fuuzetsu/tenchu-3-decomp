#pragma once

#include "clear_event.h"
#include "enemy_playback.h"
#include "loadout.h"
#include "stage_hud.h"

struct ItemDisplay : Task {
    short state, phase;
    unsigned short x, y;
    int unknown28, texture, player;
    StageHud *owner;
    unsigned char unknown38[3], inputDelay;
    int unknown3c;
    Loadout *bag;
    SpritePacket sprite;
    unsigned short shrink;
    short shrinkingItem;
};

struct ItemCursor : Task {
    StageHud *owner;
    int unknown24;
    unsigned short origin, unknown2a;
    int x, y;
    float angle;
    TexturedPacket quad;
};

extern short versusItemTiles[20];
void updateItemDisplay(void *task);
void redrawItemDisplay(void *task);
void drawCarriedItems(ItemDisplay *display);
void drawExtraItems(ItemDisplay *display);
void updatePickupNotice(ItemDisplay *display);
void updateItemCursor(void *task);
void redrawItemCursor(void *task);
void advanceExtraItems(ItemDisplay *display);
void replayItemDisplay(void *task);
void replayItemCursor(void *task);
void drawRecordedItems(ItemDisplay *display);
void drawRecordedExtra(ItemDisplay *display);
void drawRecordedPickup(ItemDisplay *display);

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
