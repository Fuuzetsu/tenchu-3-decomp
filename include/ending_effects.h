#pragma once

#include "cut_actions.h"
#include "enchantment.h"
#include "spotlight.h"

struct CutWind : Task {
    Vec4 direction, center;
    Vec4 position[16], velocity[16];
    float radius[16];
    short phase[16], cut;
};

struct CutEnergy : Task {
    Spotlight *light;
    short cut;
};

struct CutShot : Task {
    Vec4 position, velocity;
    Enchantment *glow;
    short delay, phase, time;
};

void updateCutWind(void *data);
void drawCutWind(void *data);
void renderCutWind(CutWind *wind);
void updateCutEnergy(void *data);
void updateCutShot(void *data);
