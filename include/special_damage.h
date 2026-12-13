#pragma once

#include "replay_effects.h"

struct SpecialDamage : Task {
    ModelLighting *model;
    short scale;
    unsigned color;
    unsigned char alpha;
    short joint[3];
    Vec4 center[3], previous[3], point[3][10];
    float width[3][10];
    short life[3], phase[3], delay[3], time;
};

void updateSpecialDamage(void *data);
void drawSpecialDamage(void *data);
void drawDamageArcs(SpecialDamage *effect, int screen);
void drawDamageLights(SpecialDamage *effect, int screen);
Task *startCutLightning(ModelLighting *model);
Task *startCutSparks(ModelLighting *model);
