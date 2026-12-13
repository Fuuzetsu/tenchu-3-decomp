#include "item_actions.h"
#include "player_camera.h"
#include "replay_effects.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "terrain.h"
#include "view.h"

void itemHeading(Vec4 *direction, float heading)
{
    direction->x = -sine(heading) * 2.0f;
    direction->z = -cosine(heading) * 2.0f;
    direction->w = 0.0f;
    direction->y = 0.0f;
    normalizeXYZ(direction);
}

void aimThrownItem(WorldItem *item, Vec4 *direction, float heading)
{
    Actor *owner = item->owner;
    if (owner && isPlayerActor(owner) && (owner->buttons & WhiteButton) && !item->spawnMode) {
        subtractPosition(direction, &(*owner->cameraSlot)->target, &(*owner->cameraSlot)->eye);
        direction->w = 0.0f;
        normalizeXYZ(direction);
        scaleXYZInPlace(direction, 2000.0f);
        addPosition(direction, &(*owner->cameraSlot)->eye);
        subtractPositionInPlace(direction, &item->position);
        direction->w = 0.0f;
        normalizeXYZ(direction);
    } else {
        itemHeading(direction, heading);
    }
}

int traceItemAim(WorldItem *item, Vec4 *out, float range)
{
    struct {
        Vec4 delta, step;
        Camera *camera;
        int found;
        CollisionResult hit;
        Vec4 saved;
    } s;
    s.found = 0;
    s.camera = *item->owner->cameraSlot;
    subtractVector(&s.step, &s.camera->target, &s.camera->eye);
    normalizeXYZ(&s.step);
    scaleXYZInPlace(&s.step, heightMapSpacing);
    zeroVector(&s.delta);
    copyVector(&s.saved, &item->position);
    copyVector(&item->position, &s.camera->target);
    while (range > 0.0f) {
        addPosition(&s.delta, &s.step);
        addVector(out, &item->position, &s.delta);
        range -= heightMapSpacing;
        float floor = terrainHeight(out);
        if (out->y >= floor) {
            s.found = 1;
            break;
        }
    }
    if (traceBody(item, &s.delta, &s.hit, 0x60000, 0) && s.hit.count) {
        out->x = FLOAT_COMPONENT(s.hit.point.x);
        out->y = FLOAT_COMPONENT(s.hit.point.y);
        out->z = FLOAT_COMPONENT(s.hit.point.z);
        s.found = 1;
    }
    copyVector(&item->position, &s.saved);
    return s.found;
}

void aimPinwheel(WorldItem *item, Vec4 *direction, float heading)
{
    Actor *owner = item->owner;
    if (isPlayerActor(owner) && (playerCameraFlags(owner->playerIndex) & LockView)) {
        traceItemAim(item, direction, 1000.0f);
        subtractPositionInPlace(direction, &item->position);
        direction->w = 0.0f;
        normalizeXYZ(direction);
    } else {
        itemHeading(direction, heading);
    }
}

float turnItemFromSurface(WorldItem *item, Vec4 *direction)
{
    float alpha;
    Vec4 away;
    away.x = -direction->x;
    away.z = -direction->z;
    away.y = away.w = 0.0f;
    if (away.x == 0.0f && away.z == 0.0f)
        return 0.0f;
    alpha = dotXYZ(&item->surfaceNormal, &away);
    blendXYZ(direction, &item->surfaceNormal, direction, alpha);
    normalizeXYZ(direction);
    return alpha;
}

float itemPower(Actor *actor)
{
    float factor = 1.0f;
    if (actor) {
        Actor *owner = actor;
        if (owner->statusFlags & 0x40)
            factor *= 1.5f;
    }
    return factor;
}

int itemShuttingDown(WorldItem *item)
{
    return item->update == shutdownWorldItem;
}

int checkItemFloor(const Vec4 *position, float *height)
{
    struct {
        float maximum, slope, minimum;
        int i;
        Vec4 corners[4];
    } s;
    *height = position->y;
    if (!terrainQuad(position, s.corners))
        return 0;
    s.minimum = s.maximum = s.corners[0].y;
    for (s.i = 1; s.i < 4; ++s.i) {
        if (s.minimum > s.corners[s.i].y)
            s.minimum = s.corners[s.i].y;
        else if (s.corners[s.i].y > s.maximum)
            s.maximum = s.corners[s.i].y;
    }
    if (s.minimum > position->y)
        return 0;
    s.slope = (s.minimum - s.maximum) / heightMapSpacing;
    if (-1.72f > s.slope)
        return 0;
    *height = terrainHeight(position);
    return position->y >= *height ? 1 : 0;
}

int traceItemStep(WorldItem *item, const Vec4 *delta, Vec4 *out)
{
    int i;
    struct {
        StageHit *nearby;
        Vec4 next;
        float height;
        Vec4 step;
        int count;
        float reach;
        CollisionResult hit;
        StageHit list[16];
    } s;
    copyVector(out, &item->position);
    copyVector(&s.step, delta);
    s.reach = squareRoot(s.step.x * s.step.x + s.step.z * s.step.z) + item->radius;
    if (collectStageHits(item, &s.step, &s.hit, 0x60000, 0, s.list, 16, &s.count)) {
        if (s.hit.count) {
            out->x = FLOAT_COMPONENT(s.hit.point.x);
            out->y = FLOAT_COMPONENT(s.hit.point.y);
            out->z = FLOAT_COMPONENT(s.hit.point.z);
            return 1;
        }
        for (i = 0; i < s.count; ++i) {
            s.nearby = &s.list[i];
            if (item->radius > s.nearby->distance) {
                out->x = s.nearby->point.x;
                out->y = s.nearby->point.y;
                out->z = s.nearby->point.z;
                return 1;
            }
        }
    }
    addDisplacement(&s.next, out, &s.step);
    out->w = 1.0f;
    s.height = terrainHeight(&s.next);
    if (s.next.y >= s.height)
        return 1;
    addPosition(out, &s.step);
    return 0;
}

void playItemFlash(CollisionBody *body, Vec4 *position)
{
    playItemSound(body, 18, 3, 10);
    createItemLight(position);
}

float itemPulse(int frame)
{
    int phase = frame % 30;
    return sineDegrees(phase * 12);
}
