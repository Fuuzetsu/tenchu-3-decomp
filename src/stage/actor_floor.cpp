#include "actor_terrain.h"
#include "stage_collision.h"
#include "terrain.h"

int clearActorFloor(Actor *actor, float distance)
{
    struct {
        Vec4 delta, normal;
        int count;
        float correction;
        CollisionResult result;
        StageHit hits[16];
        int reserved, i;
    } s;
    float ground;
    s.correction = 0;
    s.count = 0;
    jointPosition(&actor->position, &actor->lighting, 1);
    distance = absoluteValue(distance);
    s.delta.x = s.delta.z = s.delta.w = 0;
    s.delta.y = distance;
    if (collectStageHitsStrict(actor, &s.delta, &s.result, 0x860000, 0, s.hits, 16, &s.count)) {
        if (s.result.count && distance > s.result.distance)
            s.correction = s.result.distance - distance;
        for (s.i = 0; s.i < s.count; ++s.i) {
            StageHit *hit = &s.hits[s.i];
            if (distance > hit->distance) {
                getTriangleFace(&s.result.normalFace, hit->triangle);
                faceNormal(&s.normal, &s.result.normalFace);
                hit->distance = (distance - hit->distance) * s.normal.y;
                if (s.correction > hit->distance)
                    s.correction = hit->distance;
            }
        }
    }
    addVectorInPlace(&s.delta, &actor->position);
    ground = terrainHeight(&s.delta);
    if (s.delta.y > ground) {
        ground -= s.delta.y;
        if (s.correction > ground)
            s.correction = ground;
    }
    actor->movement.y += s.correction;
    return 1;
}

// A high drop can still end on a platform within the shortened trace.
int findStealthFloor(Actor *actor, float *height)
{
    struct {
        CollisionResult hit;
        int reserved;
        Vec4 saved;
        int contacts;
    } floor;
    int grounded;
    Vec4 delta;
    grounded = 0;
    *height = terrainHeight(&actor->stagePosition);
    copyVector(&floor.saved, &actor->position);
    actor->position.y -= 50;
    zeroVector(&delta);
    delta.y = *height - actor->stagePosition.y;
    if (delta.y > 200)
        delta.y = 200;
    else
        grounded = 1;
    floor.contacts = testBodyContacts(actor, &delta, &floor.hit, 0x20000, 0);
    if (floor.contacts & 1) {
        *height = FLOAT_COMPONENT(floor.hit.point.y);
        grounded = 1;
    }
    copyVector(&actor->position, &floor.saved);
    return grounded;
}

float eventFloorHeight(Actor *actor, const Vec4 *point)
{
    struct {
        int contacts;
        float height;
        Vec4 delta;
        CollisionResult hit;
        Vec4 saved;
    } s;
    s.height = terrainHeight(point);
    copyVector(&s.saved, &actor->position);
    copyVector(&actor->position, point);
    actor->position.y -= 90;
    zeroVector(&s.delta);
    s.delta.y = s.height - actor->position.y;
    if (s.delta.y >= 0) {
        s.contacts = testBodyContacts(actor, &s.delta, &s.hit, 0x20000, 0);
        if (s.contacts & 1) {
            if (s.height > s.hit.point.y)
                s.height = FLOAT_COMPONENT(s.hit.point.y);
        }
    }
    copyVector(&actor->position, &s.saved);
    return s.height;
}
