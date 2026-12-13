#include "ledge.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "terrain.h"

int ledgeBlocked(Actor *actor, Vec4 *point, float heading)
{
    struct {
        Vec4 start, delta, step;
        float radius;
        int count;
        CollisionResult result;
        int reserved;
        float cells;
        StageHit hits[16];
        int padding, i;
        Vec4 sample;
    } s;
    StageHit *hit;
    jointPosition(&actor->position, &actor->lighting, 10);
    s.radius = actor->type->radius * 0.6f;
    s.start.x = point->x + sine(heading) * s.radius;
    s.start.y = point->y - -200.0f;
    s.start.z = point->z + cosine(heading) * s.radius;
    s.start.w = 0;
    subtractVector(&s.delta, &s.start, &actor->position);
    normalizedVector(&s.step, &s.delta);
    scaleXYZInPlace(&s.step, heightMapSpacing);
    copyVector(&s.sample, &actor->position);
    if (absoluteValue(s.delta.x) > absoluteValue(s.delta.z))
        s.cells = (absoluteValue(s.delta.x) + s.radius) / heightMapSpacing + 1;
    else
        s.cells = (absoluteValue(s.delta.z) + s.radius) / heightMapSpacing + 1;
    while (s.cells > 0) {
        if (s.start.y > terrainHeight(&s.sample))
            return 1;
        addVectorInPlace(&s.sample, &s.step);
        s.cells -= 1;
    }
    if (traceStageLine(actor, &s.delta, &s.result, 0x860000, 0) && s.result.count)
        return 1;

    copyVector(&actor->position, &s.start);
    s.delta.x = s.delta.z = s.delta.w = 0;
    s.delta.y = -230;
    if (collectStageHits(actor, &s.delta, &s.result, 0x840000, 0, s.hits, 16, &s.count)) {
        if (s.result.count)
            return 1;
        for (s.i = 0; s.i < s.count; ++s.i) {
            hit = &s.hits[s.i];
            getTriangleFace(&s.result.normalFace, hit->triangle);
            faceNormal(&s.step, &s.result.normalFace);
            if (s.step.y > 0.7f && horizontalDistanceSquared(&hit->point, &actor->position) < s.radius * s.radius)
                return 1;
        }
    }
    return 0;
}
