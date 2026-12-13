#pragma once

#include "stage.h"

struct MayuSpark : Task {
    Vec4 center, point[4][12], velocity[4];
    float width[4][12];
    unsigned char life[4], phase[4];
};

void createMayuSpark(const Vec4 *center);
void updateMayuSpark(void *data);
void drawMayuSpark(void *data);
void drawMayuLines(MayuSpark *bolt);
void drawMayuPoints(MayuSpark *bolt);

struct ModelLighting;
struct Stage9Foot : Task {
    Vec4 position[2];
    float radius, growth;
    Vec4 velocity;
    unsigned char count, life, mode, tile[2];
};

void createStage9Foot(const Vec4 *position, float height, ModelLighting *model,
                      const Vec4 *center, unsigned char mode);
void updateStage9Foot(void *data);
void drawStage9Foot(void *data);
void renderStage9Foot(Stage9Foot *foot);

struct Stage9BossEffect : Task {
    Vec4 center;
    float innerAngle, outerAngle;
    unsigned char ringAge[3], footTimer;
    Vec4 position[20];
    unsigned char active[20], tile[20];
    unsigned char spawnTimer, fading;
    union {
        unsigned color;
        struct {
            unsigned char red : 8;
            unsigned char green : 8;
            unsigned char blue : 8;
            unsigned char alpha : 8;
        };
    };
};

extern Vec4 stage9Flare, stage9SparkOrigin;
void createStage9BossEffect();
void updateStage9BossEffect(void *data);
void drawStage9BossEffect(void *data);
void drawStage9Rings(Stage9BossEffect *effect);
void drawStage9Mist(Stage9BossEffect *effect);
