#pragma once

#include "surface_effects.h"

struct RippleSource : Task {
    ModelLighting *model;
    unsigned unknown24;
    short timer;
};

struct StageRipple : Task {
    short region;
    Vec4 center, edge[4];
    unsigned char alpha, crossfade;
    short life, phase;
};

RippleSource *createRippleSource(ModelLighting *model);
void updateRippleSource(void *task);

StageRipple *createStageRipple(const Vec4 *position);
StageRipple *createWideRipple(const Vec4 *position);
void updateStageRipple(void *task);
void updateWideRipple(void *task);
void drawStageRipple(void *task);
void drawWideRipple(void *task);
void renderStageRipple(StageRipple *ring, int tile, unsigned char alpha, int layer);
void renderWideRipple(StageRipple *ring, int layer);

struct WaterSpray : Task {
    short region;
    Vec4 center;
    short spread;
    Vec4 position[4], velocity[4];
    short tile[4];
    float size[4];
    unsigned char alpha[4];
    short life[4], phase;
};

void createStandingSpray(const Vec4 *position);
void createWaterSpray(Vec4 *position, short spread);
void createFineSpray(const Vec4 *position);
void updateStandingSpray(void *task);
void updateWaterSpray(void *task);
void updateFineSpray(void *task);
void drawStandingSpray(void *task);
void drawWaterSpray(void *task);
void renderStandingSpray(WaterSpray *spray, int i, int axis);
void renderWaterSpray(WaterSpray *spray, int i);
