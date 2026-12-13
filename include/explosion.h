#pragma once

#include "replay_effects.h"

struct ExplosionSequence : Task {
    Vec4 *position;
    short phase;
};

// A layer allocates an array of complete records as a single task.
// Only the first header participates in scheduling.
struct ExplosionParticle : Task {
    Vec4 origin;
    int unknown30;
    Vec4 position, velocity, unknown54;
    float size;
    short tile;
    unsigned char red, green, blue, alpha;
    short life, phase;
};

struct ExplosionLine : Task {
    Vec4 origin;
    Vec4 corners[4], velocity[4], rotation;
    unsigned char alpha;
    short life, phase;
};

void startExplosion(Vec4 *position);
void updateExplosion(void *task);
#define EXPLOSION_LAYER(layer) \
    void updateExplosion##layer(void *task); \
    void drawExplosion##layer(void *task)
EXPLOSION_LAYER(Wave);
EXPLOSION_LAYER(Flare);
EXPLOSION_LAYER(Reflection);
EXPLOSION_LAYER(Sparks);
EXPLOSION_LAYER(Embers);
EXPLOSION_LAYER(Lines);
EXPLOSION_LAYER(LateLines);
EXPLOSION_LAYER(Smoke);
EXPLOSION_LAYER(GroundSmoke);
#undef EXPLOSION_LAYER

extern Vec4 explosionCorners[4], explosionVelocity[4];
extern int effectViewIndex;
void renderExplosionLine(ExplosionLine *line, int index, int late);
void renderExplosionSmoke(ExplosionParticle *particle, int index, int screen);
void renderExplosionGroundSmoke(ExplosionParticle *particle);
void renderExplosionSpark(ExplosionParticle *particle, int index, int screen);
void renderExplosionEmber(ExplosionParticle *particle, int index);
void renderExplosionFlare(ExplosionParticle *particle, int screen);
void renderExplosionReflection(ExplosionParticle *particle);
void offsetExplosionSpark(ExplosionParticle *spark, ExplosionParticle *source, int count, int copy);
