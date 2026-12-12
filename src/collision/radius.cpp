#include "stage_collision.h"

// Reject triangles that only touch a side of the box. The query bounds
// travel with the body as each face pushes it away from the surface.
#define CHECK_EXTENT(axis)                                            \
    if (w->a.axis < w->b.axis) {                                      \
        w->temp.axis = w->a.axis;                                     \
        w->upper.axis = w->b.axis;                                    \
    } else {                                                          \
        w->temp.axis = w->b.axis;                                     \
        w->upper.axis = w->a.axis;                                    \
    }                                                                 \
    if (w->c.axis < w->temp.axis) w->temp.axis = w->c.axis;           \
    if (w->c.axis > w->upper.axis) w->upper.axis = w->c.axis;         \
    if (!(w->upper.axis > min->axis && w->temp.axis < max->axis)) {   \
        ++triangle;                                                   \
        continue;                                                     \
    }

int resolveGroupRadius(const CollisionGroup *group, CollisionBody *body, float radius,
                       CollisionResult *hit, Vec4 *min, Vec4 *max, unsigned mask, unsigned flags)
{
    int total = 0;
    CollisionWork *w = (CollisionWork *)spriteBuffer;
    const unsigned *material = 0;
    const StageTriangle *triangle;
    int faceIndex, plane;
    float planeDistanceValue;

    w->normal.w = 1.0f;
    hit->count = 0;
    triangle = (const StageTriangle *)(group + 1);
    for (faceIndex = 0; faceIndex < group->count; ++faceIndex) {
        if (triangle->a.w == 0.0f)
            continue;
        material = (const unsigned *)&triangle->a.w;
        if (!(*material & mask)) {
            ++triangle;
            continue;
        }
        if (*material & flags) {
            ++triangle;
            continue;
        }
        copyTriangle(&w->triangle, triangle);
        triangleVertices(&w->a, &w->b, &w->c, &w->triangle);
        CHECK_EXTENT(y);
        CHECK_EXTENT(x);
        CHECK_EXTENT(z);
        copyVector(&w->planeOrigin, &w->a);
        w->normal.x = w->triangle.normal.x;
        w->normal.y = w->triangle.normal.y;
        w->normal.z = w->triangle.normal.z;
        subtractPosition(&w->start, &body->position, &w->normal);
        plane = samplePlaneSide(w);
        if (plane == InFrontOfPlane) {
            ++triangle;
            continue;
        }
        planeDistanceValue = planeDistance(&w->start, &w->normal, &w->planeOrigin, &w->normal);
        offsetAlong(&w->projected, &w->start, &w->normal, planeDistanceValue);
        copyVector(&w->sample, &w->projected);
        if (radius > planeDistanceValue && insideSampleTriangle()) {
            copyVector(&w->temp, &w->normal);
            scaleXYZInPlace(&w->temp, -(radius - planeDistanceValue));
            addDisplacement(&body->position, &body->position, &w->temp);
            addDisplacement(min, min, &w->temp);
            addDisplacement(max, max, &w->temp);
            copyVector(&hit->point, &body->position);
            hit->distance = planeDistanceValue;
            hit->triangleIndex = faceIndex;
            ++total;
            makeCollisionFace(&hit->face, &w->triangle);
            ++hit->count;
        }
        ++triangle;
    }
    return total;
}

int checkBodyRadius(CollisionBody *body, float radius, int option, CollisionResult *hit,
                    unsigned mask, unsigned flags)
{
    int total = 0;
    CollisionWork *w = (CollisionWork *)spriteBuffer;
    int i;
    CollisionGroup *part;
    clearGroupFlags();
    w->min.x = body->position.x - radius - body->radius;
    w->min.y = body->position.y - radius - body->radius;
    w->min.z = body->position.z - radius - body->radius;
    w->max.x = body->position.x + radius + body->radius;
    w->max.y = body->position.y + radius + body->radius;
    w->max.z = body->position.z + radius + body->radius;
    for (i = 0; i < collisionGroupCount; ++i) {
        part = BOH_GROUP(i);
        if (!(part->flags & GroupDisabled)) {
            if (!groupInBounds(part, body, &w->min, &w->max))
                continue;
            if (resolveGroupRadius(part, body, radius, &w->result, &w->min, &w->max, mask, flags)) {
                copyCollision(hit, &w->result);
                hit->count = w->result.count;
                ++total;
            }
        }
    }
    return total;
}
