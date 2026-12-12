#include "game_math.h"

extern "C" float sqrtf(float);

float squareRoot(float value)
{
    return sqrtf(value);
}

float lengthSquaredXYZ(const Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    return squared;
}

static float separationSquared(const Vec4 *a, const Vec4 *b)
{
    float squared = (a->x - b->x) * (a->x - b->x)
                  + (a->y - b->y) * (a->y - b->y)
                  + (a->z - b->z) * (a->z - b->z);
    return squared;
}

static float separationSquaredXZ(const Vec4 *a, const Vec4 *b)
{
    float squared = (a->x - b->x) * (a->x - b->x)
                  + (a->z - b->z) * (a->z - b->z);
    return squared;
}

float lengthSquared(const Vec4 *v)
{
    return lengthSquaredXYZ(v);
}

float length(const Vec4 *v)
{
    return squareRoot(lengthSquared(v));
}

float distanceXYZ(const Vec4 *a, const Vec4 *b)
{
    return squareRoot(separationSquared(a, b));
}

float distanceXZ(const Vec4 *a, const Vec4 *b)
{
    return squareRoot(separationSquaredXZ(a, b));
}

float distanceSquared(const Vec4 *a, const Vec4 *b)
{
    return separationSquared(a, b);
}

float horizontalDistanceSquared(const Vec4 *a, const Vec4 *b)
{
    return separationSquaredXZ(a, b);
}
