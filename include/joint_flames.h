#pragma once

#include "replay_effects.h"

struct JointFlames : Task {
    ModelLighting *model;
    short jointCount;
    Vec4 center[11], previous[11];
    Vec4 position[11][6], velocity[11][6];
    float size[11][6];
    unsigned char alpha[11][6];
    short life, phase;
};

struct BurningManager : Task {
    JointFlames *fires[10];
    short active[10];
};

extern BurningManager *burningManager;
BurningManager *createBurningManager();
void updateBurningManager(void *task);
JointFlames *createBurning(ModelLighting *model);
void updateBurning(void *task);
void updateKWarp(void *task);
void drawBurning(void *task);
void drawKWarp(void *task);
void renderBurning(JointFlames *fire, int screen);
void renderKWarp(JointFlames *fire, int screen);
Task *createOfudaEnd(Vec4 *position, short mode);
