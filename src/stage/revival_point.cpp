#include "revival.h"
#include "actor_animation.h"
#include "actor_walls.h"
#include "stage_collision.h"
#include "terrain.h"
#include "wall_cling.h"

// Keep both extremes on each horizontal axis. Opposing pushes leave
// no room for the player even if their sum is zero.
#define RECORD_PUSH(low, high)                       \
    if (s.low > s.offset)                            \
        s.low = FLOAT_COMPONENT(s.offset);            \
    else if (s.offset > s.high)                      \
        s.high = FLOAT_COMPONENT(s.offset)

int tryRevivalPoint(Actor *actor, float distance)
{
    struct {
        float height;
        unsigned char padding[3], material;
        StageHit *contact;
        float overlap;
        Vec4 normal;
        int count, reserved;
        Vec4 step, vertical;
        int result;
        float offset;
        CollisionResult hit;
        StageHit contacts[16];
        int i;
        union {
            Vec4 limits;
            struct { float minX, maxX, minZ, maxZ; };
        };
        ActorRevival *search;
    } s;
    s.search = &actor->revival;
    s.reserved = 0;
    zeroVector(&s.limits);
    actor->radius = actor->type->radius;
    copyVector(&actor->position, &s.search->center);
    s.step.x = sine(s.search->angle) * distance;
    s.step.z = cosine(s.search->angle) * distance;
    s.step.y = s.step.w = 0.0f;
    addVectorInPlace(&actor->position, &s.step);
    actor->position.y -= 120.0f;
    s.vertical.x = s.vertical.z = s.vertical.w = 0.0f;
    s.vertical.y = 240.0f;
    s.search->destination.y = s.search->center.y;
    // The Xbox reads result even when the contact query misses. All
    // four limits are zero on that path, so it cannot reject a point.
#ifndef _MSC_VER
    s.result = 0;
#endif
    if (collectStageHits(actor, &s.vertical, &s.hit, 0x860080, 0, s.contacts, 16, &s.count)) {
        if (s.hit.count) {
            if (s.hit.face.flags & 0x840080)
                return 0;
            s.search->destination.y = FLOAT_COMPONENT(s.hit.point.y);
        }
        s.result = 0;
        for (s.i = 0; s.i < s.count; ++s.i) {
            s.contact = &s.contacts[s.i];
            if (actor->type->radius > s.contact->distance) {
                getTriangleFace(&s.hit.normalFace, s.contact->triangle);
                if (s.hit.normalFace.flags & 0x840000) {
                    s.overlap = actor->type->radius - s.contact->distance;
                    faceNormal(&s.normal, &s.hit.normalFace);
                    s.offset = s.normal.x * s.overlap;
                    RECORD_PUSH(minX, maxX);
                    s.offset = s.normal.z * s.overlap;
                    RECORD_PUSH(minZ, maxZ);
                    ++s.result;
                }
            }
        }
    }
    if (s.result) {
        if ((s.minX != 0 && s.maxX != 0) || (s.minZ != 0 && s.maxZ != 0))
            return 0;
    }
    s.height = terrainContactHeight(&actor->position, &s.normal, &s.result, &s.material);
    if (120.0f > absoluteValue(s.search->center.y - s.height)) {
        if (s.search->destination.y > s.height)
            s.search->destination.y = FLOAT_COMPONENT(s.height);
    } else
        return 0;
    zeroVector(&actor->movement);
    s.result = pushFromTerrain(actor, (TerrainWallWork *)spriteBuffer);
    if (s.result && (s.result & OpposingWalls))
        return 0;

    // Probe the corrected route from the search center, then check
    // the opposite diagonal from the player's current position.
    copyVector(&actor->position, &s.search->center);
    actor->position.y -= 60.0f;
    s.step.x += s.minX + s.maxX + actor->movement.x;
    s.step.z += s.minZ + s.maxZ + actor->movement.z;
    s.step.y = s.search->destination.y - 180.0f - actor->position.y;
    s.search->destination.x = actor->position.x + s.step.x;
    s.search->destination.z = actor->position.z + s.step.z;
    if (traceStageLine(actor, &s.step, &s.hit, 0x860000, 0) && s.hit.count)
        return 0;
    s.offset = length(&s.step);
    normalizedVector(&s.limits, &s.step);
    if (findTerrainWall(actor, &s.limits, &s.vertical, &s.normal, s.offset))
        return 0;
    copyVector(&actor->position, &actor->stagePosition);
    actor->position.y -= 180.0f;
    s.step.y = s.search->destination.y - 60.0f - actor->position.y;
    s.step.x = s.search->destination.x - actor->position.x;
    s.step.z = s.search->destination.z - actor->position.z;
    s.result = 1;
    if (traceStageLine(actor, &s.step, &s.hit, 0x860000, 0) && s.hit.count)
        s.result = 0;
    copyVector(&actor->position, &s.search->center);
    return s.result;
}
