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

int findEffectGround(float *height, float x, float y, float z)
{
    Vec4 position;
    position.x = x;
    position.y = y;
    position.z = z;
    position.w = 1;
    *height = terrainHeight(&position);
    if (*height > y + 5)
        return 0;
    return 1;
}

int findEffectSlope(float *height, float x, float y, float z, Vec4 *normal)
{
    Vec4 origin;
    struct { Vec4 a, b, c; } corners;
    origin.x = x;
    origin.y = y;
    origin.z = z;
    origin.w = 1;
    *height = terrainHeight(&origin);
    terrainTriangle(&origin, &corners.a, &corners.b, &corners.c);
    triangleNormal(normal, &corners.a, &corners.b, &corners.c);
    if (*height > y + 5)
        return 0;
    return 1;
}

extern "C" void *memset(void *dest, int value, unsigned size);

int traceEffectGround(float *height, float x, float y, float z, Vec4 *normal)
{
    CollisionBody surfaceProbe;
    Vec4 line;
    CollisionResult collision;
    struct { Vec4 a, b, c; } corners;
    memset(&collision, 0, sizeof(collision));
    surfaceProbe.position.x = x;
    surfaceProbe.position.y = y;
    surfaceProbe.position.z = z;
    surfaceProbe.position.w = 1;
    surfaceProbe.radius = 1;
    line.x = 0;
    line.y = 5;
    line.z = 0;
    line.w = 1;
    if (traceStageLine(&surfaceProbe, &line, &collision, 0x20000, 0)) {
        *height = FLOAT_COMPONENT(collision.point.y);
        if (normal) {
            normal->x = FLOAT_COMPONENT(collision.face.storedNormal.x);
            normal->y = FLOAT_COMPONENT(collision.face.storedNormal.y);
            normal->z = FLOAT_COMPONENT(collision.face.storedNormal.z);
            normal->w = 1;
        }
        return 1;
    }
    *height = terrainHeight(&surfaceProbe.position);
    terrainTriangle(&surfaceProbe.position, &corners.a, &corners.b, &corners.c);
    if (normal)
        triangleNormal(normal, &corners.a, &corners.b, &corners.c);
    if (*height > y + 5)
        return 0;
    return 1;
}

float effectClearance(const Vec4 *position, float radius)
{
    CollisionBody surfaceProbe;
    CollisionResult collision;
    Vec4 line;
    copyVector(&surfaceProbe.position, position);
    surfaceProbe.radius = radius;
    line.x = 0;
    line.y = -position->y;
    line.z = 0;
    line.w = 1;
    if (traceStageLine(&surfaceProbe, &line, &collision, 0x20000, 0))
        return 10;
    return line.y = terrainHeight(position);
}
