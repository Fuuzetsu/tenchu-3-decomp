#pragma once

#include "game_math.h"

float effectFloor(const Vec4 *position, Vec4 *normal);
void alignEffectCorner(Vec4 *out, Vec4 *center, const Vec4 *corner, const Vec4 *direction);
void orientEffectPoint(Vec4 *out, Vec4 *position, Vec4 *offset, const Vec4 *direction);
