#pragma once

#include "stage.h"

struct SikiStrip {
    short state;
};

struct SikiRipple {
    Vec4 position[8][6], velocity[8][6];
    float radius[8][6];
    unsigned char alpha[8][6];
    short timer[8][6], phase[8][6];
};

struct SikiTrail : Task {
    ModelLighting *model;
    int joint;
    Vec4 goal, origin, point[8], velocity[8];
    short reach, phase;
    SikiStrip strip;
    SikiRipple ripple;
};

SikiTrail *createSikiTrail(ModelLighting *model, int joint, Vec4 *goal);
void retractSikiTrail(SikiTrail *effect);
void updateSikiTrail(void *data);
void drawSikiTrail(void *data);
void updateSikiStrip(SikiTrail *effect, SikiStrip *strip);
void drawSikiStrip(SikiTrail *effect, SikiStrip *strip);
void renderSikiStrip(SikiTrail *effect, SikiStrip *strip);
void updateSikiRipples(SikiTrail *effect, SikiRipple *mist);
void drawSikiRipples(SikiTrail *effect, SikiRipple *mist);
void renderSikiRipples(SikiTrail *effect, SikiRipple *mist, int viewIndex);
