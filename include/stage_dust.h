#pragma once

#include "ground_effects.h"

struct GroundDust : Task {
    Vec4 center, position[10], velocity[10];
    short tile[10];
    float size[10];
    unsigned char alpha[10];
    short life, phase;
};

struct ColoredDust : Task {
    Vec4 center;
    unsigned color;
    Vec4 position[30], velocity[30];
    float angle[30], spin[30];
    short tile[30];
    float size[30];
    unsigned char alpha[30];
    short remaining[30], phase[30], life;
};

void updateGroundDust(void *task);
void drawGroundDust(void *task);
void renderGroundDust(GroundDust *dust);
void updateColoredDust(void *task);
void drawColoredDust(void *task);
void renderColoredDust(ColoredDust *dust, int screen);

struct HitSpark : Task {
    Vec4 center, head[8], tail[8], velocity[8];
    unsigned char alpha[8];
    short remaining[8], life, phase[8];
};

void updateHitSpark(void *task);
void drawHitSpark(void *task);
void renderHitSpark(HitSpark *spark);
