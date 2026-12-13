#pragma once

#include "game_math.h"

float effectFloor(const Vec4 *position, Vec4 *normal);
void alignEffectCorner(Vec4 *out, Vec4 *center, const Vec4 *corner, const Vec4 *direction);
void orientEffectPoint(Vec4 *out, Vec4 *position, Vec4 *offset, const Vec4 *direction);

int findEffectGround(float *height, float x, float y, float z);
int findEffectSlope(float *height, float x, float y, float z, Vec4 *normal);
int traceEffectGround(float *height, float x, float y, float z, Vec4 *normal);
float effectClearance(const Vec4 *position, float radius);
