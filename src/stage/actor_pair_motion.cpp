#include "actor_movement.h"
#include "actor_walls.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "stealth.h"
#include "terrain.h"

int clipPairPath(Actor *actor, Vec4 *point, const Vec4 *delta)
{
    struct {
        float distance, travel, rise, cells;
        int count;
        float minY;
        int i;
        float limit;
        Vec4 corner[4];
        int reserved, found;
    } s;
    float highY;
    Vec4 increment;
    s.travel = 0;
    s.found = 0;
    normalizedVector(&increment, delta);
    scaleXYZInPlace(&increment, heightMapSpacing);
    s.distance = squareRoot(delta->x * delta->x + delta->z * delta->z);
    s.cells = s.distance / heightMapSpacing;
    s.count = truncateFloat(s.cells);
    s.rise = -heightMapSpacing * -1.72f;
    s.limit = s.rise > 60 ? -s.rise : -60.0f;
    copyVector(point, &actor->position);
    for (s.i = 0; s.i <= s.count; ++s.i) {
        if (terrainQuad(point, s.corner)) {
            s.minY = highY = s.corner[0].y;
            if (s.minY > s.corner[1].y)
                s.minY = s.corner[1].y;
            else if (s.corner[1].y > highY)
                highY = s.corner[1].y;
            if (s.minY > s.corner[2].y)
                s.minY = s.corner[2].y;
            else if (s.corner[2].y > highY)
                highY = s.corner[2].y;
            if (s.minY > s.corner[3].y)
                s.minY = s.corner[3].y;
            else if (s.corner[3].y > highY)
                highY = s.corner[3].y;
            if (point->y >= s.minY && s.limit > s.minY - highY) {
                subtractInPlace(point, &increment);
                s.found = 1;
                break;
            }
        }
        addVectorInPlace(point, &increment);
        s.travel += heightMapSpacing;
    }
    return s.found;
}

union PairPush {
    Vec4 extremes;
    struct { float minX, maxX, minZ, maxZ; };
};

#define RECORD_PUSH(bounds, low, high, value)   \
    if (s.bounds.low > value)                   \
        s.bounds.low = FLOAT_COMPONENT(value);  \
    else if (value > s.bounds.high)             \
        s.bounds.high = FLOAT_COMPONENT(value)

#define RECORD_FACE(bounds)                   \
    s.push = s.normal.x * s.overlap;          \
    RECORD_PUSH(bounds, minX, maxX, s.push);  \
    s.push = s.normal.z * s.overlap;          \
    RECORD_PUSH(bounds, minZ, maxZ, s.push);  \
    ++s.corrections

#define CHECK_PAIR_TERRAIN(bounds)                             \
    s.terrain = (TerrainWallWork *)spriteBuffer;               \
    if (pushFromTerrain(actor, s.terrain) & ~OpposingWalls) {  \
        if (s.bounds.minX > s.terrain->minX)                   \
            s.bounds.minX = FLOAT_COMPONENT(s.terrain->minX);  \
        if (s.terrain->maxX > s.bounds.maxX)                   \
            s.bounds.maxX = FLOAT_COMPONENT(s.terrain->maxX);  \
        if (s.bounds.minZ > s.terrain->minZ)                   \
            s.bounds.minZ = FLOAT_COMPONENT(s.terrain->minZ);  \
        if (s.terrain->maxZ > s.bounds.maxZ)                   \
            s.bounds.maxZ = FLOAT_COMPONENT(s.terrain->maxZ);  \
        ++s.corrections;                                       \
    }

#define PAIR_OFFSET(bounds)                                 \
    if (s.bounds.minX != 0 && s.bounds.maxX != 0)           \
        s.shiftX = (s.bounds.minX + s.bounds.maxX) * 0.5f;  \
    else                                                    \
        s.shiftX = s.bounds.minX + s.bounds.maxX;           \
    if (s.bounds.minZ != 0 && s.bounds.maxZ != 0)           \
        s.shiftZ = (s.bounds.minZ + s.bounds.maxZ) * 0.5f;  \
    else                                                    \
        s.shiftZ = s.bounds.minZ + s.bounds.maxZ

#define SHIFT_PAIR()                             \
    actor->lighting.position.x += s.shiftX;      \
    actor->stagePosition.x += s.shiftX;          \
    actor->lighting.position.z += s.shiftZ;      \
    actor->stagePosition.z += s.shiftZ;          \
    s.partner->lighting.position.x += s.shiftX;  \
    s.partner->stagePosition.x += s.shiftX;      \
    s.partner->lighting.position.z += s.shiftZ;  \
    s.partner->stagePosition.z += s.shiftZ

void resolvePairMotion(Actor *actor)
{
    struct {
        Vec4 end;
        float modelX, modelZ, stageX, stageZ;
        int separate;
        Vec4 delta, normal;
        int count;
        StageHit *contact;
        union { float shiftZ, depth, overlap; };
        union { float distance, separation; };
        float height, partnerRadius;
        Vec4 point;
        float radius;
        CollisionResult hit;
        StageHit hits[16];
        int reserved;
        PairPush combined;
        int i;
        union { float shiftX, width, radiusScale, push; };
        PairPush first;
        Actor *partner;
        TerrainWallWork *terrain;
        int corrections;
    } s;
    s.corrections = 0;
    s.partner = actor->partner;
    s.modelX = FLOAT_COMPONENT(s.partner->lighting.position.x);
    s.modelZ = FLOAT_COMPONENT(s.partner->lighting.position.z);
    s.stageX = FLOAT_COMPONENT(s.partner->stagePosition.x);
    s.stageZ = FLOAT_COMPONENT(s.partner->stagePosition.z);
    s.height = actor->lighting.position.y - 60;
    addVectorInPlace(&actor->stagePosition, &actor->movement);
    addVectorInPlace(&actor->lighting.position, &actor->movement);
    copyVector(&actor->position, &actor->previousPosition);
    actor->position.y = s.height;

    // The first pass uses the moving model's bounds alone.
    s.width = absoluteValue(actor->lighting.worldMin.x - actor->lighting.worldMax.x);
    s.depth = absoluteValue(actor->lighting.worldMin.z - actor->lighting.worldMax.z);
    actor->radius = s.width > s.depth ? s.width : s.depth;
    actor->radius *= 0.5f;
    actor->movement.x = actor->stagePosition.x - actor->position.x;
    actor->movement.z = actor->stagePosition.z - actor->position.z;
    actor->movement.y = actor->movement.w = 0;
    s.radiusScale = actor->changeFlags & 16 ? 1.0f : 0.5f;
    actor->changeFlags &= ~16;
    if (actor->movement.x == 0 && actor->movement.z == 0) {
        zeroVector(&s.normal);
        s.normal.x = 1;
        s.distance = actor->radius * s.radiusScale;
    } else {
        normalizedVector(&s.normal, &actor->movement);
        s.distance = squareRoot(actor->movement.x * actor->movement.x + actor->movement.z * actor->movement.z)
                   + s.radiusScale * actor->radius;
    }
    scaleXYZ(&s.delta, &s.normal, s.distance);
    zeroVector(&s.first.extremes);
    if (collectStageHits(actor, &s.delta, &s.hit, 0x840000, 0, s.hits, 16, &s.count)) {
        if (s.hit.count) {
            normalizedVector(&s.normal, &s.delta);
            scaleXYZInPlace(&s.normal, -1);
            s.overlap = s.distance - s.hit.distance;
            RECORD_FACE(first);
        }
        addVector(&s.end, &actor->position, &s.delta);
        s.end.x += s.first.minX + s.first.maxX;
        s.end.z += s.first.minZ + s.first.maxZ;
        for (s.i = 0; s.i < s.count; ++s.i) {
            s.contact = &s.hits[s.i];
            if (s.distance > s.contact->distance) {
                getTriangleFace(&s.hit.normalFace, s.contact->triangle);
                faceNormal(&s.normal, &s.hit.normalFace);
                s.overlap = distanceXYZ(&s.contact->point, &s.end);
                if (actor->radius > s.overlap) {
                    s.overlap = actor->radius - s.overlap;
                    RECORD_FACE(first);
                }
            }
        }
    }
    if (actor->movement.x != 0 && actor->movement.z != 0) {
        normalizedVector(&s.normal, &actor->movement);
        scaleXYZInPlace(&s.normal, 20);
        copyVector(&s.delta, &actor->movement);
        addVectorInPlace(&s.delta, &s.normal);
        if (clipPairPath(actor, &s.point, &s.delta)) {
            addVectorInPlace(&actor->position, &s.delta);
            subtractInPlace(&s.point, &actor->position);
            RECORD_PUSH(first, minX, maxX, s.point.x);
            RECORD_PUSH(first, minZ, maxZ, s.point.z);
            actor->position.x += s.point.x;
            actor->position.z += s.point.z;
            ++s.corrections;
        }
    }
    zeroVector(&actor->movement);
    CHECK_PAIR_TERRAIN(first)
    if (s.corrections) {
        PAIR_OFFSET(first);
        SHIFT_PAIR();
    }

    // The second pass sweeps the midpoint with a radius spanning both models.
    s.separation = distanceXZ(&s.partner->stagePosition, &actor->stagePosition);
    s.radius = FLOAT_COMPONENT(actor->radius);
    s.width = absoluteValue(s.partner->lighting.worldMin.x - s.partner->lighting.worldMax.x);
    s.depth = absoluteValue(s.partner->lighting.worldMin.z - s.partner->lighting.worldMax.z);
    s.partnerRadius = FLOAT_COMPONENT(s.partner->radius);
    s.partner->radius = s.width > s.depth ? s.width : s.depth;
    s.partner->radius *= 0.5f;
    actor->radius = (s.separation + actor->radius + s.partner->radius) * 0.5f;
    s.point.x = (actor->stagePosition.x + s.partner->stagePosition.x) * 0.5f;
    s.point.z = (actor->stagePosition.z + s.partner->stagePosition.z) * 0.5f;
    s.point.y = FLOAT_COMPONENT(s.height);
    actor->position.x = (actor->previousPosition.x + s.partner->previousPosition.x) * 0.5f;
    actor->position.z = (actor->previousPosition.z + s.partner->previousPosition.z) * 0.5f;
    actor->position.y = s.height;
    s.delta.x = s.point.x - actor->position.x;
    s.delta.z = s.point.z - actor->position.z;
    s.delta.y = s.delta.w = 1;
    if (s.delta.x == 0 && s.delta.z == 0) {
        zeroVector(&s.normal);
        s.normal.x = 1;
    } else {
        normalizedVector(&s.normal, &s.delta);
    }
    scaleXYZInPlace(&s.normal, actor->radius);
    addVectorInPlace(&s.delta, &s.normal);
    s.corrections = 0;
    zeroVector(&s.combined.extremes);
    if (collectStageHits(actor, &s.delta, &s.hit, 0x840000, 0, s.hits, 16, &s.count)) {
        if (s.hit.count) {
            faceNormal(&s.normal, &s.hit.face);
            s.overlap = s.separation - s.hit.distance;
            RECORD_FACE(combined);
        }
        for (s.i = 0; s.i < s.count; ++s.i) {
            s.contact = &s.hits[s.i];
            if (actor->radius > s.contact->distance) {
                getTriangleFace(&s.hit.normalFace, s.contact->triangle);
                faceNormal(&s.normal, &s.hit.normalFace);
                s.overlap = actor->radius - s.contact->distance;
                RECORD_FACE(combined);
            }
        }
    }
    zeroVector(&actor->movement);
    copyVector(&actor->position, &s.point);
    CHECK_PAIR_TERRAIN(combined)
    if (s.corrections) {
        PAIR_OFFSET(combined);
        if (actor->radius > s.partner->radius)
            actor->radius = s.partner->radius;
        actor->radius *= 0.5f;
        s.separate = 0;
        if (s.combined.minX != 0 && s.combined.maxX != 0 &&
            (-s.combined.minX + s.combined.maxX) * 0.5f > actor->radius)
            s.separate = 1;
        if (s.combined.minZ != 0 && s.combined.maxZ != 0 &&
            (-s.combined.minZ + s.combined.maxZ) * 0.5f > actor->radius)
            s.separate = 1;
        if (s.separate) {
            s.partner->lighting.position.x = s.modelX;
            s.partner->lighting.position.z = s.modelZ;
            s.partner->stagePosition.x = s.stageX;
            s.partner->stagePosition.z = s.stageZ;
            actor->cameraMode = 0;
            s.partner->cameraMode = 0;
            unpairActors(actor);
            unpairActors(s.partner);
        } else {
            if (-3.0f > s.shiftX)
                s.shiftX = -3;
            else if (s.shiftX > 3)
                s.shiftX = 3;
            if (-3.0f > s.shiftZ)
                s.shiftZ = -3;
            else if (s.shiftZ > 3)
                s.shiftZ = 3;
            SHIFT_PAIR();
        }
    }
    actor->radius = s.radius;
    s.partner->radius = s.partnerRadius;
}
