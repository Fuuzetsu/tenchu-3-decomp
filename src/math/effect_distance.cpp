#include "game_math.h"

float lengthXYZ(const Vec4 *v)
{
    return squareRoot(v->x * v->x + v->y * v->y + v->z * v->z);
}

float distanceY(const Vec4 *a, const Vec4 *b)
{
    return squareRoot((b->y - a->y) * (b->y - a->y));
}
