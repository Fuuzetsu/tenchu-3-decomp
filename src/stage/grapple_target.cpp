#include "grapple.h"
#include "stage_maps.h"
#include "terrain.h"
#include "view.h"

int grappleInRange(WorldItem *item, const Vec4 *point, float range)
{
    Actor *actor = item->owner;
    Vec4 distance;
    if (!actor)
        return 0;
    jointPosition(&distance, &actor->lighting, 9);
    subtractVector(&distance, point, &distance);
    return range >= length(&distance) ? 1 : 0;
}

int traceGrapple(WorldItem *item, GrappleTarget *target, Vec4 *offset)
{
    struct {
        Vec4 position;
        float floor;
        int found;
        Vec4 back, step;
        CollisionResult hit;
        int reserved;
        float remaining;
    } s;
    s.found = 0;
    s.remaining = target->range / heightMapSpacing;
    s.step.x = offset->x / s.remaining;
    s.step.y = offset->y / s.remaining;
    s.step.z = offset->z / s.remaining;
    copyVector(&s.position, &item->position);
    while (s.remaining >= 1.0f) {
        addPosition(&s.position, &s.step);
        s.floor = terrainHeight(&s.position);
        if (s.position.y >= s.floor) {
            if (grappleInRange(item, &s.position, target->range)) {
                copyVector(&target->position, &s.position);
                // Back up a cell only on diagonals.
                if (s.step.x != 0.0f && s.step.z != 0.0f) {
                    s.step.y = 0.0f;
                    normalizedVector(&s.back, &s.step);
                    scaleXYZInPlace(&s.back, -heightMapSpacing);
                    addVectorInPlace(&target->position, &s.back);
                }
                target->surface = 0x40000;
                s.found = 1;
            }
            break;
        }
        s.remaining -= 1.0f;
    }
    subtractVector(offset, &target->position, &item->position);
    if (traceStageLine(item, offset, &s.hit, 0x60000, 0)) {
        if (s.hit.count) {
            if (grappleInRange(item, &s.hit.point, target->range)) {
                target->surface = s.hit.face.flags;
                copyVector(&target->position, &s.hit.point);
                if (!(s.hit.face.flags & 8))
                    s.found = 1;
                else
                    s.found = 0;
            }
        } else if (s.hit.normalCount && 30.0f > absoluteValue(s.hit.normalDistance)) {
            if (grappleInRange(item, &s.hit.normalPoint, target->range)) {
                target->surface = s.hit.normalFace.flags;
                copyVector(&target->position, &s.hit.normalPoint);
                if (!(s.hit.normalFace.flags & 8))
                    s.found = 1;
                else
                    s.found = 0;
            }
        }
    }
    return s.found;
}

int checkGrapplePath(WorldItem *item, GrappleTarget *target, const Vec4 *start)
{
    Vec4 offset;
    subtractPosition(&offset, &target->position, start);
    offset.w = 0.0f;
    copyVector(&item->position, start);
    item->radius = 1.0f;
    item->height = 1.0f;
    return traceGrapple(item, target, &offset);
}

int aimGrapple(WorldItem *item, GrappleTarget *target)
{
    int result = 0, canAttach = 0;
    Camera *view = *item->owner->cameraSlot;
    Vec4 aim, offset;
    subtractVector(&aim, &view->target, &view->eye);
    aim.w = 0.0f;
    normalizeXYZ(&aim);
    scaleXYZ(&offset, &aim, target->range);
    copyVector(&item->position, &view->target);
    addDisplacement(&target->position, &item->position, &offset);
    item->radius = 1.0f;
    item->height = 1.0f;
    return traceGrapple(item, target, &offset);
}
