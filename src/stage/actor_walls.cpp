#include "actor_walls.h"
#include "stage_collision.h"

// Retain the largest displacement on each side of the actor. Opposing
// horizontal pushes are averaged. Vertical pushes are always summed.
#define START_AXIS(axis, low, high)                   \
    if (0.0f > actor->movement.axis) {                \
        s.low = FLOAT_COMPONENT(actor->movement.axis);\
        s.high = 0;                                   \
    } else {                                          \
        s.low = 0;                                    \
        s.high = FLOAT_COMPONENT(actor->movement.axis);\
    }

#define KEEP_EXTREMES(low, high)                     \
    if (s.low > s.push)                              \
        s.low = FLOAT_COMPONENT(s.push);              \
    else if (s.push > s.high)                        \
        s.high = FLOAT_COMPONENT(s.push)

#define PUSH_LINE(axis, low, high)                   \
    s.push = s.normal.axis * s.overlap;               \
    s.end.axis += s.push;                            \
    KEEP_EXTREMES(low, high)

#define PUSH_NORMAL(axis, low, high)                 \
    s.push = s.normal.axis * s.overlap;               \
    KEEP_EXTREMES(low, high)

#define RESOLVE_AXIS(axis, low, high)                \
    if (0.0f > s.low && s.high > 0.0f)               \
        actor->movement.axis = (s.low + s.high) * 0.5f;\
    else                                             \
        actor->movement.axis = s.low + s.high

int resolveGroundWalls(Actor *actor, const Vec4 *start)
{
    struct {
        StageHit *contact;
        float minZ, overlap;
        int corrections;
        Vec4 delta, normal, direction;
        int count;
        float push;
        int checkEnd;
        float maxX, distance, minX;
        CollisionResult hit;
        StageHit hits[16];
        int i;
        float maxZ;
        Vec4 end;
    } s;
    s.corrections = 0;
    s.checkEnd = 1;
    zeroVector(&actor->contactNormal);
    s.delta.y = s.delta.w = 0;
    s.delta.x = FLOAT_COMPONENT(actor->movement.x);
    s.delta.z = FLOAT_COMPONENT(actor->movement.z);
    if (actor->movement.x == 0 && actor->movement.z == 0) {
        s.distance = FLOAT_COMPONENT(actor->radius);
        s.direction.x = -sine(actor->lighting.rotation.y);
        s.direction.z = -cosine(actor->lighting.rotation.y);
        s.direction.y = s.direction.w = 0;
        s.checkEnd = 0;
    } else {
        s.distance = squareRoot(s.delta.x * s.delta.x + s.delta.z * s.delta.z);
        s.checkEnd = 4.0f > s.distance ? 0 : 1;
        s.distance += actor->radius;
        normalizedVector(&s.direction, &s.delta);
    }
    scaleXYZ(&s.delta, &s.direction, s.distance);
    START_AXIS(x, minX, maxX)
    START_AXIS(z, minZ, maxZ)
    copyVector(&actor->position, start);
    if (actor->animation == 60)
        actor->position.y = actor->lighting.position.y - 60;
    else
        actor->position.y -= 60.0f + actor->movement.y;
    actor->position.w = 1;

    if (collectStageHits(actor, &s.delta, &s.hit, 0x840000, 0, s.hits, 16, &s.count)) {
        addVector(&s.end, &actor->position, &actor->movement);
        if (s.hit.count) {
            s.overlap = s.distance - s.hit.distance;
            if (s.hit.face.flags & 32)
                actor->combatFlags |= 0x1000;
            faceNormal(&s.normal, &s.hit.face);
            addPosition(&actor->contactNormal, &s.normal);
            PUSH_LINE(x, minX, maxX);
            PUSH_LINE(z, minZ, maxZ);
            ++s.corrections;
        }
        for (s.i = 0; s.i < s.count; ++s.i) {
            s.contact = &s.hits[s.i];
            if (actor->radius > s.contact->distance) {
                s.overlap = actor->radius - s.contact->distance;
            } else {
                if (!s.checkEnd)
                    continue;
                s.overlap = distanceXYZ(&s.contact->point, &s.end);
                if (s.overlap >= actor->radius)
                    continue;
                s.overlap = actor->radius - s.overlap;
            }
            getTriangleFace(&s.hit.normalFace, s.contact->triangle);
            if (s.hit.normalFace.flags & 32)
                actor->combatFlags |= 0x1000;
            faceNormal(&s.normal, &s.hit.normalFace);
            if (0.9f > absoluteValue(s.normal.y)) {
                PUSH_NORMAL(x, minX, maxX);
                PUSH_NORMAL(z, minZ, maxZ);
                addPosition(&actor->contactNormal, &s.normal);
                ++s.corrections;
            }
        }
    }
    if (s.corrections) {
        RESOLVE_AXIS(x, minX, maxX);
        RESOLVE_AXIS(z, minZ, maxZ);
        return WallX | WallZ;
    }
    return 0;
}

#define CHECK_LINE_OVERLAP()                                         \
    if (actor->radius > s.hit.distance) {                            \
        s.overlap = actor->radius - s.hit.distance;                    \
        s.touching = 1;                                              \
    } else {                                                         \
        s.overlap = distanceXYZ(&s.hit.point, &s.end);                \
        if (s.overlap >= actor->radius) {                            \
            s.touching = 0;                                          \
        } else {                                                     \
            s.overlap = actor->radius - s.overlap;                    \
            s.touching = 1;                                          \
        }                                                            \
    }

#define CHECK_NORMAL_OVERLAP(contact)                                \
    if (actor->radius > s.contact->distance) {                       \
        s.overlap = actor->radius - s.contact->distance;              \
    } else {                                                         \
        s.overlap = distanceXYZ(&s.contact->point, &s.end);            \
        if (s.overlap >= actor->radius)                              \
            continue;                                                \
        s.overlap = actor->radius - s.overlap;                        \
    }                                                                \
    getTriangleFace(&s.hit.normalFace, s.contact->triangle)

#define CHECK_WALL_FLAGS(faceType)                                   \
    if (s.hit.faceType.flags & 32)                                   \
        actor->combatFlags |= 0x1000;                                \
    if (s.hit.faceType.flags & 0x8000)                               \
        actor->changeFlags |= 2

int resolveAirWalls(Actor *actor, const Vec4 *start)
{
    struct {
        int result;
        StageHit *lower, *upper;
        float minZ, overlap, maxY;
        int corrections;
        Vec4 delta, normal, direction;
        int count;
        float push, maxX;
        int ceilings;
        float distance, minX, margin;
        CollisionResult hit;
        float unused, reach;
        StageHit hits[16];
        int walls;
        float minY;
        int i;
        float maxZ;
        Vec4 end;
        int touching;
        float reserved;
    } s;
    s.touching = 0;
    s.reserved = 0;
    s.corrections = 0;
    s.walls = 0;
    s.ceilings = 0;
    zeroVector(&actor->contactNormal);
    actor->ceilingHeight = actor->lighting.worldMin.y;
    s.delta.y = s.delta.w = 0;
    s.delta.x = FLOAT_COMPONENT(actor->movement.x);
    s.delta.z = FLOAT_COMPONENT(actor->movement.z);
    if (actor->movement.x == 0 && actor->movement.z == 0) {
        s.distance = FLOAT_COMPONENT(actor->radius);
        if (s.distance > absoluteValue(actor->movement.y))
            s.distance = absoluteValue(actor->movement.y);
        s.direction.x = -sine(actor->lighting.rotation.y);
        s.direction.z = -cosine(actor->lighting.rotation.y);
        s.direction.y = s.direction.w = 0;
    } else {
        s.distance = squareRoot(s.delta.x * s.delta.x + s.delta.z * s.delta.z);
        if (s.distance > absoluteValue(actor->movement.y))
            s.distance = absoluteValue(actor->movement.y);
        s.distance += actor->radius;
        normalizeIntoXYZ(&s.direction, &s.delta);
    }
    START_AXIS(x, minX, maxX)
    START_AXIS(y, minY, maxY)
    START_AXIS(z, minZ, maxZ)
    scaleXYZ(&s.delta, &s.direction, s.distance);
    copyVector(&actor->position, start);
    s.margin = actor->stateFlags & 32 ? 30.0f : 10.0f;
    actor->position.y += -absoluteValue(actor->height) + actor->radius - s.margin;
    scaleXYZ(&s.delta, &s.direction, s.distance);
    s.delta.y = -20;
    if (collectStageHitsStrict(actor, &s.delta, &s.hit, 0x840000, 0, s.hits, 16, &s.count)) {
        addVector(&s.end, &actor->position, &actor->movement);
        if (s.hit.count) {
            CHECK_LINE_OVERLAP()
            if (s.touching) {
                faceNormal(&s.normal, &s.hit.face);
                CHECK_WALL_FLAGS(face);
                if (s.normal.y > 0.7f) {
                    actor->ceilingHeight = s.hit.point.y;
                    actor->changeFlags |= 1;
                    ++s.ceilings;
                } else {
                    addPosition(&actor->contactNormal, &s.normal);
                    ++s.walls;
                }
                // This pass always goes back to the line distance.
                s.overlap = actor->radius - s.hit.distance;
                PUSH_LINE(x, minX, maxX);
                PUSH_LINE(y, minY, maxY);
                PUSH_LINE(z, minZ, maxZ);
                ++s.corrections;
            }
        }
        for (s.i = 0; s.i < s.count; ++s.i) {
            s.upper = &s.hits[s.i];
            CHECK_NORMAL_OVERLAP(upper);
            CHECK_WALL_FLAGS(normalFace);
            faceNormal(&s.normal, &s.hit.normalFace);
            if (s.normal.y > 0.7f) {
                actor->ceilingHeight = s.upper->point.y;
                actor->changeFlags |= 1;
                ++s.ceilings;
            } else {
                addPosition(&actor->contactNormal, &s.normal);
                ++s.walls;
            }
            PUSH_NORMAL(x, minX, maxX);
            PUSH_NORMAL(y, minY, maxY);
            PUSH_NORMAL(z, minZ, maxZ);
            ++s.corrections;
        }
    }

    // The lower probe also considers walkable faces.
    copyVector(&actor->position, start);
    s.reach = actor->radius > 60 ? actor->radius : 60.0f;
    actor->position.y -= s.reach;
    s.delta.x = s.delta.z = 0;
    s.delta.y = s.reach + actor->movement.y;
    if (s.distance > s.delta.y)
        s.delta.y = FLOAT_COMPONENT(s.distance);
    if (collectStageHitsStrict(actor, &s.delta, &s.hit, 0x860000, 0, s.hits, 16, &s.count)) {
        addVector(&s.end, &actor->position, &actor->movement);
        if (s.hit.count) {
            if (s.hit.face.flags & 32)
                actor->combatFlags |= 0x1000;
            CHECK_LINE_OVERLAP()
            if (s.touching) {
                CHECK_WALL_FLAGS(face);
                faceNormal(&s.normal, &s.hit.face);
                PUSH_LINE(x, minX, maxX);
                PUSH_LINE(y, minY, maxY);
                PUSH_LINE(z, minZ, maxZ);
                addPosition(&actor->contactNormal, &s.normal);
                ++s.corrections;
            }
        }
        for (s.i = 0; s.i < s.count; ++s.i) {
            s.lower = &s.hits[s.i];
            CHECK_NORMAL_OVERLAP(lower);
            CHECK_WALL_FLAGS(normalFace);
            faceNormal(&s.normal, &s.hit.normalFace);
            addPosition(&actor->contactNormal, &s.normal);
            if (s.hit.normalFace.flags & 0x840000)
                ++s.walls;
            PUSH_NORMAL(x, minX, maxX);
            PUSH_NORMAL(y, minY, maxY);
            PUSH_NORMAL(z, minZ, maxZ);
            // Lower normal contacts contribute twice to the accumulated normal.
            addPosition(&actor->contactNormal, &s.normal);
            ++s.corrections;
        }
    }
    if (s.corrections) {
        s.result = AirContact;
        if (s.walls)
            s.result |= WallX | WallZ;
        if (s.ceilings)
            s.result |= HitCeiling;
        RESOLVE_AXIS(x, minX, maxX);
        RESOLVE_AXIS(z, minZ, maxZ);
        actor->movement.y = s.minY + s.maxY;
        return s.result;
    }
    return 0;
}
