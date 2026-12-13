#include "actor_movement.h"
#include "actor_walls.h"
#include "actor_wall_push.h"
#include "ledge.h"
#include "stage_collision.h"
#include "terrain.h"

int unsafeFooting(const Vec4 *point)
{
    struct {
        float maxY, minY;
        Vec4 corner[4];
    } s;
    if (!terrainQuad(point, s.corner))
        return 0;
    s.minY = s.maxY = s.corner[0].y;
    if (s.minY > s.corner[1].y)
        s.minY = s.corner[1].y;
    else if (s.corner[1].y > s.maxY)
        s.maxY = s.corner[1].y;
    if (s.minY > s.corner[2].y)
        s.minY = s.corner[2].y;
    else if (s.corner[2].y > s.maxY)
        s.maxY = s.corner[2].y;
    if (s.minY > s.corner[3].y)
        s.minY = s.corner[3].y;
    else if (s.corner[3].y > s.maxY)
        s.maxY = s.corner[3].y;
    if (-120.0f > point->y - s.minY)
        return 1;
    if (-60.0f > s.minY - s.maxY && s.minY - point->y > -60.0f)
        return 1;
    return 0;
}

int resolveCarefulStep(Actor *actor)
{
    struct {
        float minZ, overlap;
        int corrections;
        Vec4 delta, normal;
        int count;
        float push, maxX, distance, minX;
        CollisionResult hit;
        StageHit hits[16];
        int reserved, i;
        float maxZ;
        int result;
    } s;
    s.corrections = 0;
    s.result = 0;
    copyVector(&actor->position, &actor->previousPosition);
    addVectorInPlace(&actor->position, &actor->movement);
    actor->position.y -= 60;
    pushFromTerrain(actor, (TerrainWallWork *)spriteBuffer);
    START_AXIS(x, minX, maxX)
    START_AXIS(z, minZ, maxZ)
    copyVector(&actor->position, &actor->previousPosition);
    actor->position.y -= 60;
    s.delta.x = FLOAT_COMPONENT(actor->movement.x);
    s.delta.z = FLOAT_COMPONENT(actor->movement.z);
    s.delta.y = s.delta.w = 0;
    s.distance = squareRoot(s.delta.x * s.delta.x + s.delta.z * s.delta.z) + actor->radius;
    normalizeIntoXYZ(&s.delta, &s.delta);
    scaleXYZInPlace(&s.delta, s.distance);
    if (collectStageHits(actor, &s.delta, &s.hit, 0x840000, 0, s.hits, 16, &s.count)) {
        if (s.hit.count) {
            s.overlap = actor->radius - s.hit.distance;
            faceNormal(&s.normal, &s.hit.face);
            PUSH_NORMAL(x, minX, maxX);
            PUSH_NORMAL(z, minZ, maxZ);
            addPosition(&actor->contactNormal, &s.normal);
            ++s.corrections;
        }
        for (s.i = 0; s.i < s.count; ++s.i) {
            StageHit *contact = &s.hits[s.i];
            if (actor->radius > contact->distance) {
                s.overlap = actor->radius - contact->distance;
                getTriangleFace(&s.hit.normalFace, contact->triangle);
                faceNormal(&s.normal, &s.hit.normalFace);
                PUSH_NORMAL(x, minX, maxX);
                PUSH_NORMAL(z, minZ, maxZ);
                s.result = WallX | WallZ;
                addPosition(&actor->contactNormal, &s.normal);
                ++s.corrections;
            }
        }
    }
    if (s.corrections) {
        RESOLVE_AXIS(x, minX, maxX);
        RESOLVE_AXIS(z, minZ, maxZ);
        s.result |= WallX | WallZ;
    }

    // Reject the unsupported component independently on each axis.
    s.delta.x = 0;
    s.delta.y = 150;
    s.delta.z = 0;
    if (actor->movement.x != 0) {
        actor->position.x = actor->previousPosition.x + actor->movement.x + (actor->movement.x > 0 ? 10 : -10);
        actor->position.y = actor->previousPosition.y - 90;
        if (!traceActorSurface(actor, &s.delta, &s.hit, 0x20000, 0) && unsafeFooting(&actor->position)) {
            actor->movement.x = 0;
            s.result |= WallX;
        }
    }
    if (actor->movement.z != 0) {
        actor->position.x = actor->previousPosition.x;
        actor->position.y = actor->previousPosition.y - 90;
        actor->position.z = actor->previousPosition.z + actor->movement.z + (actor->movement.z > 0 ? 10 : -10);
        if (!traceActorSurface(actor, &s.delta, &s.hit, 0x20000, 0) && unsafeFooting(&actor->position)) {
            actor->movement.z = 0;
            s.result |= WallZ;
        }
    }
    return s.result;
}

int moveOnCeiling(Actor *actor)
{
    struct {
        float minZ, overlap;
        int corrections;
        Vec4 delta, normal;
        int count;
        float push, maxX, distance, minX;
        CollisionResult hit;
        StageHit hits[16];
        int i;
        float maxZ;
        Vec4 requested;
        TerrainWallWork *terrain;
        int result;
    } s;
    s.corrections = 0;
    s.result = 0;
    s.minX = s.minZ = s.maxX = s.maxZ = 0;
    copyVector(&actor->position, &actor->previousPosition);
    actor->position.x += actor->movement.x;
    actor->position.z += actor->movement.z;
    actor->position.y -= absoluteValue(actor->height) - 15;
    copyVector(&s.requested, &actor->movement);
    s.terrain = (TerrainWallWork *)spriteBuffer;
    s.result = pushFromTerrain(actor, s.terrain) & ~OpposingWalls;
    if (s.result) {
        if (s.minX > s.terrain->minX)
            s.minX = FLOAT_COMPONENT(s.terrain->minX);
        if (s.terrain->maxX > s.maxX)
            s.maxX = FLOAT_COMPONENT(s.terrain->maxX);
        if (s.minZ > s.terrain->minZ)
            s.minZ = FLOAT_COMPONENT(s.terrain->minZ);
        if (s.terrain->maxZ > s.maxZ)
            s.maxZ = FLOAT_COMPONENT(s.terrain->maxZ);
        ++s.corrections;
    }
    copyVector(&actor->movement, &s.requested);
    s.delta.x = FLOAT_COMPONENT(actor->movement.x);
    s.delta.z = FLOAT_COMPONENT(actor->movement.z);
    s.delta.y = s.delta.w = 0;
    s.distance = squareRoot(s.delta.x * s.delta.x + s.delta.z * s.delta.z) + actor->radius;
    normalizeIntoXYZ(&s.delta, &s.delta);
    scaleXYZInPlace(&s.delta, s.distance);
    copyVector(&actor->position, &actor->previousPosition);
    actor->position.y -= absoluteValue(actor->height) - 15;
    if (collectStageHits(actor, &s.delta, &s.hit, 0x840000, 0, s.hits, 16, &s.count)) {
        if (s.hit.count) {
            s.overlap = actor->radius - s.hit.distance;
            faceNormal(&s.normal, &s.hit.face);
            if (0.4f > s.normal.y) {
                PUSH_NORMAL(x, minX, maxX);
                PUSH_NORMAL(z, minZ, maxZ);
                ++s.corrections;
            }
        }
        for (s.i = 0; s.i < s.count; ++s.i) {
            StageHit *contact = &s.hits[s.i];
            getTriangleFace(&s.hit.normalFace, contact->triangle);
            faceNormal(&s.normal, &s.hit.normalFace);
            if (0.4f > s.normal.y && actor->radius > contact->distance) {
                s.overlap = actor->radius - contact->distance;
                PUSH_NORMAL(x, minX, maxX);
                PUSH_NORMAL(z, minZ, maxZ);
                s.result = WallX | WallZ;
                ++s.corrections;
            }
        }
    }
    if (s.corrections) {
        if (0.0f > s.minX && s.maxX > 0)
            actor->movement.x += (s.minX + s.maxX) * 0.5f;
        else
            actor->movement.x += s.minX + s.maxX;
        if (0.0f > s.minZ && s.maxZ > 0) {
            actor->movement.z += (s.minZ + s.maxZ) * 0.5f;
            s.result |= OpposingWalls;
        } else
            actor->movement.z += s.minZ + s.maxZ;
    }

    // Probe 50 units beyond each proposed component. The final probe
    // updates the height at the actual destination after clipping.
    s.delta.x = 0;
    s.delta.y = -(absoluteValue(actor->height) - 15) * 2;
    s.delta.z = 0;
    if (actor->movement.x != 0) {
        actor->position.x = actor->previousPosition.x + actor->movement.x + (actor->movement.x > 0 ? 50 : -50);
        actor->position.y = actor->previousPosition.y - 15;
        if (!traceActorSurface(actor, &s.delta, &s.hit, 0x840000, 0)) {
            actor->movement.x = 0;
            s.result |= WallX;
        }
    }
    if (actor->movement.z != 0) {
        actor->position.x = actor->previousPosition.x;
        actor->position.y = actor->previousPosition.y - 15;
        actor->position.z = actor->previousPosition.z + actor->movement.z + (actor->movement.z > 0 ? 50 : -50);
        if (!traceActorSurface(actor, &s.delta, &s.hit, 0x840000, 0)) {
            actor->movement.z = 0;
            s.result |= WallZ;
        }
    }
    actor->position.x = actor->previousPosition.x + actor->movement.x;
    actor->position.y = actor->previousPosition.y - 15;
    actor->position.z = actor->previousPosition.z + actor->movement.z;
    if (traceActorSurface(actor, &s.delta, &s.hit, 0x840000, 0))
        actor->lighting.position.y = s.hit.point.y;
    return s.result;
}
