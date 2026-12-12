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
