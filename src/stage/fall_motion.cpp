#include "actor_fall.h"
#include "screen.h"
#include "stage_collision.h"

// The delayed fall checks for an overhead face before gravity starts.
int clearFallCeiling(Actor *actor, float distance)
{
    struct {
        float correction;
        Vec4 delta, normal;
        int count;
        CollisionResult result;
        StageHit hits[16];
        int reserved, i;
    } s;
    s.correction = 0;
    s.count = 0;
    jointPosition(&actor->position, &actor->lighting, 1);
    distance = absoluteValue(distance);
    s.delta.x = s.delta.z = s.delta.w = 0;
    s.delta.y = -distance;
    if (collectStageHitsStrict(actor, &s.delta, &s.result, 0x840000, 0, s.hits, 16, &s.count)) {
        if (s.result.count && distance > s.result.distance)
            s.correction = distance - s.result.distance;
        for (s.i = 0; s.i < s.count; ++s.i) {
            StageHit *hit = &s.hits[s.i];
            if (distance > hit->distance) {
                getTriangleFace(&s.result.normalFace, hit->triangle);
                faceNormal(&s.normal, &s.result.normalFace);
                hit->distance = (distance - hit->distance) * s.normal.y;
                if (hit->distance > s.correction)
                    s.correction = hit->distance;
            }
        }
    }
    actor->movement.y += s.correction;
    return 1;
}

void advanceFall(Actor *actor)
{
#include "fall_step.inl"
}

void delayFall(Actor *actor)
{
    --actor->fallDelay;
    if (actor->fallDelay < 0) {
#include "fall_step.inl"
    } else {
        clearFallCeiling(actor, actor->type->height * 0.5f - 10);
    }
}
