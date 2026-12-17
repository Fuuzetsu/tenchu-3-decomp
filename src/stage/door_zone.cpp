#include "doors.h"
#include "stage.h"

int doorFacing(const Actor *actor)
{
    int facing = 5;
    if (actor) {
        if (actor->lighting.rotation.y > -0.78539819f && actor->lighting.rotation.y < 0.78539819f)
            facing = 0;
        else if (actor->lighting.rotation.y >= 0.78539819f && actor->lighting.rotation.y < 2.3561945f)
            facing = 1;
        else if (actor->lighting.rotation.y <= -0.78539819f && actor->lighting.rotation.y > -2.3561945f)
            facing = 3;
        else
            facing = 2;
    }
    return facing;
}

int approachFromZEdge(const DoorZone *zone, float z, int facing)
{
    float edge;
    if (doorFacing(playerActors[0]) != facing)
        return 0;
    edge = zone->maxZ + zone->margin;
    if (z > edge || z < zone->maxZ) {
        edge = zone->minZ - zone->margin;
        if (z > zone->minZ || z < edge)
            return 0;
    }
    return 1;
}

int approachFromXEdge(const DoorZone *zone, float x, int facing)
{
    float edge;
    if (doorFacing(playerActors[0]) != facing)
        return 0;
    edge = zone->minX - zone->margin;
    if (x < edge || x > zone->minX) {
        edge = zone->maxX + zone->margin;
        if (x < zone->maxX || x > edge)
            return 0;
    }
    return 1;
}

int approachDoor(const Vec4 *position, const DoorZone *zone)
{
    int direction;
    float middle;
    if (!zone)
        return 1;
    direction = doorFacing(playerActors[0]);
    if (zone->axis == 0) {
        if (!(direction & 1))
            return 0;
        middle = (zone->maxX - zone->minX) / 2.0f + zone->minX;
        if (position->x >= middle && position->x <= zone->maxX) {
            if (playerActors[0]->stateFlags & StateOnWall)
                return approachFromZEdge(zone, position->z, 3);
            if (direction == 1 && position->z <= zone->maxZ && position->z >= zone->minZ)
                return 1;
        } else if (position->x >= zone->minX && position->x <= middle) {
            if (playerActors[0]->stateFlags & StateOnWall)
                return approachFromZEdge(zone, position->z, 1);
            if (direction == 3 && position->z <= zone->maxZ && position->z >= zone->minZ)
                return 1;
        }
    } else {
        if (direction & 1)
            return 0;
        middle = (zone->minZ - zone->maxZ) / 2.0f + zone->maxZ;
        if (position->z <= zone->maxZ && position->z >= middle) {
            if (playerActors[0]->stateFlags & StateOnWall)
                return approachFromXEdge(zone, position->x, 2);
            if (direction == 0 && position->x >= zone->minX && position->x <= zone->maxX)
                return 1;
        } else if (position->z <= middle && position->z >= zone->minZ) {
            if (playerActors[0]->stateFlags & StateOnWall)
                return approachFromXEdge(zone, position->x, 0);
            if (direction == 2 && position->x >= zone->minX && position->x <= zone->maxX)
                return 1;
        }
    }
    return 0;
}

int insideDoorZone(const Vec4 *position, const DoorZone *zone)
{
    if (!zone)
        return 1;
    if (playerActors[0]->stateFlags & StateOnWall) {
        if (!zone->axis) {
            if (position->x < zone->minX || position->x > zone->maxX)
                return 0;
            if (position->z <= zone->maxZ + zone->margin && position->z >= zone->minZ - zone->margin)
                return 1;
        } else {
            if (position->z > zone->maxZ || position->z < zone->minZ)
                return 0;
            if (position->x >= zone->minX - zone->margin && position->x <= zone->maxX + zone->margin)
                return 1;
        }
    } else {
        if (position->x >= zone->minX && position->x <= zone->maxX &&
            position->z <= zone->maxZ && position->z >= zone->minZ)
            return 1;
    }
    return 0;
}

void setDoorSurface(CollisionGroup *geometry, unsigned mask, int clear)
{
    StageTriangle *cursor;
    int index;
    unsigned *bits = 0;
    cursor = (StageTriangle *)(geometry + 1);
    if (!clear) {
        for (index = 0; index < geometry->count; ++index) {
            bits = (unsigned *)&cursor->a.w;
            *bits |= mask;
            ++cursor;
        }
    } else {
        for (index = 0; index < geometry->count; ++index) {
            bits = (unsigned *)&cursor->a.w;
            *bits &= ~mask;
            ++cursor;
        }
    }
}
