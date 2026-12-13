#pragma once

#include "replay_effects.h"

struct Kekkai : Task {
    Vec4 center;
    short stop, duration, frame, unknown36;
    float innerAngle, outerAngle, radius;
    union {
        unsigned color;
        struct {
            unsigned char red : 8;
            unsigned char green : 8;
            unsigned char blue : 8;
            unsigned char alpha : 8;
        };
    };
    float emitAngle;
    unsigned char brightness[16];
    float height[16];
    Vec4 position[16];
    float angle[16];
    float spin, scale;
    signed char phase, nextPoint;
    unsigned char opacity;
};

void updateKekkai(void *data);
void drawKekkai(void *data);
void drawKekkaiBase(Kekkai *effect);
void drawKekkaiRing(Kekkai *effect, int distant);
void drawKekkaiLight(Kekkai *effect);
