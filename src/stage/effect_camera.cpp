#include "view.h"

void effectCameraPosition(int screen, Vec4 *out)
{
    if (screen) {
        out->x = secondaryCamera->eye.x;
        out->y = secondaryCamera->eye.y;
        out->z = secondaryCamera->eye.z;
        out->w = 1;
    } else {
        out->x = primaryCamera->eye.x;
        out->y = primaryCamera->eye.y;
        out->z = primaryCamera->eye.z;
        out->w = 1;
    }
}
