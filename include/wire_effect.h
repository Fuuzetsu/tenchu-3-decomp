#pragma once

#include "replay_effects.h"

struct WireCloud : Task {
    Vec4 origin, axis;
    ModelLighting *model;
    Vec4 position[20], velocity[20];
    float size[20];
    unsigned char alpha[20];
    short life[20], phase[20];
    short timer;
};

WireCloud *createWireBurst(Vec4 *position, ModelLighting *model);
void updateWireEffect(void *data);
void updateWireBurst(void *data);
void drawWireCloud(void *data);
void renderWireCloud(WireCloud *cloud, int screen);
