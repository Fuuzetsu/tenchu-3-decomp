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

struct IzuThunder : Task {
    Vec4 points[30];
    float spread;
    short startJitter, endJitter;
    short unknown208[15], life;
};

Task *createIzuThunder(const Vec4 *position);
void updateIzuThunder(void *data);
void drawIzuThunder(void *data);
void drawIzuSegment(IzuThunder *bolt, int segment);
void drawIzuGlow(IzuThunder *bolt, int segment);
