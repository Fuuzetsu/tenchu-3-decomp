#pragma once

#include "stage.h"

struct EctoplasmGlow {
    short variant;
    float radius;
    unsigned char alpha;
    short phase;
};

struct EctoplasmOrbit {
    Vec4 position[24];
    float radius[24], spread[24], angle[24], spin[24], height[24], rise[24];
    short tile[24];
    float size[24];
    unsigned char alpha[24];
    short timer[24], phase[24];
};

struct EctoplasmMist {
    Vec4 position[24], velocity[24];
    float angle[24], spin[24];
    short tile[24];
    float size[24];
    unsigned char alpha[24];
    short timer[24], phase[24];
};

struct Ectoplasm : Task {
    Vec4 *source;
    short *fade;
    Vec4 center;
    float size;
    short life, intensity;
    EctoplasmGlow glow;
    EctoplasmOrbit orbit;
    EctoplasmMist mist;
};

Task *createEctoplasm(Vec4 *source, short *fade, short life);
void updateEctoplasm(void *data);
void drawEctoplasm(void *data);
void updateEctoplasmGlow(Ectoplasm *effect, EctoplasmGlow *glow);
void drawEctoplasmGlow(Ectoplasm *effect, EctoplasmGlow *glow);
void renderEctoplasmGlow(Ectoplasm *effect, EctoplasmGlow *glow, int screen);
void updateEctoplasmOrbit(Ectoplasm *effect, EctoplasmOrbit *layer);
void drawEctoplasmOrbit(Ectoplasm *effect, EctoplasmOrbit *layer);
void renderEctoplasmOrbit(Ectoplasm *effect, EctoplasmOrbit *layer, int screen);
void updateEctoplasmMist(Ectoplasm *effect, EctoplasmMist *layer);
void drawEctoplasmMist(Ectoplasm *effect, EctoplasmMist *layer);
void renderEctoplasmMist(Ectoplasm *effect, EctoplasmMist *layer, int screen);
