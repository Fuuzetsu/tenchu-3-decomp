#include "item_actions.h"
#include "terrain.h"

int itemPlacementBlocked(WorldItem *item, const Vec4 *step)
{
    unsigned char kind;
    int slope;
    CollisionResult collision;
    Vec4 normal, pos;
    float landHeight;
    copyVector(&item->position, &item->owner->position);
    item->position.y += -100.0f;
    if (traceStageLine(item, step, &collision, 0x40000, 0) && collision.count)
        return 1;
    addVector(&pos, &item->position, step);
    landHeight = terrainContactHeight(&pos, &normal, &slope, &kind);
    if (item->position.y > landHeight || slope)
        return 1;
    return 0;
}

int findPlacementFloor(WorldItem *item, const Vec4 *position, float *height)
{
    unsigned char kind;
    int available = 0;
    int slope = 0;
    Vec4 direction;
    CollisionResult collision;
    float floorY;
    direction.x = direction.z = direction.w = 0.0f;
    direction.y = 1000.0f;
    copyVector(&item->position, position);
    if (traceBody(item, &direction, &collision, 0x60000, 0)) {
        if (collision.face.flags & 0x20000) {
            if (collision.face.flags & 0x400000)
                item->flags |= ItemOnSpecialFloor;
            available = 1;
        }
    } else {
        collision.point.y = item->position.y + direction.y;
    }
    item->position.y = FLOAT_COMPONENT(collision.point.y);
    floorY = terrainContactHeight(&item->position, &direction, &slope, &kind);
    if (!slope && collision.point.y > floorY) {
        collision.point.y = FLOAT_COMPONENT(floorY);
        available = 1;
    }
    if (available) {
        *height = FLOAT_COMPONENT(collision.point.y);
        return 1;
    }
    return 0;
}

float itemBlastDamage(const Vec4 *position, float bodyRadius, const CollisionBody *source)
{
    float x, dz;
    float radius = bodyRadius + 10.0f;
    float dist;
    x = position->x - source->position.x;
    dz = position->z - source->position.z;
    dist = x * x + dz * dz - radius * radius;
    if (2500.0f > dist)
        return 50.0f;
    if (10000.0f > dist)
        return 30.0f;
    return 20.0f;
}

// Phase 1 waits for a refund. Phase 2 starts the item's ground action.
// Probe twenty units beyond the intended resting position for clearance.
int tryPlaceItem(WorldItem *item)
{
    int phase = 1;
    float floor, forwardX, direction, dz, offset;
    direction = wrapAngle(item->owner->rotation.y);
    offset = item->owner->radius + 20.0f;
    forwardX = -sine(direction);
    dz = -cosine(direction);
    item->lighting.position.x = (offset + 20.0f) * forwardX;
    item->lighting.position.z = (offset + 20.0f) * dz;
    item->lighting.position.w = 0.0f;
    item->lighting.position.y = 0.0f;
    if (!itemPlacementBlocked(item, &item->lighting.position)) {
        item->lighting.position.x += item->owner->position.x - forwardX * 20.0f;
        item->lighting.position.y = item->owner->position.y - 100.0f;
        item->lighting.position.z += item->owner->position.z - dz * 20.0f;
        if (findPlacementFloor(item, &item->lighting.position, &floor)) {
            item->lighting.position.y = FLOAT_COMPONENT(floor);
            item->position.y = FLOAT_COMPONENT(floor);
            ++phase;
        }
    }
    item->actionTime = 0;
    return phase;
}
