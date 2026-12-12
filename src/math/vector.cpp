#include "game_math.h"

void setOrigin(Vec4 *point)
{
    point->x = 0.0f;
    point->y = 0.0f;
    point->z = 0.0f;
    point->w = 1.0f;
}

void truncateVector(IntVec4 *out, const Vec4 *in)
{
    out->x = (int)in->x;
    out->y = (int)in->y;
    out->z = (int)in->z;
    out->w = (int)in->w;
}

void subtractVector(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w - b->w;
}

void subtractPosition(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = b->w;
}

void scaleVector(Vec4 *out, const Vec4 *in, float factor)
{
    out->x = in->x * factor;
    out->y = in->y * factor;
    out->z = in->z * factor;
    out->w = in->w * factor;
}

void scaleXYZ(Vec4 *out, const Vec4 *in, float factor)
{
    out->x = in->x * factor;
    out->y = in->y * factor;
    out->z = in->z * factor;
    out->w = in->w;
}

void addVector(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->w = a->w + b->w;
}

void addPosition(Vec4 *out, const Vec4 *delta)
{
    out->x += delta->x;
    out->y += delta->y;
    out->z += delta->z;
    out->w = delta->w;
}

void subtractPositionInPlace(Vec4 *out, const Vec4 *other)
{
    out->x -= other->x;
    out->y -= other->y;
    out->z -= other->z;
    out->w = other->w;
}

void interpolateVector(Vec4 *out, const Vec4 *start, const Vec4 *end, float weight)
{
    Vec4 weightedStart, weightedEnd;
    float firstWeight = 1.0f - weight;
    if (weight >= 1.0f) {
        copyVector(out, end);
    } else if (weight <= 0.0f) {
        copyVector(out, start);
    } else {
        scaleVector(&weightedStart, start, firstWeight);
        scaleVector(&weightedEnd, end, weight);
        addVector(out, &weightedStart, &weightedEnd);
    }
}
