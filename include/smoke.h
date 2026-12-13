#pragma once

#include "light_patch.h"

struct SmokeWind : Task {
    Vec4 target, velocity;
    struct { float x, y, z; } step;
    short unknown4c, unknown4e, frames;
    RaisedArea *region;
    float top, bottom;
    void (*selectRegion)(SmokeWind *);
};

struct SmokeEmitter;
struct SmokeParticle {
    Vec4 position;
    int life, delay;
    float size;
    SmokeEmitter *owner;
};

struct SmokeBounds {
    float minX, maxX, minZ, maxZ, top, bottom;
};

struct SmokeEmitter : Task {
    Vec4 center;
    const Vec4 *anchor, *offset;
    SmokeWind *wind;
    int (*hidden)(SmokeParticle *);
    SmokeBounds bounds;
    unsigned unknown58[2];
    SmokeParticle particles[32];
};

struct SceneSmoke {
    SmokeWind *wind;
    SmokeEmitter *emitter;
};

void startPlayerStorm(Actor *actor);
void selectWindRegion(SmokeWind *wind);
void ignoreWindRegion(SmokeWind *wind);
void chooseWindTarget(SmokeWind *wind);
void advanceSmokeWind(void *data);
void updateSmokeWind(void *data);
SmokeWind *createSmokeWind(unsigned flags);

int startSceneSmoke(const Vec4 *anchor, const Vec4 *offset, SceneSmoke *out, int unused);
int smokeInsideRegion(SmokeParticle *particle);
void resetSmoke(SmokeParticle *particle);
void moveSmoke(SmokeParticle *particle);
void drawSmoke(SmokeParticle *particle);
void updateSmoke(void *data);
void redrawSmoke(void *data);
SmokeEmitter *createSmoke(const Vec4 *anchor, const Vec4 *offset, SmokeWind *wind, int unused);
