#include "stage_collision.h"

void clearGroupFlags()
{
    short i;
    CollisionGroup *group;
    if (collisionRoot) {
        for (i = 0; i < collisionGroupCount; ++i) {
            group = BOH_GROUP(i);
            // The original visited bit is outside the byte-sized field.
            group->flags &= ~GroupVisited;
        }
    }
}

#define CHECK_BOUNDS(aMin, aMax, bMin, bMax) \
    if ((aMin).y > (bMax).y) return 0;        \
    if ((bMin).y > (aMax).y) return 0;        \
    if ((aMin).x > (bMax).x) return 0;        \
    if ((bMin).x > (aMax).x) return 0;        \
    if ((aMin).z > (bMax).z) return 0;        \
    if ((bMin).z > (aMax).z) return 0

int groupInBounds(const CollisionGroup *group, const CollisionBody *body, const Vec4 *min, const Vec4 *max)
{
    CHECK_BOUNDS(group->min, group->max, *min, *max);
    return 1;
}

int leftInBounds()
{
    CollisionWork *work = (CollisionWork *)spriteBuffer;
    CHECK_BOUNDS(work->leftMin, work->leftMax, work->min, work->max);
    return 1;
}

int rightInBounds()
{
    CollisionWork *work = (CollisionWork *)spriteBuffer;
    CHECK_BOUNDS(work->rightMin, work->rightMax, work->min, work->max);
    return 1;
}

int groupOnLine(const CollisionGroup *group, const Vec4 *origin, CollisionWork *work, int option)
{
    CHECK_BOUNDS(group->min, group->max, work->min, work->max);
    subtractPosition(&work->temp, &group->sphere, origin);
    offsetAlong(&work->temp, origin, &work->direction, dotXYZ(&work->direction, &work->temp));
    if (distanceXYZ(&work->temp, &group->sphere) > group->sphere.w)
        return 0;
    return 1;
}

#define SWEPT_AXIS(axis)                                                      \
    if (body->position.axis > end.axis) {                                     \
        work->min.axis = end.axis - body->radius;                             \
        work->max.axis = body->position.axis + body->radius;                  \
    } else {                                                                  \
        work->min.axis = body->position.axis - body->radius;                  \
        work->max.axis = end.axis + body->radius;                             \
    }

void sweptBounds(const CollisionBody *body, const Vec4 *delta, CollisionWork *work)
{
    Vec4 end;
    addDisplacement(&end, &body->position, delta);
    SWEPT_AXIS(x);
    SWEPT_AXIS(y);
    SWEPT_AXIS(z);
}
