#include "body_list.h"
#include "screen.h"

void drawDebugBounds(const Vec4 *start, const Vec4 *end, unsigned color, int mode);
void drawCylinder(const Vec4 *center, float height, float radius, unsigned color, int mode);

int cylindersOverlap(const Vec4 *a, float heightA, float radiusA,
                     const Vec4 *b, float heightB, float radiusB)
{
    struct {
        float first, second;
        float unused[2];
        float x, z;
    } d;
    if (a->y >= b->y + heightB && b->y >= a->y + heightA) {
        d.first = radiusA;
        d.second = radiusB;
        d.x = b->x - a->x;
        d.z = b->z - a->z;
        d.first *= d.first;
        d.second *= d.second;
        d.x *= d.x;
        d.z *= d.z;
        // The game sums the squared radii individually.
        d.first += d.second;
        d.x += d.z;
        d.first = d.x - d.first;
        if (d.first <= 0.0f)
            return 1;
    }
    return 0;
}

int segmentBoundsOverlap(const Vec4 *base, float height, float radius,
                         const Vec4 *start, const Vec4 *end, float segmentRadius)
{
    Vec4 boxMin, boxMax;
    copyVector(&boxMin, start);
    copyVector(&boxMax, end);
    if (start->x > end->x) {
        boxMax.x = boxMin.x;
        boxMin.x = end->x;
    }
    if (start->y > end->y) {
        boxMax.y = boxMin.y;
        boxMin.y = end->y;
    }
    if (start->z > end->z) {
        boxMax.z = boxMin.z;
        boxMin.z = end->z;
    }
    if (displayFlags & 0x80000) {
        drawDebugBounds(&boxMin, &boxMax, 0x80ffffff, 0);
        drawCylinder(base, height, radius, 0x8000ff00, 0);
    }
    // The segment radius is passed in but the bounds use only its endpoints.
    if (base->y < boxMin.y)
        return 0;
    if (base->y + height > boxMax.y)
        return 0;
    if (base->x + radius < boxMin.x)
        return 0;
    if (base->x - radius > boxMax.x)
        return 0;
    if (base->z + radius < boxMin.z)
        return 0;
    if (base->z - radius > boxMax.z)
        return 0;
    return 1;
}

int sphereOverlapsBody(const Vec4 *base, float height, float radius,
                       const Vec4 *center, float unusedHeight, float sphereRadius)
{
    float low = height - sphereRadius + base->y;
    float maxY = base->y + sphereRadius;
    float range;
    if (center->y > maxY)
        return 0;
    if (center->y < low)
        return 0;
    range = distanceXZ(base, center);
    if (range > radius + sphereRadius)
        return 0;
    return 1;
}
