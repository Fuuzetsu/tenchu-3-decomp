#include "attachment.h"
#include "math_api.h"
#include "projection.h"

extern ApiMatrix boundsTransform;

void highlightModel(ModelLighting *model)
{
    model->highlighted = 1;
}

void extendSegment(Vec4 *out, const Vec4 *end, const Vec4 *start, float factor)
{
    Vec4 delta;
    scaledDifference(&delta, end, start, factor);
    addDisplacement(out, &delta, start);
}

void scaledDifference(Vec4 *out, const Vec4 *end, const Vec4 *start, float factor)
{
    out->x = (end->x - start->x) * factor;
    out->y = (end->y - start->y) * factor;
    out->z = (end->z - start->z) * factor;
    out->w = end->w - start->w;
}

void transformEffectPoint(Vec4 *out, const Vec4 *point, const Vec4 *offset)
{
    transformPoint(out, point);
    addVector(out, out, offset);
    out->w = 1;
}

void applyBoundsTransform(Vec4 *point)
{
    ApiVector4 v;
    v.x = FLOAT_COMPONENT(point->x);
    v.y = FLOAT_COMPONENT(point->y);
    v.z = FLOAT_COMPONENT(point->z);
    v.w = FLOAT_COMPONENT(point->w);
    apiTransform4(&v, &v, &boundsTransform);
    point->x = FLOAT_COMPONENT(v.x);
    point->y = FLOAT_COMPONENT(v.y);
    point->z = FLOAT_COMPONENT(v.z);
    point->w = FLOAT_COMPONENT(v.w);
}
