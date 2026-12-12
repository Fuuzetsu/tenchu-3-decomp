#pragma once

#include "stage_props.h"

struct DoorZone {
    int axis;
    float maxX, minZ, minX, maxZ, margin;
};

struct DoorDefinition {
    unsigned offset, secondOffset;
    float x, y, z, secondX, secondZ;
    float travel, yaw;
    unsigned char area, otherArea;
    unsigned short sound;
    unsigned char flags, unknown29;
    unsigned short layouts, requiredFlags;
    unsigned char unknown2e, locked;
    unsigned unknown30;
    DoorZone *zone;
};

struct Door {
    unsigned char unknown00, definition, open, previousOpen;
    unsigned char type, unknown05, locked, resettable;
    float slideX, slideZ;
    int blockDelay, closeDelay;
    CollisionGroup *geometry;
    ModelLighting first, second;
};

struct DoorManager : Task {
    unsigned short phase;
    unsigned char count, index;
    float blockDelay, closeDelay;
    DoorDefinition *definitions;
    Door doors[48];
    unsigned unknown9e70;
};

struct DoorLock : Task {
    unsigned short phase, delay;
    float played;
    unsigned unknown28[2];
    Door *door;
    ModelLighting model;
};

struct LockPlacement {
    unsigned offset;
    Vec4 position;
};

extern DoorManager *doorManager, *keyDoors;
extern DoorDefinition doors0[5], doors16[5], doors2[13], doors3[34], doors17[1], doors29[3], doors30[1];
extern int doorFiles0[5], doorFiles16[5], doorFiles2[13], doorFiles3[34], secondFiles3[34];
extern int doorFiles17[1], secondFiles17[1], doorFiles29[3], secondFiles29[3], doorFiles30[1], secondFiles30[1];
extern int (*drawStageModel)(ModelLighting *model, int mode);
signed char areaIsActive(const Vec4 *position, const int *context);
int animateStageModel(ModelLighting *model, int mode);
int initStage2Lock(DoorLock *task);
int initStage3Lock(DoorLock *task);
void updateDoorLock(void *task);
void releaseDoorLock(void *task);

struct Actor;
int doorFacing(const Actor *actor);
int approachDoor(const Vec4 *position, const DoorZone *zone);
int insideDoorZone(const Vec4 *position, const DoorZone *zone);
void setDoorSurface(CollisionGroup *geometry, unsigned mask, int clear);
void slideStackedDoor(DoorManager *manager);
void slideDoor(DoorManager *manager);
void resetDoors(DoorManager *manager);
void animateDoor(Door *door);
void processDoors(DoorManager *manager);
void drawDoors(void *task);
void releaseDoors(void *task);
void updateDoors(void *task);
void createDoors();
