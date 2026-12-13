#pragma once

#include "stage.h"

struct ArrowFireCloud : Task {
    Vec4 *origin;
    Vec4 position[10], velocity[10];
    float size[10];
    unsigned char alpha[10];
    short tile[10], phase[10], life[10], stop;
};

struct ArrowFire : Task {
    ArrowFireCloud *fire, *smoke;
    ModelLighting *model;
    Vec4 position;
    short side, timer, phase;
};

void fireArrowHitAction(Actor *actor);
ArrowFire *startArrowFire(ModelLighting *model, float seconds, short side);
void updateArrowFire(void *data);
void updateArrowFlames(void *data);
void updateArrowSmoke(void *data);
void drawArrowFlames(void *data);
void drawArrowSmoke(void *data);
void renderArrowFlames(ArrowFireCloud *cloud, int screen);
void renderArrowSmoke(ArrowFireCloud *cloud, int screen);
