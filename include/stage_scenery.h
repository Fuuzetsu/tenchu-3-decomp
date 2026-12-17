#pragma once

#include "stage_props.h"

struct SceneryTask : Task {
    unsigned short phase;
    unsigned char unknown22[6];
    ModelLighting model;
    unsigned char unknown1c0[12];
};

struct LargeSceneryTask : SceneryTask {
    unsigned char unknown1cc[20];
};

void releaseScenery(void *task);
void updateStage4Tree(void *task);
void updateStage5Tree(void *task);
void drawScenery(void *task);
int sceneryEventIndex();
void updateStage16Girl(void *task);
void updateStage16BellTower(void *task);
void drawStage16BellTower(void *task);
void updateStage5Bird(void *task);
void updateSceneryProp(void *task);
void drawSceneryProp(void *task);

struct BackgroundBlock {
    int offset, bytes, workSize;
    unsigned mask;
};

extern BackgroundBlock stage0Background[], stage1Background[], stage3Background[];
extern BackgroundBlock stage6Background[], stage7Background[];
void createBackgroundTask(const BackgroundBlock *blocks);

struct SceneryPlacement {
    int offset;
    Vec4 position;
    int option;
};

void createSceneryProp(const SceneryPlacement *placement, const char *path);

struct EventDoor : Task {
    unsigned short phase;
    ModelLighting front, back;
};

void updateEventDoor(void *task);
extern int stage7ZoneState[16];

struct FallingPanel : Task {
    ModelLighting model;
    float floorY;
    Vec4 velocity, spin;
    float startYaw;
    short timer, phase;
};

FallingPanel *createSlidingScreen(const Vec4 *position, int offset);
FallingPanel *createTransom(const Vec4 *position);
void updateSlidingScreen(void *data);
void updateTransom(void *data);
void drawFallingPanel(void *data);

struct PropPlacement {
    int offset;
    Vec4 position;
};

void updateSceneryFile(void *task);
void updateStage3Lamp(void *task);
void updateStage6Lamp(void *task);
void updateStage29Lamp(void *task);
void createStage3Lamps();
void createStage6Lamps();
void createStage29Lamps();

struct StagePropGroup : Task {
    unsigned short phase, index, set, count;
    ModelLighting models[3];
};

struct GatePosition {
    float x, y, z;
};

struct DoorTravel {
    Vec4 start, end;
    float unknown20, unknown24;
    int offset;
    unsigned char area, padding[3];
};

struct StageMechanism : CollisionBody {
    unsigned short phase, index, timer, slot;
    union { unsigned char direction, latched, cameraFinished; };
    unsigned char unknownA9, area;
    union { unsigned char facing, reverseArea; };
    union { float speed, brightness; };
    DoorTravel *travel;
    ModelLighting model;
    int event;
    CollisionGroup *geometry, *other;
};

void releaseStageMechanism(void *task);
void releasePropGroup(void *task);
void releaseSceneryActor(void *task);
void createStage1Door();
void createStage2Doors();
void createStage2Props();
void createStage4Locks();
void createStage8Fence();
void createStage26Grass();
int handleProp9(CollisionGroup *geometry);

struct GearPlacement {
    int offset;
    Vec4 position;
    unsigned char axis, reverse;
    unsigned short unused;
    unsigned areas;
};

struct LargeGear : Task {
    unsigned short phase;
    unsigned char axis, reverse;
    unsigned areas;
    ModelLighting model;
};

void createStage7Gears();
void createStage7LargeGear();
void updateGearPair(void *task);
void drawGearPair(void *task);
void updateLargeGear(void *task);
void drawLargeGear(void *task);
void releaseLargeGear(void *task);

void createStage3Npc();
void createStage4Bodies();
void createStage5Npc();
void createStage7Actors();

void createStage0Boss();
void createStage2Boss();


void createStage29Prop(CollisionGroup *geometry);
int handleProp2(CollisionGroup *geometry, unsigned char variant);
int handleProp4(CollisionGroup *geometry, unsigned char variant);
int handleProp5(CollisionGroup *geometry, unsigned char variant);
int handleProp7(CollisionGroup *geometry);

void createStage7Traps();
void createStage7Gate(CollisionGroup *geometry);
extern Vec4 stage7CameraEye;
void createRevolvingWall(CollisionGroup *geometry);
int inCeilingTrapArea();
void createCeilingTrap();
void createTrapdoor(CollisionGroup *geometry);
