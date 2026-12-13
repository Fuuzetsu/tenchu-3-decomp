#pragma once

#include "cut_actions.h"

struct Shimmer : Task {
    Vec4 center, direction;
    short cut;
    Vec4 position[20], velocity[20];
    float radius[20];
    short life[20], phase[20];
};

struct RingDust : Task {
    short mode;
    Vec4 center;
    float height;
    short cut;
    CutSprites<40> sprites;
};

struct Rubble : Task {
    ModelLighting model;
    float floor;
    Vec4 velocity;
    short phase;
    CutSprites<8> sprites;
};

void updateShimmer(void *data);
void drawShimmer(void *data);
void renderShimmer(Shimmer *effect);
void updateRingDust(void *data);
void drawRingDust(void *data);
void renderRingDust(RingDust *effect);
Rubble *createRubble(const Vec4 *position, float floor, unsigned offset, int index);
void updateRubble(void *data);
void drawRubble(void *data);
void stepRubbleDust(Rubble *effect, CutSprites<8> *sprites);
void drawRubbleDust(Rubble *effect, CutSprites<8> *sprites);
void renderRubbleDust(Rubble *effect, CutSprites<8> *sprites);
