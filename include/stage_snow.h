#pragma once

#include "ground_effects.h"
#include "stage_ripple.h"

struct SnowDust : Task {
    Vec4 center, position[6], velocity[6];
    float size[6];
    unsigned char alpha[6];
    short life, phase;
};

SnowDust *createSnowDust(Vec4 *position);
void updateSnowSpray(void *task);
void updateFineSnow(void *task);
void updateSnowDust(void *task);
void drawSnowSpray(void *task);
void drawSnowDust(void *task);
void renderSnowSpray(WaterSpray *spray);
void renderSnowDust(SnowDust *spray);

struct SnowTracks : Task {
    Actor *actor;
    float scale;
    Vec4 foot[128], corners[128][4], normal[128];
    int age[128];
    unsigned char alpha[128];
    int grounded[128];
};

extern Vec4 trackCorners[4], lastTrackPosition, lastTrackRotation;
SnowTracks *startSnowTracks(Actor *actor, float scale);
void updateSnowTracks(void *data);
void drawSnowTracks(void *data);
void renderSnowTracks(SnowTracks *steps, int shadow);

struct PoolSteam : Task {
    Vec4 position[200], velocity[200];
    float size[200];
    short tile[200];
    unsigned char alpha[200];
    short life[200], phase[200];
};

PoolSteam *startPoolSteam();
void updatePoolSteam(void *data);
int nearSteamPool(const Vec4 *position);
void drawPoolSteam(void *data);
void renderPoolSteam(PoolSteam *steam);
void startPlayerSnow(Actor *actor);
