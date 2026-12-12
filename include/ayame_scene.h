#pragma once

#include "water.h"
#include "lighting.h"

enum AyameSceneFlag { ReleaseFlowers = 1, SwitchToSurface = 2, RequestSplash = 0x10000 };

struct Flower;
struct AyameScene : Task {
    short step, unknown22;
    int *result, choice;
    unsigned char unknown2c[15], finished;
    unsigned flags;
    int unknown40, unknown44;
    Flower *flowers[6];
    unsigned char unknown60[12];
    Water *water;
    RippleParameters splash;
    unsigned char unknown8c[0x44];
};

struct FlowerCamera : Task {
    int step;
    AyameScene *scene;
    float angle;
    int unknown2c, delay;
    Vec4 start, target, eye;
};

FlowerCamera *startFlowerCamera(AyameScene *scene);
void moveFlowerCamera(void *task);
Flower *createFlower(AyameScene *scene, int index, int path);
void loadAyameScene(void *task);
void updateAyameScene(void *task);

struct FlowerKey {
    float radius, angle, y;
    int frames;
};

extern FlowerKey *flowerPaths[10];
extern int flowerPathLengths[10];

struct Flower : Task {
    int step;
    AyameScene *scene;
    int unknown28;
    short pathId, index;
    int unknown30, unknown34;
    float orbitSpeed;
    int unknown3c, unknown40;
    float angle, radius, span, oldRadius, phase, unknown58, speed;
    int unknown60, unknown64;
    FlowerKey *path;
    int key, duration, timer;
    short contact, unknown7a;
    float offset, unknown80, turn, pathAngle;
    int unknown8c, unknown90;
    float spin;
    unsigned char unknown98[12];
    union { Vec4 start; float startAxis[4]; };
    Vec4 end;
    union { Vec4 delta; float change[4]; };
    float landingAngles[4], targetAngles[4], tilt[4];
    float tumble[4];
    union { Vec4 drift; float driftAxis[4]; };
    int tumbleTime[4];
    union { Vec4 position; float coord[4]; };
    union { Vec4 rotation; float angles[4]; };
    unsigned char unknown154[48];
    ModelLighting model;
};

void spreadFlowers(void *task);
void removeFlower(void *task);
void spiralFlower(void *task);
void descendFlower(void *task);
void floatFlower(void *task);
void followFlowerPath(void *task);
void tumbleFlower(Flower *flower);
void drawFlower(Flower *flower);

struct FlowerWave : Task {
    int step, preset, follow, delay;
    AyameScene *scene;
    Flower *flower;
    float x, z;
};

FlowerWave *queueFlowerWave(Flower *flower, AyameScene *scene, int preset, int delay, int follow);
void updateFlowerWave(void *task);

// Keep the vector component copy in the floating-point expression.
// A plain field-to-field assignment uses an integer register in VC7.1.
#define FLOWER_COMPONENT(value) ((void)0, (value))
