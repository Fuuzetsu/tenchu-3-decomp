#pragma once

#include "sphere_glow.h"

struct SealSmoke {
    Vec4 position[6], velocity[6];
    short tile[6];
    float radius[6];
    unsigned char alpha[6];
    short life[6], phase[6];
};

struct SealLights {
    Vec4 position[6];
    float distance[6], angle[6], speed[6], height[6], rise[6], radius[6];
    short frame[6], phase;
};

struct Seals : Task {
    SealSmoke smoke[5];
    SealLights lights[5];
    FixedSphere *glow[5];
};

extern Vec4 sealSites[5];
Seals *startSeals();
void updateSeals(void *data);
void drawSeals(void *data);
void updateSealSmoke(Seals *seals, SealSmoke *smoke, int site);
void updateSealLights(Seals *seals, SealLights *lights, int site);
void drawSealSmoke(Seals *seals, SealSmoke *smoke, int site);
void drawSealLights(Seals *seals, SealLights *lights, int site);
void renderSealSmoke(Seals *seals, SealSmoke *smoke);
void renderSealLights(Seals *seals, SealLights *lights);
