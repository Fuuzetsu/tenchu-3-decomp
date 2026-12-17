#pragma once

#include "math_api.h"

struct ProjectedPoint {
    int x, y, z;
    float w;
};

extern ApiMatrix projection;

void setProjection(const Matrix4 *source);
void projectHomogeneous(ProjectedPoint *out, const Vec4 *point);
void projectPoint(ProjectedPoint *out, const Vec4 *point);
void projectPoints(int *out, const float *vertices, int count);
int projectOutside(const IntVec4 *lower, const IntVec4 *upper, IntVec4 *out, const Vec4 *point);
int fixedCoordinate(float value);

void transformVector(Vec4 *out, const Vec4 *in);
void transformVectorInPlace(Vec4 *point);
void transformPoint(Vec4 *out, const Vec4 *in);
void transformAndOffset(Vec4 *point, const Vec4 *offset);
void applyProjection(Vec4 *out, const Vec4 *in);
void applyProjectionInPlace(Vec4 *point);

extern IntVec4 clipMin;
extern IntVec4 clipMax;
void selectClipBounds(int viewport);
int clipLine(ProjectedPoint *a, ProjectedPoint *b);
