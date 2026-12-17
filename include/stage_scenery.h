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
