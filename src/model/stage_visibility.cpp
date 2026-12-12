#include "model_motion.h"
#include "render.h"
#include "stage.h"

int stageBoundsOutsideView(const ApiVector3 &minimum, const ApiVector3 &maximum)
{
    if (currentStage == 26 || getGameMode() == 6)
        return 0;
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
        if (bounds[k].w < 0.0f) {
            bounds[k].x /= 0.0f - bounds[k].w;
            bounds[k].y /= 0.0f - bounds[k].w;
        } else {
            bounds[k].x /= bounds[k].w;
            bounds[k].y /= bounds[k].w;
        }
    }
    for (k = 0; k < 8; ++k)
        if (bounds[k].w >= 0.0f)
            break;
    if (k == 8)
        return 1;
    for (k = 0; k < 8; ++k) {
        if (currentStage == 30) {
            if (bounds[k].w <= 5000.0f)
                break;
        } else if (currentStage == 6) {
            if (bounds[k].w <= 8000.0f)
                break;
        } else {
            if (bounds[k].w <= 12000.0f)
                break;
        }
    }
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
