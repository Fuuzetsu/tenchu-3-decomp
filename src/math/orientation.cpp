#include "game_math.h"
#include "math_api.h"

extern "C" float atan2f(float y, float x);
extern "C" float sqrtf(float value);
extern "C" void *memset(void *dest, int value, unsigned size);

void zeroVector(Vec4 *out)
{
    memset(out, 0, sizeof(Vec4));
}

void multiplyVector(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x * b->x;
    out->y = a->y * b->y;
    out->z = a->z * b->z;
    out->w = a->w * b->w;
}

void anglesBetween(Vec4 *out, const Vec4 *from, const Vec4 *to)
{
    Vec4 delta;
    zeroVector(out);
    subtractVector(&delta, to, from);
    out->y = atan2f(-delta.x, -delta.z);
    out->x = atan2f(delta.y, sqrtf(delta.x * delta.x + delta.z * delta.z));
}

void directionAngles(Vec4 *out, const Vec4 *direction)
{
    Vec4 squares;
    zeroVector(out);
    multiplyVector(&squares, direction, direction);
    out->y = atan2f(-direction->x, -direction->z);
    out->x = atan2f(direction->y, sqrtf(squares.x + squares.z));
}

void triangleNormal(Vec4 *out, const Vec4 *a, const Vec4 *b, const Vec4 *c)
{
    unitSurfaceNormal(out, a, b, c);
}

void unitSurfaceNormal(Vec4 *out, const Vec4 *a, const Vec4 *b, const Vec4 *c)
{
    ApiVector3 vertices[3];
    vertices[0].x = a->x;
    vertices[0].y = a->y;
    vertices[0].z = a->z;
    vertices[1].x = b->x;
    vertices[1].y = b->y;
    vertices[1].z = b->z;
    vertices[2].x = c->x;
    vertices[2].y = c->y;
    vertices[2].z = c->z;
    vertices[1] = vertices[1] - vertices[0];
    vertices[2] = vertices[2] - vertices[0];
    apiCross3(&vertices[0], &vertices[1], &vertices[2]);
    apiNormalize3(&vertices[0], &vertices[0]);
    out->x = vertices[0].x;
    out->y = vertices[0].y;
    out->z = vertices[0].z;
    out->w = 0.0f;
}
