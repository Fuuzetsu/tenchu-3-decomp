#pragma once

#include "game_math.h"
#include "task.h"

struct Wind : Task {
    Vec4 velocity, change;
    float horizontal, vertical;
    short period, remaining, phase;
};

struct Gust {
    Vec4 center;
    float radius, radiusStep, strength;
    unsigned flags;
};

extern Wind *stageWind;

Wind *startWind(float horizontal, float vertical, int period);
void updateWind(void *data);
void createGust(const Vec4 *center, float strength, float radius, float radiusStep);
Gust *getGust(int index);
void sampleClothWind(const Vec4 *position, Vec4 *wind);
