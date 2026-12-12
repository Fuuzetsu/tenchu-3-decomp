#include "model_motion.h"
#include "render.h"

int boundsOutsideView(const ApiVector3 &minimum, const ApiVector3 &maximum)
{
    ApiMatrix base, perspective;
    ApiVector4 bounds[8];
    GetTransform(ViewSlot, &base);
    GetTransform(ProjectionSlot, &perspective);
    base *= perspective;

#define CORNER(index, left, bottom, nearSide) \
    bounds[index].x = left.x;                \
    bounds[index].y = bottom.y;              \
    bounds[index].z = nearSide.z;            \
    bounds[index].w = 1.0f
    CORNER(0, minimum, minimum, minimum);
    CORNER(1, maximum, minimum, minimum);
    CORNER(2, minimum, maximum, minimum);
    CORNER(3, minimum, minimum, maximum);
    CORNER(4, maximum, maximum, minimum);
    CORNER(5, maximum, minimum, maximum);
    CORNER(6, minimum, maximum, maximum);
    CORNER(7, maximum, maximum, maximum);
#undef CORNER

    int k = 0;
    for (k = 0; k < 8; ++k) {
        apiTransform4(&bounds[k], &bounds[k], &base);
        bounds[k].x /= bounds[k].w;
        bounds[k].y /= bounds[k].w;
        if (bounds[k].w < 0.0f) {
            bounds[k].x *= -1.0f;
            bounds[k].y *= -1.0f;
        }
        if (bounds[k].w <= 100.0f && bounds[k].w >= -100.0f && minimum.y != maximum.y)
            return 0;
    }
    for (k = 0; k < 8; ++k)
        if (bounds[k].w >= 0.0f)
            break;
    if (k == 8)
        return 1;
    for (k = 0; k < 8; ++k)
        if (bounds[k].w <= 5000.0f)
            break;
    if (k == 8)
        return 1;

    float edge = 1.0f;
    for (k = 0; k < 8; ++k) {
        if (bounds[k].x >= -edge && bounds[k].y >= -edge &&
            bounds[k].x <= edge && bounds[k].y <= edge)
            return 0;
    }
    // A box can cross the viewport even with all eight corners outside.
    for (k = 0; k < 8; ++k)
        if (bounds[k].x >= -edge)
            break;
    if (k == 8)
        return 1;
    for (k = 0; k < 8; ++k)
        if (bounds[k].x <= edge)
            break;
    if (k == 8)
        return 1;
    for (k = 0; k < 8; ++k)
        if (bounds[k].y >= -edge)
            break;
    if (k == 8)
        return 1;
    for (k = 0; k < 8; ++k)
        if (bounds[k].y <= edge)
            break;
    if (k == 8)
        return 1;
    return 0;
}
