#pragma once

#include "stage.h"

enum WallCorrection { WallX = 1, WallZ = 2, HitCeiling = 4, AirContact = 16, OpposingWalls = 0x10000 };

struct TerrainWallWork {
    Vec4 corners[4];
    Vec4 sample, normal, projected;
    union {
        Vec4 extremes;
        struct { float minX, maxX, minZ, maxZ; };
    };
};

int terrainStepX(const Vec4 *point, float *edge, float limit, float travel);
int terrainStepZ(const Vec4 *point, float *edge, float limit, float travel);
int sweepTerrainX(Vec4 *point, float remaining, float *edge);
int sweepTerrainZ(Vec4 *point, float remaining, float *edge);
int clipStepX(Actor *actor, const Vec4 *start);
int clipStepZ(Actor *actor, const Vec4 *start);
int pushFromTerrain(Actor *actor, TerrainWallWork *work);
int resolveTerrainWalls(Actor *actor, Vec4 *start);
int resolveGroundWalls(Actor *actor, const Vec4 *start);
int resolveAirWalls(Actor *actor, const Vec4 *start);
int checkHorizontalMotion(Actor *actor, Vec4 *start);
