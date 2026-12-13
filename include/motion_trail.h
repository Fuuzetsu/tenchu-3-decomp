#pragma once

#include "game_math.h"

struct MotionTrail {
    Vec4 edge[2];
    Vec4 history[8][2];
    Vec4 startColor, endColor;
    int frame;
    int unknown144[3];
};

void initMotionTrail(MotionTrail *trail, const Vec4 *from, const Vec4 *to,
                     const Vec4 *startColor, const Vec4 *endColor);
void drawMotionTrail(MotionTrail *trail, const Matrix4 *transform);
