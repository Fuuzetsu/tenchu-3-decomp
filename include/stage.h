#pragma once

#include "game_math.h"
#include "game_state.h"
#include "lighting.h"
#include "collision.h"
#include "loadout.h"

struct ActorType {
    unsigned char character, appearance;
};

struct Actor : CollisionBody {
    ModelLighting lighting;
    unsigned char unknown220[0x38];
    Vec4 stagePosition;
    Vec4 previousPosition;
    unsigned char unknown278[0x10];
    Vec4 anchorA, anchorB;
    unsigned char unknown2a8[0x50];
    unsigned short requests;
    unsigned char unknown2fa[6];
    int cameraMode, shotId;
    unsigned char unknown308[0x14];
    unsigned flags, stateFlags;
    int unknown324, action, unknown32c;
    ActorType *type;
    int unknown334;
    unsigned buttons, recentButtons, pressedButtons, unknown344;
    unsigned stickAxes;
    short stickSpeed;
    unsigned char unknown34e[0x36];
    short effectTimer, effectDelay, timer388, appearanceTimer, fadeTimer, surfaceTimer;
    unsigned char surface, unknown391;
    unsigned char statusFlags;
    unsigned char playerIndex;
    int unknown394, effectState;
    unsigned char unknown39c[0x488 - 0x39c];
    Actor *shotSubject, *shotTarget, *lastAttacker;
    unsigned char unknown494[8];
    int unknown49c;
    unsigned char unknown4a0[0x2c];
    unsigned combatFlags;
    int unknown4d0;
    Actor *sourceActor;
    short unknown4d8, timer4da;
    unsigned short unknown4dc;
    unsigned char unknown4de[0xe];
    short timer4ec;
    unsigned char unknown4ee[0x544 - 0x4ee];
    int areaLayer;
    unsigned char unknown548[0xe];
    unsigned char effectFlags, unknown557;
    short unknown558, timer55a;
    unsigned char unknown55c[0x26];
    short timer582, timer584;
    unsigned char unknown586[0x730 - 0x586];
    Loadout bag;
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

int playerSurfaceFlags(Actor *actor);
void positionPlayerPair(int index);
extern unsigned short actorSerial, playerStatus[2];
extern unsigned controlLocks;
extern short eventBlockers;
extern signed char jointSceneActive;
extern Actor *defeatSource;
extern signed char rikimaruStage9Phase;

int eventEligibility(Actor *actor);
int beginActorEvent(Actor *actor);
void blockActorEvents();
void allowActorEvents();
int actorFacing(Actor *actor);
int stage9Phase();
int defeatState(Actor *actor);
void requestActorAction(Actor *actor, short flags);
int startDefeatShot(Actor *actor, Actor *target, int mode, int shot);
void moveActor(Actor *actor, const Vec4 *position);
void rotateActorAround(Actor *actor, const Vec4 *pivot, float angle);
unsigned char stageMaterial(unsigned char surface);
unsigned char actorMaterial(Actor *actor);
void resetSurfaceTimer(Actor *actor);
unsigned actorState(Actor *actor);
unsigned char actorEffect(Actor *actor);
void clearActorEffect(Actor *actor);
int updateActorTimers(Actor *actor);
