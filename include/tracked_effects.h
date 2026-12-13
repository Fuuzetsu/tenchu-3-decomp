#pragma once

#include "replay_effects.h"

// The source point may be a live model position or a replay slot.
struct SmokeBall : Task {
    ModelLighting *owner;
    Vec4 *source;
    Vec4 center, position[40], velocity[40];
    short tile[40];
    float size[40];
    unsigned char alpha[40];
    short remaining[40], phase[40], life;
    unsigned char id;
    unsigned char unknown6F3[5];
};

struct SmokeShadow : Task {
    ModelLighting *owner;
    Vec4 *source;
    Vec4 position;
    float size;
    unsigned char alpha;
    short phase, life;
};

struct Fuse : Task {
    ModelLighting *owner;
    Vec4 *source;
    Vec4 trail[20][4], velocity[20];
    unsigned char alpha[20];
    short delay[20], phase[20], stopped, life;
    unsigned char id;
};

extern int effectViewIndex;
void updateSmokeBall(void *task);
void drawSmokeBall(void *task);
void renderSmokeBall(SmokeBall *smoke, int screen);
void createSmokeShadow(ModelLighting *owner, Vec4 *position, short life);
void updateSmokeShadow(void *task);
void drawSmokeShadow(void *task);
void renderSmokeShadow(SmokeShadow *shadow);
void updateFuse(void *task);
void drawFuse(void *task);
void renderFuse(Fuse *fuse);
