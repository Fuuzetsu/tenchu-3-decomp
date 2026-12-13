#pragma once

#include "lighting.h"
#include "task.h"

struct Thunder : Task {
    ModelLighting *source;
    float ground;
    Vec4 points[40];
    unsigned char alpha[40];
    short parity, intensity, soundDelay;
};

extern Thunder *activeThunder;
int thunderFlashActive();
Thunder *createThunder(ModelLighting *source);
void updateThunder(void *task);
void drawThunder(void *task);
void drawThunderFlash(Thunder *bolt);
void drawThunderSegment(Thunder *bolt, int segment);
void drawThunderGlow(Thunder *bolt);
