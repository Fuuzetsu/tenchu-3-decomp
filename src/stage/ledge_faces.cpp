#include "item_use.h"
#include "ledge.h"

int checkLedgeWall(Actor *actor, CollisionResult *result, short useNormal)
{
    struct {
        Vec4 *point;
        float offsetZ;
        Vec4 reach, direction;
        CollisionFace *face;
        float heading;
        LedgeGrab *grab;
        float offsetX;
        CollisionResult wall;
        int reserved, hit;
    } s;
    s.grab = &actor->ledge;
    if (useNormal) {
        s.point = &result->normalPoint;
        s.face = &result->normalFace;
    } else {
        s.point = &result->point;
        s.face = &result->face;
    }
    s.reach.x = s.point->x - actor->stagePosition.x;
    s.reach.z = s.point->z - actor->stagePosition.z;
    s.reach.y = s.reach.w = 0;
    normalizeIntoXYZ(&s.direction, &s.reach);
    s.offsetX = s.direction.x * actor->radius;
    s.offsetZ = s.direction.z * actor->radius;
    actor->position.x -= s.offsetX;
    actor->position.y = s.point->y + 25;
    actor->position.z -= s.offsetZ;
    s.reach.x += s.offsetX;
    s.reach.z += s.offsetZ;
    s.hit = traceActorSurface(actor, &s.reach, &s.wall, 0x840000, 0);
    if (s.hit & 1) {
        s.heading = headingFromOffset(-s.wall.face.normal.x, -s.wall.face.normal.z);
        if (absoluteValue(wrapAngle(actor->viewHeading - s.heading)) > 1.5707964f)
            return 0;
        s.wall.point.y = FLOAT_COMPONENT(s.point->y);
        if (ledgeBlocked(actor, &s.wall.point, s.heading))
            return 0;
        copyVector(&s.grab->position, &s.wall.point);
        s.grab->heading = FLOAT_COMPONENT(s.heading);
        s.grab->axisAligned = 0;
        return 1;
    }
    return 0;
}

#define EXTEND_HEIGHT(vertex)                                               \
    if (s.top > s.face->vertex.y)                                           \
        s.top = FLOAT_COMPONENT(s.face->vertex.y);                          \
    else if (s.face->vertex.y > s.bottom)                                   \
        s.bottom = FLOAT_COMPONENT(s.face->vertex.y)

#define EXTEND_SIDE(vertex, axis, low, high, lowY, highY)                   \
    if (s.low > s.face->vertex.axis) {                                      \
        s.low = FLOAT_COMPONENT(s.face->vertex.axis);                       \
        s.lowY = FLOAT_COMPONENT(s.face->vertex.y);                         \
    } else if (s.face->vertex.axis > s.high) {                              \
        s.high = FLOAT_COMPONENT(s.face->vertex.axis);                      \
        s.highY = FLOAT_COMPONENT(s.face->vertex.y);                        \
    }

#define EDGE_HEIGHT(axis, distance, low, high, lowY, highY, fixedY)                \
    if (0.1f > s.face->normal.axis && s.face->normal.axis > -0.1f) {               \
        if (s.high != s.low)                                                       \
            s.edge.y = (s.distance - s.low) * (s.highY - s.lowY) /                \
                       (s.high - s.low) + s.lowY;                                  \
        else                                                                       \
            s.edge.y = FLOAT_COMPONENT(s.lowY);                                    \
        s.axisAligned = 0;                                                         \
    } else {                                                                       \
        if (s.steep && s.fixedY == s.top)                                          \
            return 0;                                                              \
        s.edge.y = FLOAT_COMPONENT(s.fixedY);                                      \
        s.axisAligned = 1;                                                         \
    }

#define EDGE_AT_Z(sideZ, sideY, angle)                                              \
    if (s.sideZ >= s.lowZ && s.highZ >= s.sideZ) {                                  \
        if (s.slope != 0.0f)                                                        \
            s.x = (s.sideZ - s.intercept) / s.slope;                                \
        else                                                                        \
            s.x = FLOAT_COMPONENT(s.point->x);                                      \
        if (s.x >= s.minX && s.maxX >= s.x) {                                       \
            EDGE_HEIGHT(z, x, minX, maxX, minXY, maxXY, sideY);                     \
            s.heading = angle;                                                      \
            s.edge.x = FLOAT_COMPONENT(s.x);                                        \
            s.edge.z = FLOAT_COMPONENT(s.sideZ);                                    \
            goto checkAngle;                                                        \
        }                                                                           \
    }

#define EDGE_AT_X(sideX, sideY, angle)                                              \
    if (s.sideX >= s.lowX && s.highX >= s.sideX) {                                  \
        s.z = s.slope * s.sideX + s.intercept;                                      \
        if (s.z >= s.minZ && s.maxZ >= s.z) {                                       \
            EDGE_HEIGHT(x, z, minZ, maxZ, minZY, maxZY, sideY);                     \
            s.heading = angle;                                                      \
            s.edge.x = FLOAT_COMPONENT(s.sideX);                                    \
            s.edge.z = FLOAT_COMPONENT(s.z);                                        \
            goto checkAngle;                                                        \
        }                                                                           \
    }

int checkLedgeTriangle(Actor *actor, CollisionResult *result, short useNormal)
{
    struct {
        Vec4 *point;
        float slope, minXY;
        int steep;
        float lowZ;
        Vec4 reach;
        float reservedA, bottom, z;
        CollisionFace *face;
        float minZY, heading, lowX, reservedB, minX, highZ, maxZY;
        short axisAligned, padding;
        Vec4 saved;
        float maxX, highX, maxZ, top, minZ, reservedC, maxXY, x;
        Vec4 edge;
        float intercept;
    } s;
    float reserved;
    s.edge.x = 0;
    s.edge.y = 0;
    s.edge.z = 0;
    s.edge.w = 0;
    if (useNormal) {
        s.point = &result->normalPoint;
        s.face = &result->normalFace;
    } else {
        s.point = &result->point;
        s.face = &result->face;
    }
    s.steep = s.face->normal.y > -0.97f ? 1 : 0;
    // Four more floats are cleared here, then never consulted.
    s.reservedA = s.reservedC = reserved = s.reservedB = 0;
    s.minX = FLOAT_COMPONENT(s.face->a.x);
    s.minXY = FLOAT_COMPONENT(s.face->a.y);
    s.maxX = FLOAT_COMPONENT(s.face->a.x);
    s.maxXY = FLOAT_COMPONENT(s.face->a.y);
    s.minZ = FLOAT_COMPONENT(s.face->a.z);
    s.minZY = FLOAT_COMPONENT(s.face->a.y);
    s.maxZ = FLOAT_COMPONENT(s.face->a.z);
    s.maxZY = FLOAT_COMPONENT(s.face->a.y);
    s.top = FLOAT_COMPONENT(s.face->a.y);
    s.bottom = FLOAT_COMPONENT(s.face->a.y);
    EXTEND_HEIGHT(b);
    EXTEND_HEIGHT(c);
    EXTEND_SIDE(b, x, minX, maxX, minXY, maxXY);
    EXTEND_SIDE(b, z, minZ, maxZ, minZY, maxZY);
    EXTEND_SIDE(c, x, minX, maxX, minXY, maxXY);
    EXTEND_SIDE(c, z, minZ, maxZ, minZY, maxZY);

    // Intersect the approach line with the horizontal bounds of the face.
    s.reach.x = s.point->x - (actor->stagePosition.x + sine(actor->lighting.rotation.y) * 100);
    s.reach.z = s.point->z - (actor->stagePosition.z + cosine(actor->lighting.rotation.y) * 100);
    s.reach.y = s.reach.w = 0;
    s.slope = s.reach.x == 0.0f ? 0.0f : s.reach.z / s.reach.x;
    s.intercept = s.point->z - s.slope * s.point->x;
    normalizeXYZ(&s.reach);
    scaleXYZInPlace(&s.reach, -40);
    s.reach.x += actor->stagePosition.x;
    s.reach.z += actor->stagePosition.z;
    if (s.reach.x > s.point->x) {
        s.lowX = FLOAT_COMPONENT(s.point->x);
        s.highX = FLOAT_COMPONENT(s.reach.x);
    } else {
        s.lowX = FLOAT_COMPONENT(s.reach.x);
        s.highX = FLOAT_COMPONENT(s.point->x);
    }
    if (s.reach.z > s.point->z) {
        s.lowZ = FLOAT_COMPONENT(s.point->z);
        s.highZ = FLOAT_COMPONENT(s.reach.z);
    } else {
        s.lowZ = FLOAT_COMPONENT(s.reach.z);
        s.highZ = FLOAT_COMPONENT(s.point->z);
    }
    EDGE_AT_Z(minZ, minZY, 3.1415927f)
    else EDGE_AT_Z(maxZ, maxZY, 0.0f)
    else EDGE_AT_X(minX, minXY, -1.5707964f)
    else EDGE_AT_X(maxX, maxXY, 1.5707964f)
    return 0;

checkAngle:
    if (absoluteValue(wrapAngle(actor->viewHeading - s.heading)) > 1.5707964f)
        return 0;
    copyVector(&s.saved, &actor->position);
    if (ledgeBlocked(actor, &s.edge, s.heading)) {
        copyVector(&actor->position, &s.saved);
        return 0;
    }
    copyVector(&actor->ledge.position, &s.edge);
    actor->ledge.heading = FLOAT_COMPONENT(s.heading);
    actor->ledge.axisAligned = s.axisAligned;
    if (25.0f >= s.maxX - s.minX || 25.0f >= s.maxZ - s.minZ)
        actor->ledge.smallFace = 1;
    return 1;
}
