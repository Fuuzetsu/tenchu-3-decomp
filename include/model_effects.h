#pragma once

#include "lighting.h"
#include "task.h"

struct Breath : Task {
    ModelLighting *model;
    float *health;
    Vec4 mouth, positions[6], velocities[6];
    float size[6];
    unsigned char alpha[6];
    short life[6], delay[6], phase[6];
    short interval, stop;
};

struct Bubbles : Task {
    ModelLighting *model;
    float *health;
    short timer;
};

Breath *createBreath(ModelLighting *model, float *health);
void updateBreath(void *task);
void drawBreath(void *task);
void renderBreath(Breath *breath);

Bubbles *createBubbles(ModelLighting *model, float *health);
void updateBubbles(void *task);
