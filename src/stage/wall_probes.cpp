#include "wall_cling.h"
#include "actor_walls.h"
#include "stage_maps.h"
#include "terrain.h"

int reachesTerrain(const Vec4 *start, const Vec4 *direction, float distance, Vec4 *point)
{
    struct {
        Vec4 step;
        int count;
        float cells;
        int i, reserved;
    } s;
    s.reserved = 0;
    copyVector(point, start);
    s.cells = distance / heightMapSpacing;
    scaleXYZ(&s.step, direction, heightMapSpacing);
    s.count = truncateFloat(s.cells);
    for (s.i = 0; s.i <= s.count; ++s.i) {
        if (point->y >= terrainHeight(point))
            return 1;
        addVectorInPlace(point, &s.step);
    }
    return 0;
}

int clipActorStep(Actor *actor, const Vec4 *start, Vec4 *delta)
{
    struct {
        CollisionResult hit;
        int reserved;
        Vec4 origin, savedMove, savedPosition;
        int result;
    } s;
    float highY;
    Vec4 increment;
    s.result = 0;
    copyVector(&s.savedPosition, &actor->position);
    copyVector(&s.savedMove, &actor->movement);
    copyVector(&s.origin, start);
    copyVector(&actor->movement, delta);
    s.result = resolveGroundWalls(actor, &s.origin);
    s.result |= resolveTerrainWalls(actor, &s.origin);
    if (s.result & WallX)
        delta->x = actor->movement.x;
    if (s.result & WallZ)
        delta->z = actor->movement.z;
    actor->position.x = start->x + delta->x;
    actor->position.z = start->z + delta->z;
    actor->position.y = start->y - 60;
    increment.x = increment.z = increment.w = 0;
    increment.y = 60;
    if (traceBody(actor, &increment, &s.hit, 0x20000, 0)) {
        if (start->y > s.hit.point.y)
            delta->y = s.hit.point.y - start->y;
    } else {
        highY = terrainHeight(&actor->position);
        if (start->y > highY)
            delta->y = highY - start->y;
    }
    copyVector(&actor->movement, &s.savedMove);
    copyVector(&actor->position, &s.savedPosition);
    return s.result;
}

int probeWallDistance(Actor *actor, CollisionResult *hit, Vec4 *point, const Vec4 *direction,
                      float distance, float *travel)
{
    struct {
        Vec4 step, normal;
        int steep, count;
        float height;
        int i, result;
        unsigned char reserved[3], material;
    } s;
    s.result = NoWall;
    s.height = distance / heightMapSpacing;
    scaleXYZ(&s.step, direction, heightMapSpacing);
    s.count = truncateFloat(s.height);
    *travel = 0;
    copyVector(point, &actor->position);
    for (s.i = 0; s.i <= s.count; ++s.i) {
        s.height = terrainContactHeight(point, &s.normal, &s.steep, &s.material);
        if (point->y > s.height) {
            *travel -= heightMapSpacing;
            return TerrainWall;
        }
        addVectorInPlace(point, &s.step);
        *travel += heightMapSpacing;
    }
    scaleXYZ(&s.step, direction, distance);
    if (traceBody(actor, &s.step, hit, 0x840000, 0)) {
        point->x = hit->point.x;
        point->y = hit->point.y;
        point->z = hit->point.z;
        *travel = hit->distance;
        s.result = TriangleWall;
    }
    return s.result;
}

int crossesTerrainWall(Actor *actor, Vec4 *point, const Vec4 *direction, float distance)
{
    struct {
        Vec4 step;
        float maxY, travel, rise, cells;
        int count;
        float minY;
        int i;
        float limit;
        Vec4 corner[4];
        int reserved, found;
    } s;
    s.travel = 0;
    s.found = 0;
    s.cells = distance / heightMapSpacing;
    scaleXYZ(&s.step, direction, heightMapSpacing);
    s.count = truncateFloat(s.cells);
    s.rise = -heightMapSpacing * -1.72f;
    s.limit = s.rise > 60 ? -s.rise : -60.0f;
    copyVector(point, &actor->position);
    for (s.i = 0; s.i <= s.count; ++s.i) {
        if (terrainQuad(point, s.corner)) {
            s.minY = s.maxY = s.corner[0].y;
            if (s.minY > s.corner[1].y)
                s.minY = s.corner[1].y;
            else if (s.corner[1].y > s.maxY)
                s.maxY = s.corner[1].y;
            if (s.minY > s.corner[2].y)
                s.minY = s.corner[2].y;
            else if (s.corner[2].y > s.maxY)
                s.maxY = s.corner[2].y;
            if (s.minY > s.corner[3].y)
                s.minY = s.corner[3].y;
            else if (s.corner[3].y > s.maxY)
                s.maxY = s.corner[3].y;
            if (point->y >= s.minY && s.limit > s.minY - s.maxY) {
                s.found = 1;
                break;
            }
        }
        addVectorInPlace(point, &s.step);
        s.travel += heightMapSpacing;
    }
    return s.found;
}

int probeWallNormal(Actor *actor, CollisionResult *hit, Vec4 *point, Vec4 *normal,
                    const Vec4 *direction, float distance)
{
    struct {
        Vec4 end, delta;
        float maxY, minY;
        Vec4 corner[4];
        int reserved, result;
    } s;
    s.result = NoWall;
    scaleXYZ(&s.delta, direction, distance);
    if (traceBody(actor, &s.delta, hit, 0x840000, 0)) {
        faceNormal(normal, &hit->face);
        point->x = hit->point.x;
        point->y = hit->point.y;
        point->z = hit->point.z;
        return TriangleWall;
    }
    addDisplacement(&s.end, &actor->position, &s.delta);
    if (clipStageDiagonals(&actor->position, &s.end, point, normal, 0) == 1) {
        if (terrainQuad(point, s.corner)) {
            s.minY = s.maxY = s.corner[0].y;
            if (s.minY > s.corner[1].y)
                s.minY = s.corner[1].y;
            else if (s.corner[1].y > s.maxY)
                s.maxY = s.corner[1].y;
            if (s.minY > s.corner[2].y)
                s.minY = s.corner[2].y;
            else if (s.corner[2].y > s.maxY)
                s.maxY = s.corner[2].y;
            if (s.minY > s.corner[3].y)
                s.minY = s.corner[3].y;
            else if (s.corner[3].y > s.maxY)
                s.maxY = s.corner[3].y;
            if (-170.0f > s.minY - s.maxY)
                s.result = TerrainWall;
        }
    }
    return s.result;
}

int findTerrainWall(Actor *actor, const Vec4 *direction, Vec4 *point, Vec4 *normal, float distance)
{
    struct {
        int prevZ;
        float rise, distance;
        int x, prevX, count;
        Vec4 *plane[4];
        float minY;
        int i;
        float limit;
        int z;
        Vec4 corner[4], sample;
    } s;
    float highY;
    Vec4 increment;

    s.distance = distance / (heightMapSpacing * 0.5f);
    scaleXYZ(&increment, direction, heightMapSpacing * 0.5f);
    s.count = truncateFloat(s.distance);
    s.rise = -heightMapSpacing * -1.72f;
    s.limit = s.rise > 60 ? -s.rise : -60.0f;
    copyVector(&s.sample, &actor->position);
    s.prevX = s.prevZ = -1;
    for (s.i = 0; s.i <= s.count; ++s.i) {
        s.x = truncateFloat(s.sample.x / heightMapSpacing);
        s.z = truncateFloat(s.sample.z / heightMapSpacing);
        if (s.x != s.prevX || s.z != s.prevZ) {
            s.prevX = s.x;
            s.prevZ = s.z;
            if (!terrainQuad(&s.sample, s.corner))
                break;
            s.minY = highY = s.corner[0].y;
            if (s.minY > s.corner[1].y)
                s.minY = s.corner[1].y;
            else if (s.corner[1].y > highY)
                highY = s.corner[1].y;
            if (s.minY > s.corner[2].y)
                s.minY = s.corner[2].y;
            else if (s.corner[2].y > highY)
                highY = s.corner[2].y;
            if (s.minY > s.corner[3].y)
                s.minY = s.corner[3].y;
            else if (s.corner[3].y > highY)
                highY = s.corner[3].y;

            if (s.sample.y >= s.minY && s.limit > s.minY - highY) {
                if (absoluteValue(s.corner[0].y - s.corner[1].y) > s.rise &&
                    absoluteValue(s.corner[3].y - s.corner[1].y) > s.rise) {
                    s.plane[0] = &s.corner[1];
                    s.plane[1] = &s.corner[0];
                    s.plane[2] = &s.corner[3];
                } else if (absoluteValue(s.corner[0].y - s.corner[2].y) > s.rise &&
                           absoluteValue(s.corner[3].y - s.corner[2].y) > s.rise) {
                    s.plane[0] = &s.corner[2];
                    s.plane[1] = &s.corner[0];
                    s.plane[2] = &s.corner[3];
                } else if (absoluteValue(s.corner[1].y - s.corner[3].y) > s.rise &&
                           absoluteValue(s.corner[2].y - s.corner[3].y) > s.rise) {
                    s.plane[0] = &s.corner[3];
                    s.plane[1] = &s.corner[1];
                    s.plane[2] = &s.corner[2];
                } else {
                    s.plane[0] = &s.corner[0];
                    s.plane[1] = &s.corner[1];
                    s.plane[2] = &s.corner[2];
                }
                // Reuse corner 2 as a temporary once the plane is selected.
                subtractVector(point, s.plane[0], s.plane[1]);
                subtractVector(&s.corner[2], s.plane[2], s.plane[1]);
                crossXYZ(normal, point, &s.corner[2]);
                if (normal->y > 0)
                    scaleXYZInPlace(normal, -1);
                normalizeXYZ(normal);
                subtractVector(point, &s.corner[0], &actor->position);
                s.distance = dotProduct(normal, point);
                if (10.0f >= s.distance) {
                    scaleXYZ(&s.corner[2], normal, s.distance);
                    addVector(point, &actor->position, &s.corner[2]);
                    if (point->x >= s.corner[0].x - 20 &&
                        s.corner[1].x + 20 >= point->x &&
                        point->z >= s.corner[3].z - 20 &&
                        s.corner[0].z + 20 >= point->z) {
                        s.distance = s.corner[2].x * s.corner[2].x +
                                     s.corner[2].z * s.corner[2].z;
                        if (distance * distance > s.distance)
                            return 1;
                    }
                }
            }
        }
        addVectorInPlace(&s.sample, &increment);
    }
    return 0;
}
