#pragma once

#include "cut_actions.h"

struct HyaBlood : Task {
    Vec4 position[30], velocity[30];
    short tile[30];
    float size[30];
    short phase[30];
    short life;
};

struct HyaDrops : Task {
    Vec4 position[10];
    short tile[10];
    float size[10];
    short phase, cut;
};

void updateHyaBlood(void *task);
void drawHyaBlood(void *task);
void renderHyaBlood(HyaBlood *effect);
void updateHyaDrops(void *task);
void drawHyaDrops(void *task);
void renderHyaDrops(HyaDrops *effect);
