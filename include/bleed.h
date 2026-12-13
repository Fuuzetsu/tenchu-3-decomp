#pragma once

#include "blood_effects.h"

struct BleedStrip {
    Vec4 corners[4], offset, velocity;
    unsigned char alpha;
    short timer, phase;
};

struct BleedDrops {
    Vec4 position[10], velocity[10];
    short tile[10];
    float size[10];
    unsigned char alpha[10];
    short timer[10], phase[10];
};

struct Bleed : Task {
    Vec4 *source;
    ModelLighting *model;
    short joint;
    Vec4 offset, position, localDirection, direction;
    short interval, cut, life, flags;
    BleedStrip strips[3];
    BleedDrops drops;
};

Task *createBleed(ModelLighting *model, short joint, const Vec4 *offset, const Vec4 *direction, short flags);
void createJoint11Bleed(ModelLighting *model, short flags);
void updateBleed(void *task);
void drawBleed(void *task);
void stepBleedStrip(Bleed *emitter, BleedStrip *strip);
void stepBleedDrops(Bleed *emitter, BleedDrops *drops);
void drawBleedStrip(Bleed *emitter, BleedStrip *strip);
void drawBleedDrops(Bleed *emitter, BleedDrops *drops);
void renderBleedStrip(Bleed *emitter, BleedStrip *strip, int screen);
void renderBleedDrops(Bleed *emitter, BleedDrops *drops, int screen);
