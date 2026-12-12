#pragma once

#include "game_math.h"
#include "lighting.h"

struct Actor {
    unsigned char unknown00[0x20];
    Vec4 position;
    unsigned char unknown30[0x70];
    ModelLighting lighting;
    unsigned char unknown220[0x38];
    Vec4 stagePosition;
    unsigned char unknown268[0x544 - 0x268];
    int areaLayer;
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

extern unsigned missionFlags;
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

extern int stageActive;
extern int (*alternateLighting)(Actor *actor);

void setStageActive(int active);
int stageIsActive();
int useAlternateLighting(Actor *actor);
void updateActorLights(Actor *actor);
