#pragma once

#include "game_math.h"
#include "game_state.h"
#include "lighting.h"
#include "collision.h"

struct ActorType {
    unsigned char character;
};

struct Actor : CollisionBody {
    ModelLighting lighting;
    unsigned char unknown220[0x38];
    Vec4 stagePosition;
    Vec4 previousPosition;
    unsigned char unknown278[0x31c - 0x278];
    unsigned flags, stateFlags;
    int unknown324, action, unknown32c;
    ActorType *type;
    unsigned char unknown334[0x392 - 0x334];
    unsigned char flags392;
    unsigned char playerIndex;
    unsigned char unknown394[0x544 - 0x394];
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

extern Mission *mission;
extern Actor *playerActors[2];
extern float healthBeforeChange[2], healthAfterChange[2];
void restoreHealth(unsigned short player);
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

enum { EndStage = 1 };
extern unsigned stageSignals;
int isPlayerActor(Actor *actor);
int deathSlotActive(Actor *actor);
void trackDeath(Actor *actor);
Task *createDeathManager();
void startNegative(Actor *actor, unsigned short pause, int frames);
void stopNegative(int player);
Task *createNegative(int player);
