#pragma once

#include "replay_effects.h"

struct PuppetEffect : Task {
    ModelLighting *model;
    float *health;
    Vec4 center, position[8];
    float size[8];
    unsigned char alpha[8];
    short timer[8], phase[8], life, unknown102;
    short *duration;
    short green, defeated;
};

struct PuppetManager : Task {
    PuppetEffect *effects[10];
    short occupied[10];
};

extern PuppetManager *puppetManager;
PuppetManager *initPuppets();
void updatePuppets(void *data);
PuppetEffect *attachPuppet(ModelLighting *model, float *health, short *duration);
void updatePuppet(void *data);
void drawPuppet(void *data);
void drawPuppetView(PuppetEffect *effect, int screen);

struct PuppetHandle : Task {
    Vec4 position;
    float size;
    unsigned char alpha;
    short phase, life;
};

void updateHandle(void *data);
void drawHandle(void *data);
void drawHandleView(PuppetHandle *effect, int screen);
