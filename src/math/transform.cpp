#include "projection.h"
#include "math_api.h"

void transformVector(Vec4 *out, const Vec4 *in)
{
    ApiVector4 v;
    v.x = in->x;
    v.y = in->y;
    v.z = in->z;
    v.w = in->w;
    apiTransform4(&v, &v, &projection);
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    out->w = v.w;
}

void transformVectorInPlace(Vec4 *point)
{
    ApiVector4 v;
    v.x = point->x;
    v.y = point->y;
    v.z = point->z;
    v.w = point->w;
    apiTransform4(&v, &v, &projection);
    point->x = v.x;
    point->y = v.y;
    point->z = v.z;
    point->w = v.w;
}

void transformPoint(Vec4 *out, const Vec4 *in)
{
    ApiVector4 v;
    v.x = in->x;
    v.y = in->y;
    v.z = in->z;
    v.w = 1.0f;
    apiTransform4(&v, &v, &projection);
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    out->w = v.w;
}

void transformAndOffset(Vec4 *point, const Vec4 *offset)
{
    transformPoint(point, point);
    addVector(point, point, offset);
    point->w = 1.0f;
}

void applyProjection(Vec4 *out, const Vec4 *in)
{
    transformVector(out, in);
}

void applyProjectionInPlace(Vec4 *point)
{
    transformVectorInPlace(point);
}
