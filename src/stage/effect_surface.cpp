#include "collision.h"
#include "effect_surface.h"
#include "terrain.h"
#include "view.h"

extern "C" float atan2f(float y, float x);

float effectFloor(const Vec4 *position, Vec4 *normal)
{
    CollisionBody surfaceProbe;
    Vec4 line;
    CollisionResult collision;
    struct { Vec4 a, b, c; } corners;
    copyVector(&surfaceProbe.position, position);
    surfaceProbe.radius = 1;
    line.x = 0;
    line.y = 0.0f - surfaceProbe.position.y;
    line.z = 0;
    line.w = 1;
    if (traceStageLine(&surfaceProbe, &line, &collision, 0x20000, 0)) {
        line.x = FLOAT_COMPONENT(collision.face.storedNormal.x);
        line.y = FLOAT_COMPONENT(collision.face.storedNormal.y);
        line.z = FLOAT_COMPONENT(collision.face.storedNormal.z);
        line.w = 0;
        if (normal)
            copyVector(normal, &line);
        return collision.point.y;
    }
    line.y = terrainHeight(position);
    terrainTriangle(position, &corners.a, &corners.b, &corners.c);
    if (normal)
        triangleNormal(normal, &corners.a, &corners.b, &corners.c);
    return line.y;
}

void alignEffectCorner(Vec4 *out, Vec4 *center, const Vec4 *corner, const Vec4 *direction)
{
    Vec4 origin, delta;
    Matrix4 rotation;
    setOrigin(&origin);
    subtractVector(&delta, corner, center);
    center->w = 0;
    delta.w = 0;
    translateMatrix(&rotation, &identity, &delta);
    if (!truncateFloat(direction->x * 10000) ||
        truncateFloat(direction->y * 10000) || truncateFloat(direction->z * 10000))
        applyRotationX(&rotation, &rotation, atan2f(direction->z, direction->y));
    if (!truncateFloat(direction->z * 10000) ||
        truncateFloat(direction->x * 10000) || truncateFloat(direction->y * 10000))
        applyRotationZ(&rotation, &rotation, -atan2f(direction->x, direction->y));
    translateMatrix(&rotation, &rotation, center);
    applyMatrix(out, &rotation, &origin);
}
