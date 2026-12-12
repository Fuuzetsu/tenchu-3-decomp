#include "stage.h"
#include "terrain.h"

int querySurface(const Vec4 *position, float margin, float *height, unsigned char *material)
{
    CollisionResult intersect;
    unsigned char surfaceType;
    float floorY;
    Vec4 displacement;
    CollisionBody surfaceProbe;
    floorY = terrainMaterialHeight(position, &surfaceType);
    *height = floorY;
    if (margin >= floorY - position->y) {
        *material = stageMaterial(surfaceType);
        return 1;
    }
    copyVector(&surfaceProbe.position, position);
    surfaceProbe.radius = surfaceProbe.height = 1.0f;
    zeroVector(&displacement);
    displacement.y = margin;
    if (traceBody(&surfaceProbe, &displacement, &intersect, 0x20000, 0)) {
        surfaceType = (unsigned char)((intersect.face.flags >> 8) & 7);
        *material = stageMaterial(surfaceType);
        *height = intersect.point.y;
        return 2;
    }
    return 0;
}
