#include "light_patch.h"

int projectHeight(Vec4 *point, const Vec4 *a, const Vec4 *b, const Vec4 *c)
{
    Vec4 first, second;
    float ny;
    subtractVector(&first, a, c);
    subtractVector(&second, b, c);
    ny = first.z * second.x - first.x * second.z;
    if (ny == 0.0f)
        return 0;
    point->y = 0.0f - (((first.y * second.z - first.z * second.y) * (point->x - c->x)
                      + (first.x * second.y - first.y * second.x) * (point->z - c->z))
                      / ny - c->y);
    return 1;
}

void edgeSign(Vec4 *out, const Vec4 *a, const Vec4 *b, const Vec4 *position)
{
    Vec4 fromA, fromB;
    subtractVector(&fromA, position, a);
    subtractVector(&fromB, position, b);
    fromA.y = fromB.y = 0.0f;
    crossXYZ(out, &fromA, &fromB);
    out->x = absoluteValue(out->x);
    out->z = absoluteValue(out->z);
    normalizeXYZ(out);
    if (out->y < 0.0f)
        out->y = -1.0f;
    else if (out->y > 0.0f)
        out->y = 1.0f;
    else
        out->y = 0.0f;
}

int lightPatchTriangle(const LightPatch *patch, const Vec4 *position)
{
    Vec4 first, second, third;
    if (position->y < patch->minY || position->y > patch->maxY)
        return 0;

    edgeSign(&first, &patch->corners[0], &patch->corners[1], position);
    edgeSign(&second, &patch->corners[1], &patch->corners[2], position);
    edgeSign(&third, &patch->corners[2], &patch->corners[0], position);
    if (first.x == second.x && first.y == second.y && first.z == second.z &&
        first.x == third.x && first.y == third.y && first.z == third.z)
        return 1;

    // The second edge is the shared diagonal.
    edgeSign(&first, &patch->corners[2], &patch->corners[3], position);
    edgeSign(&third, &patch->corners[3], &patch->corners[1], position);
    if (first.x == second.x && first.y == second.y && first.z == second.z &&
        first.x == third.x && first.y == third.y && first.z == third.z)
        return 2;
    return 0;
}

int inSlopedLightPatch(const LightPatch *patch, const Vec4 *position)
{
    int triangle = lightPatchTriangle(patch, position);
    Vec4 surface;
    if (!triangle)
        return 0;
    copyVector(&surface, position);
    if (triangle == 1) {
        if (!projectHeight(&surface, &patch->corners[0], &patch->corners[1], &patch->corners[2]))
            return 0;
    } else {
        if (!projectHeight(&surface, &patch->corners[1], &patch->corners[2], &patch->corners[3]))
            return 0;
    }
    if (position->y <= patch->maxY && position->y >= surface.y)
        return 1;
    return 0;
}

int inRectLightPatch(const LightPatch *patch, const Vec4 *position)
{
    if (position->y < patch->minY || position->y > patch->maxY)
        return 0;
    if (position->x < patch->corners[0].x || position->x > patch->corners[1].x)
        return 0;
    if (position->z > patch->corners[0].z || position->z < patch->corners[3].z)
        return 0;
    return 1;
}
