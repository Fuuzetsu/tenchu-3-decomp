#pragma once

#include "math_api.h"
#include <cassert>

// Use host arithmetic at the platform boundary.
#ifndef HOST_VECTOR3_CTOR
#define HOST_VECTOR3_CTOR
ApiVector3::ApiVector3() {}
#endif
float apiDot3(const ApiVector3 *a, const ApiVector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

ApiVector3 *apiNormalize3(ApiVector3 *out, const ApiVector3 *in)
{
    float scale = squareRoot(apiDot3(in, in));
    assert(scale > 0);
    out->x = in->x / scale;
    out->y = in->y / scale;
    out->z = in->z / scale;
    return out;
}

ApiVector3 *apiCross3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    return out;
}
