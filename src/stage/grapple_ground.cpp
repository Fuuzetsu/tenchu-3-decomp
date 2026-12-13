#include "item_use.h"
#include "ledge.h"
#include "model_draw.h"
#include "terrain.h"

int probeActorGround(Actor *actor, float *height)
{
    Vec4 offset;
    CollisionResult result;
    float ground;
    copyVector(&actor->position, &actor->stagePosition);
    offset.x = 0;
    offset.y = FLOAT_COMPONENT(*height);
    offset.z = 0;
    offset.w = 0;
    if (traceBody(actor, &offset, &result, 0x20000, 0) && result.count) {
        *height = actor->stagePosition.y - result.point.y;
        return 1;
    }
    ground = terrainHeight(&actor->position);
    if (actor->position.y + *height > ground) {
        *height = actor->stagePosition.y - ground;
        return 1;
    }
    return 0;
}

int reachFromGrapple(Actor *actor, float height)
{
    float dy, margin, distance;
    Vec4 position, reach;
    copyVector(&position, &actor->position);
    dy = 60;
    jointPosition(&reach, &actor->lighting, 4);
    copyVector(&actor->position, &reach);
    if (actor->position.y > height)
        actor->position.y = height - dy;
    else
        actor->position.y -= dy;
    margin = 40;
    distance = 120;
    actor->position.x += sine(actor->lighting.rotation.y) * margin;
    actor->position.z += cosine(actor->lighting.rotation.y) * margin;
    reach.x = -sine(actor->lighting.rotation.y) * distance;
    reach.z = -cosine(actor->lighting.rotation.y) * distance;
    reach.y = dy + 30;
    reach.w = 1;
    if (!tryGrabLedge(actor, &reach)) {
        copyVector(&actor->position, &position);
        return 0;
    }
    return 1;
}

int traceActorSurface(Actor *actor, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    int result = 0;
    if (traceBodyStrict(actor, delta, hit, mask, flags)) {
        if (hit->count)
            result |= 1;
        return result;
    }
    return result;
}

int correctActorCeiling(Actor *actor, const Vec4 *at, short movementOnly)
{
    struct {
        Vec4 delta;
        int found;
        float margin;
        Vec4 saved;
        CollisionResult hit;
        float reserved, adjustment;
    } s;
    s.found = 0;
    copyVector(&s.saved, &actor->position);
    copyVector(&actor->position, at);
    actor->position.y -= 30;
    updateModelBounds(&actor->lighting);
    s.margin = 0;
    zeroVector(&s.delta);
    s.delta.y = actor->lighting.worldMin.y - actor->position.y - s.margin;
    if (traceActorSurface(actor, &s.delta, &s.hit, 0x840000, 0)) {
        s.adjustment = s.hit.point.y - actor->lighting.worldMin.y + s.margin;
        if (!movementOnly) {
            actor->lighting.position.y += s.adjustment;
            actor->stagePosition.y += s.adjustment;
            actor->previousPosition.y += s.adjustment;
        } else {
            actor->movement.y += s.adjustment;
        }
        s.found = 1;
    }
    copyVector(&actor->position, &s.saved);
    return s.found;
}

int clearActorCeiling(Actor *actor)
{
    return correctActorCeiling(actor, &actor->stagePosition, 0);
}
