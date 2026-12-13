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
