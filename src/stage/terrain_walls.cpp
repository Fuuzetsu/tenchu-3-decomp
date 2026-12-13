#include "actor_walls.h"
#include "ledge.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "terrain.h"

int pushFromTerrain(Actor *actor, TerrainWallWork *work)
{
    struct {
        float push;
        int z;
        float maxY, distance, rise;
        int cells;
        Vec4 *plane[4];
        float minY;
        int x;
        float limit;
        int result;
    } s;
    s.result = 0;
    work = (TerrainWallWork *)spriteBuffer;
    zeroVector(&work->extremes);
    copyVector(&work->sample, &actor->position);
    work->sample.z -= actor->radius;
    s.rise = -heightMapSpacing * -1.72f;
    s.limit = s.rise > 60 ? -s.rise : -60.0f;
    s.distance = actor->radius * 2 / heightMapSpacing;
    s.cells = truncateFloat(s.distance) + 2;
    for (s.z = 0; s.z < s.cells; ++s.z) {
        work->sample.x = actor->position.x - actor->radius;
        for (s.x = 0; s.x < s.cells; ++s.x) {
            if (!terrainQuad(&work->sample, work->corners))
                return 0;
            s.minY = s.maxY = FLOAT_COMPONENT(work->corners[0].y);
            if (s.minY > work->corners[1].y)
                s.minY = FLOAT_COMPONENT(work->corners[1].y);
            else if (work->corners[1].y > s.maxY)
                s.maxY = FLOAT_COMPONENT(work->corners[1].y);
            if (s.minY > work->corners[2].y)
                s.minY = FLOAT_COMPONENT(work->corners[2].y);
            else if (work->corners[2].y > s.maxY)
                s.maxY = FLOAT_COMPONENT(work->corners[2].y);
            if (s.minY > work->corners[3].y)
                s.minY = FLOAT_COMPONENT(work->corners[3].y);
            else if (work->corners[3].y > s.maxY)
                s.maxY = FLOAT_COMPONENT(work->corners[3].y);

            if (work->sample.y >= s.minY && s.limit > s.minY - s.maxY) {
                if (absoluteValue(work->corners[0].y - work->corners[1].y) > s.rise &&
                    absoluteValue(work->corners[3].y - work->corners[1].y) > s.rise) {
                    s.plane[0] = &work->corners[1];
                    s.plane[1] = &work->corners[0];
                    s.plane[2] = &work->corners[3];
                } else if (absoluteValue(work->corners[0].y - work->corners[2].y) > s.rise &&
                           absoluteValue(work->corners[3].y - work->corners[2].y) > s.rise) {
                    s.plane[0] = &work->corners[2];
                    s.plane[1] = &work->corners[0];
                    s.plane[2] = &work->corners[3];
                } else if (absoluteValue(work->corners[1].y - work->corners[3].y) > s.rise &&
                           absoluteValue(work->corners[2].y - work->corners[3].y) > s.rise) {
                    s.plane[0] = &work->corners[3];
                    s.plane[1] = &work->corners[1];
                    s.plane[2] = &work->corners[2];
                } else {
                    s.plane[0] = &work->corners[0];
                    s.plane[1] = &work->corners[1];
                    s.plane[2] = &work->corners[2];
                }
                // Reuse corner 2 as a temporary once the plane is selected.
                subtractVector(&work->projected, s.plane[0], s.plane[1]);
                subtractVector(&work->corners[2], s.plane[2], s.plane[1]);
                crossXYZ(&work->normal, &work->projected, &work->corners[2]);
                if (work->normal.y > 0)
                    scaleXYZInPlace(&work->normal, -1);
                normalizeXYZ(&work->normal);
                subtractVector(&work->projected, &work->corners[0], &actor->position);
                s.distance = dotProduct(&work->normal, &work->projected);
                if (10.0f >= s.distance) {
                    scaleXYZ(&work->corners[2], &work->normal, s.distance);
                    addVector(&work->projected, &actor->position, &work->corners[2]);
                    if (work->projected.x >= work->corners[0].x - 20 &&
                        work->corners[1].x + 20 >= work->projected.x &&
                        work->projected.z >= work->corners[3].z - 20 &&
                        work->corners[0].z + 20 >= work->projected.z) {
                        s.distance = work->corners[2].x * work->corners[2].x +
                                     work->corners[2].z * work->corners[2].z;
                        if (actor->radius * actor->radius > s.distance) {
                            s.distance = actor->radius - squareRoot(s.distance);
                            s.push = work->normal.x * s.distance;
                            if (0.0f > s.push) {
                                if (work->minX > s.push) {
                                    work->minX = s.push;
                                    s.result |= WallX;
                                }
                            } else if (s.push > 0) {
                                if (s.push > work->maxX) {
                                    work->maxX = s.push;
                                    s.result |= WallX;
                                }
                            }
                            s.push = work->normal.z * s.distance;
                            if (0.0f > s.push) {
                                if (work->minZ > s.push) {
                                    work->minZ = s.push;
                                    s.result |= WallZ;
                                }
                            } else if (s.push > 0) {
                                if (s.push > work->maxZ) {
                                    work->maxZ = s.push;
                                    s.result |= WallZ;
                                }
                            }
                            addVectorInPlace(&actor->contactNormal, &work->normal);
                        }
                    }
                }
            }
            work->sample.x += heightMapSpacing;
        }
        work->sample.z += heightMapSpacing;
    }
    if (s.result) {
        if (0.0f > work->minX && work->maxX > 0) {
            actor->movement.x += (work->minX + work->maxX) * 0.5f;
            s.result |= OpposingWalls;
        } else {
            actor->movement.x += work->minX + work->maxX;
        }
        if (0.0f > work->minZ && work->maxZ > 0) {
            actor->movement.z += (work->minZ + work->maxZ) * 0.5f;
            s.result |= OpposingWalls;
        } else {
            actor->movement.z += work->minZ + work->maxZ;
        }
    }
    return s.result;
}

int resolveTerrainWalls(Actor *actor, Vec4 *start)
{
    int code = 0;
    Vec4 probe;
    if (actor->animation == 60)
        start->y = actor->lighting.position.y - 60;
    else
        start->y -= 60;
    copyVector(&probe, start);
    if (actor->movement.x * actor->movement.x + actor->movement.z * actor->movement.z >= 900) {
        if (absoluteValue(actor->movement.x) > absoluteValue(actor->movement.z)) {
            code |= clipStepX(actor, &probe);
            probe.x += actor->movement.x;
            code |= clipStepZ(actor, &probe);
        } else {
            code |= clipStepZ(actor, &probe);
            probe.z += actor->movement.z;
            code |= clipStepX(actor, &probe);
        }
    }
    addVector(&actor->position, start, &actor->movement);
    code |= pushFromTerrain(actor, (TerrainWallWork *)spriteBuffer) & ~OpposingWalls;
    return code;
}

int checkHorizontalMotion(Actor *actor, Vec4 *start)
{
    int result = 0;
    if (actor->action == 26 && (actor->flags & 0x80000))
        result = moveAlongLedge(actor, start);
    else if ((actor->stateFlags & 0x200) && !(actor->stateFlags & 4) &&
             actor->type->category != 3400 && actor->type->category != 5100)
        result = resolveAirWalls(actor, start);
    else
        result = resolveGroundWalls(actor, start);
    result |= resolveTerrainWalls(actor, start);
    return result;
}
