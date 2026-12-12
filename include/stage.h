#pragma once

#include "game_math.h"

struct Actor {
    unsigned char unknown00[0x20];
    Vec4 position;
};

struct Mission {
    unsigned char unknown00[0x3c];
    Actor *player;
};

struct StageBox {
    float minX, maxX;
    float maxY, minY;
    float maxZ, minZ;
};

struct AreaMap {
    float width, layerHeight, minZ;
    float cellSize, layers;
    float originX, zOffset;
    int unknown1c;
    int layerOffsets[1];  // Variable number, relative to start of map.
};

extern Mission *mission;
extern short currentStage;
extern signed char currentArea;
extern AreaMap *areaMaps[16];

signed char lookupArea(const Vec4 *position, signed char map);
signed char stageArea(const Vec4 *position, signed char map);
int testPlayerBox(const StageBox *box, int inside);
void centerOnBox(const StageBox *box, Vec4 *position, int axis);
int consumeAreaTrigger();
void resetAreaTriggers();
int stage2ItemAction(int item);
int stage3ItemAction(int item);
int stage4ItemAction(int item);
int defaultItemAction(int item);
