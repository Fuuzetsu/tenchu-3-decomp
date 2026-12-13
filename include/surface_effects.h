#pragma once

#include "lighting.h"
#include "task.h"

int waterRegion(const Vec4 *position, float *height);
void createFootWaterSplash(const Vec4 *position, float height, ModelLighting *model, unsigned char direction, unsigned char mode);

struct FootWaterSplash : Task {
    Vec4 position[2];
    float radius, growth;
    Vec4 drift;
    unsigned char count, direction, life, mode;
    unsigned char tile[2];
};

void updateFootWaterSplash(void *task);
void drawFootWaterSplash(void *task);
void renderFootWaterSplash(FootWaterSplash *ripples);
