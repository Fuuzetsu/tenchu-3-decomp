#pragma once

#include "stage.h"

struct EyeGlow : Task {
    Vec4 history[2][4];
    ModelLighting *model;
    short intensity, phase;
    unsigned char alpha[4];
    short step, stop;
    float *health;
};

EyeGlow *createEyeEffect(ModelLighting *model, float *health);
void updateEyeGlow(void *data);
void locateEyes(EyeGlow *eyes);
void drawEyeGlow(void *data);
void renderEyeGlow(EyeGlow *eyes, int screen);
