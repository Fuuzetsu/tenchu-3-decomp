#pragma once

#include "cut_actions.h"
#include "replay_effects.h"

struct SparkSphere {
    Vec4 center[3];
    float radius[3];
    unsigned char alpha;
};

struct SparkRays {
    Vec4 point[10][10], step[10];
    float width[10][10];
    short life[10], delay[10], phase[10];
};

struct SparkBolts {
    Vec4 point[4][12];
    float width[4][12];
    short life[4], phase[4];
};

struct SparkEmbers {
    Vec4 position[6], velocity[6];
    float size[6];
    unsigned char alpha[6];
    short timer[6], phase;
};

struct MagicSpark : Task {
    Vec4 center;
    float radius;
    short flashTime, life, visible;
    SparkSphere sphere;
    SparkRays rays;
    SparkBolts bolts;
    SparkEmbers embers;
};

struct MagicCircle : Task {
    Vec4 center, corners[2][4];
    float angle[2][4];
    unsigned char alpha;
    short life, visible;
};

struct SparkSmoke : Task {
    Vec4 center, position[30], velocity[30];
    float size[30];
    short tile[30];
    unsigned char alpha[30];
    short timer[30], spreadTime, life, phase[30];
};

void startMagicWarp(ModelLighting *model);
Task *createMagicSpark(ModelLighting *model);
void updateMagicSpark(void *data);
void drawMagicSpark(void *data);
void updateSparkSphere(MagicSpark *effect, SparkSphere *sphere);
void drawSparkSphere(MagicSpark *effect, SparkSphere *sphere);
void renderSparkSphere(MagicSpark *effect, SparkSphere *sphere, int screen);
void renderSparkCore(MagicSpark *effect, SparkSphere *sphere);
void updateSparkRays(MagicSpark *effect, SparkRays *rays);
void drawSparkRays(MagicSpark *effect, SparkRays *rays);
void renderSparkRays(MagicSpark *effect, SparkRays *rays, int screen);
void renderRayPoints(MagicSpark *effect, SparkRays *rays, int screen);
void updateSparkBolts(MagicSpark *effect, SparkBolts *bolts);
void drawSparkBolts(MagicSpark *effect, SparkBolts *bolts);
void renderSparkBolts(MagicSpark *effect, SparkBolts *bolts, int screen);
void renderBoltPoints(MagicSpark *effect, SparkBolts *bolts, int screen);
void updateSparkEmbers(MagicSpark *effect, SparkEmbers *embers);
void drawSparkEmbers(MagicSpark *effect, SparkEmbers *embers);
void renderSparkEmbers(MagicSpark *effect, SparkEmbers *embers, int screen);
MagicCircle *createMagicCircle(const Vec4 *center);
void updateMagicCircle(void *data);
void drawMagicCircle(void *data);
void renderMagicCircle(MagicCircle *effect);
SparkSmoke *createSparkSmoke(const Vec4 *center);
void updateSparkSmoke(void *data);
void drawSparkSmoke(void *data);
void renderSparkSmoke(SparkSmoke *effect, int screen);
