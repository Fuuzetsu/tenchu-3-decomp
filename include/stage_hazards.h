#pragma once

#include "stage.h"

struct HotSpring : Task {
    float healRate, damageRate;
    short elapsed, cooldown, unknown2c, unknown2e;
};

struct HazardStrip {
    float minX, maxX, minY, maxY, minZ, maxZ;
    float start, end, top, bottom, fixedAxis, radius;
};

struct WallHazard : CollisionBody {
    HazardStrip *strips;
    short unknownA4, count;
    signed char alongZ, unknownA9;
};

struct FixedHazard : CollisionBody {
    short unknownA0, unknownA2;
    signed char unknownA4, unknownA5;
};

extern HazardStrip stage3WallsZ[2], stage3WallsX[3];
extern Vec4 stage3Posts[2];

HotSpring *startHotSpring();
void updateHotSpring(void *data);
void updateWallHazard(void *data);
void releaseHazard(void *data);
WallHazard *createWallHazard(HazardStrip *strips, short count, signed char alongZ);
void updateFixedHazard(void *data);
FixedHazard *createFixedHazard(Vec4 *position, float radius, float height);
void startStage3Hazards();
