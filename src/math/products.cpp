#include "game_math.h"
#include "math_api.h"

float dotXYZ(const Vec4 *a, const Vec4 *b)
{
    ApiVector3 u, v;
    u.x = a->x;
    u.y = a->y;
    u.z = a->z;
    v.x = b->x;
    v.y = b->y;
    v.z = b->z;
    return apiDot3(&u, &v);
}

void crossXYZ(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    ApiVector3 u, v, normal;
    u.x = a->x;
    u.y = a->y;
    u.z = a->z;
    v.x = b->x;
    v.y = b->y;
    v.z = b->z;
    apiCross3(&normal, &u, &v);
    out->x = normal.x;
    out->y = normal.y;
    out->z = normal.z;
    out->w = 0.0f;
}

void normalizeXYZ(Vec4 *v)
{
    ApiVector3 direction;
    direction.x = v->x;
    direction.y = v->y;
    direction.z = v->z;
    apiNormalize3(&direction, &direction);
    v->x = direction.x;
    v->y = direction.y;
    v->z = direction.z;
}

float dotProduct(const Vec4 *a, const Vec4 *b)
{
    return dotXYZ(a, b);
}

void perpendicularToEdge(const Vec4 *a, const Vec4 *b, const Vec4 *c, Vec4 *out)
{
    Vec4 tangent, bitangent;
    subtractPosition(&tangent, b, a);
    subtractPosition(&bitangent, c, a);
    crossXYZ(&bitangent, &tangent, &bitangent);
    crossXYZ(out, &tangent, &bitangent);
}

void normalizedVector(Vec4 *out, const Vec4 *in)
{
    ApiVector3 direction;
    direction.x = in->x;
    direction.y = in->y;
    direction.z = in->z;
    apiNormalize3(&direction, &direction);
    out->x = direction.x;
    out->y = direction.y;
    out->z = direction.z;
    out->w = in->w;
}

void squareVector(Vec4 *out, const Vec4 *in)
{
    multiplyVector(out, in, in);
}

void divideVector(Vec4 *out, const Vec4 *in, float divisor)
{
    float reciprocal = 1.0f / divisor;
    out->x = in->x * reciprocal;
    out->y = in->y * reciprocal;
    out->z = in->z * reciprocal;
    out->w = in->w * reciprocal;
}

// This direction of the three-component copy shares code with vectorToApi.
void vectorFromApi(Vec4 *out, const ApiVector3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void normalizeIntoXYZ(Vec4 *out, const Vec4 *in)
{
    ApiVector3 direction;
    vectorToApi(&direction, in);
    apiNormalize3(&direction, &direction);
    vectorFromApi(out, &direction);
}
