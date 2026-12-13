#pragma once

#include "stage.h"

struct BlinkingLight {
    Vec4 position;
    int phase;
};

struct BeamSite {
    Vec4 position;
    float tilt;
    unsigned char heading, reverse;
};

struct RotatingBeam {
    unsigned char unknown0;
    float pitch, yaw, roll;
    int unknown10;
    unsigned char unknown14;
};

struct Stage17Effect : Task {
    unsigned char timer, phase;
    RotatingBeam *beams;
};

extern BlinkingLight stage17BlinkingLights[25];
extern BeamSite stage17Beams[18];
void createStage17Effect();
void updateStage17Effect(void *data);
void drawStage17Effect(void *data);
