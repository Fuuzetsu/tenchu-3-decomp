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

void addVectorInPlace(Vec4 *out, const Vec4 *delta)
{
    out->x += delta->x;
    out->y += delta->y;
    out->z += delta->z;
    out->w += delta->w;
}

void offsetAlong(Vec4 *out, const Vec4 *base, const Vec4 *direction, float amount)
{
    out->x = direction->x * amount + base->x;
    out->y = direction->y * amount + base->y;
    out->z = direction->z * amount + base->z;
    out->w = 0.0f;
}

void addDisplacement(Vec4 *out, const Vec4 *delta, const Vec4 *base)
{
    out->x = delta->x + base->x;
    out->y = delta->y + base->y;
    out->z = delta->z + base->z;
    out->w = base->w;
}

void scaleXYZInPlace(Vec4 *v, float factor)
{
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

void squareActorDelta(Vec4 *out, const Vec4 *v)
{
    multiplyVector(out, v, v);
}

void addScaledVector(Vec4 *dest, const Vec4 *src, float amount)
{
    dest->x += src->x * amount;
    dest->y += src->y * amount;
    dest->z += src->z * amount;
    dest->w = src->w;
}

void blendXYZ(Vec4 *out, const Vec4 *a, const Vec4 *b, float weight)
{
    out->x = a->x * weight + (1.0f - weight) * b->x;
    out->y = a->y * weight + (1.0f - weight) * b->y;
    out->z = a->z * weight + (1.0f - weight) * b->z;
}
