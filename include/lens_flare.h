#pragma once

#include "game_math.h"

struct FlareTile {
    short u0, v0, u1, v1;
};

struct FlareLayer {
    int radius, color;
    float distance;
    unsigned char tile, subtract;
    short reserved;
    unsigned unused;
};

struct FlarePattern {
    FlareLayer *layers;
    int count;
};

extern FlareTile flareTiles[4];
extern FlarePattern flarePatterns[11];

void rotateFlareVector(Vec4 *out, const Vec4 *point, const Vec4 *angles);
void drawDirectionalEffect(int id, float strength, Vec4 *position, int fromCamera);
void renderLensFlare(int view, int id, float strength, const Vec4 *angles);
void createStage26Flare();
