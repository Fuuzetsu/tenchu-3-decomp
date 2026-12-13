#include "ledge.h"
#include "item_use.h"
#include "stage_maps.h"
#include "terrain.h"

int canClimbLedge(Actor *actor)
{
    struct {
        float distance;
        Vec4 delta;
        int clear;
        Vec4 saved;
        CollisionResult hit;
    } s;
    float stepHeight;
    Vec4 at;
    s.clear = 0;
    if (!isPlayerActor(actor))
        return 1;
    copyVector(&s.saved, &actor->position);
    jointPosition(&s.delta, &actor->lighting, 11);
    actor->position.y = FLOAT_COMPONENT(s.delta.y);
    zeroVector(&s.delta);
    s.delta.y = actor->lighting.worldMin.y - actor->lighting.worldMax.y;
    if (!traceActorSurface(actor, &s.delta, &s.hit, 0x840000, 0)) {
        s.distance = actor->type->radius + actor->radius;
        s.delta.x = -sine(actor->lighting.rotation.y) * s.distance;
        s.delta.z = -cosine(actor->lighting.rotation.y) * s.distance;
        s.delta.y = 0;
        actor->position.y = actor->lighting.position.y - 60;
        if (!traceActorSurface(actor, &s.delta, &s.hit, 0x840000, 0)) {
            copyVector(&at, &actor->position);
            normalizeXYZ(&s.delta);
            scaleXYZInPlace(&s.delta, heightMapSpacing);
            s.clear = 1;
            while (s.distance >= 0.0f) {
                addVectorInPlace(&at, &s.delta);
                stepHeight = terrainHeight(&at);
                if (at.y > stepHeight) {
                    s.clear = 0;
                    break;
                }
                s.distance -= heightMapSpacing;
            }
        }
    }
    copyVector(&actor->position, &s.saved);
    return s.clear;
}

void checkAirborneGrab(Actor *actor)
{
    struct {
        float heading, margin, x, z;
        Vec4 reach;
    } s;
    if (actor->lighting.modelId == 43)
        return;
    if (actor->category == 3400)
        return;
    if (1.0f > actor->health)
        return;
    if (actor->category >= 5100 && actor->category < 9000)
        return;
    if (actor->stateFlags & 0x1024)
        return;
    if (actor->flags & 0x20080)
        return;

    s.heading = actor->flags & 0x400000 ? turnHeading(actor->lighting.rotation.y, 3.1415927f)
                                         : actor->lighting.rotation.y;
    s.x = -sine(s.heading);
    s.z = -cosine(s.heading);
    actor->position.x = s.x * 10 + actor->stagePosition.x;
    actor->position.z = s.z * 10 + actor->stagePosition.z;
    s.reach.x = s.x * 100;
    s.reach.z = s.z * 100;
    s.reach.y = 50;
    s.margin = 30;
    actor->position.y = actor->stagePosition.y - absoluteValue(actor->height) - s.margin;
    if (actor->flags & 0x40)
        applyForwardOffset(actor, &actor->position);
    tryGrabLedge(actor, &s.reach);
}

int maintainLedgeGrip(Actor *actor)
{
    struct {
        float reach, height, x, z;
        CollisionResult hit;
        int padding;
        Vec4 delta;
        float floor;
    } s;
    s.height = 0;
    s.floor = 0;
    if (!actor->ledge.atEnd)
        goto checkBelow;
    switch (currentStage) {
    case 2:
        break;
    default:
        s.x = -sine(actor->lighting.rotation.y);
        s.z = -cosine(actor->lighting.rotation.y);
        copyVector(&actor->position, &actor->lighting.position);
        actor->position.y -= ledgeHeightOffset(actor);
        s.reach = 25;
        actor->position.x += s.x * s.reach;
        actor->position.z += s.z * s.reach;
        actor->position.y -= 20;
        s.delta.x = s.x * 7;
        s.delta.y = 40;
        s.delta.z = s.z * 7;
        s.delta.w = 0;
        s.delta.x += s.x * heightMapSpacing;
        s.delta.z += s.z * heightMapSpacing;
        addPosition(&s.delta, &actor->position);
        s.height = terrainHeight(&s.delta);
        if (s.height > actor->position.y && s.delta.y > s.height) {
            actor->lighting.position.y = s.height + ledgeHeightOffset(actor);
            goto checkBelow;
        }
    }
    goto release;

checkBelow:
    actor->position.x = actor->lighting.position.x + sine(actor->lighting.rotation.y) * 30;
    actor->position.y = s.height + ledgeHeightOffset(actor);
    actor->position.z = actor->lighting.position.z + cosine(actor->lighting.rotation.y) * 30;
    s.floor = terrainHeight(&actor->position);
    s.height = FLOAT_COMPONENT(actor->lighting.position.y);
    if (s.height - -200.0f > s.floor)
        goto release;
    actor->position.y = actor->lighting.position.y - -140.0f;
    s.delta.x = s.delta.z = 0.1f;
    s.delta.y = 60.000004f;
    s.delta.w = 0;
    if (traceActorSurface(actor, &s.delta, &s.hit, 0x20000, 0)) {
        if (actor->lighting.position.y - -200.0f > s.hit.point.y)
            goto release;
    }
    actor->stagePosition.y = actor->lighting.position.y + 200;
    return 1;
release:
    actor->stagePosition.y = actor->lighting.position.y + 200;
    actor->flags &= ~0x80000;
    setActorAction(actor, 27);
    return 0;
}
