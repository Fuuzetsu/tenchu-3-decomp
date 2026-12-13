#pragma once

#include "replay_effects.h"

struct PoisonCloud : Task {
    ModelLighting *model;
    Vec4 origin, position[60], velocity[60];
    float angle[60], spin[60], size[60];
    short tile[60];
    unsigned char alpha[60];
    short timer[60], phase[60], life;
};

void stopPoison(PoisonCloud *cloud);
void updatePoison(void *data);
void drawPoison(void *data);
void renderPoison(PoisonCloud *cloud, int screen);
