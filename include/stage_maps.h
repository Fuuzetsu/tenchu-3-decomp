#pragma once

#include "terrain.h"

struct HeightBlock {
    int offset, bytes, capacity;
};

struct StageHeightSet {
    HeightBlock *blocks;
    signed char first[4];
};

struct AreaBlock {
    int offset, bytes;
};

extern const char *stageMapPaths[31];
extern const char *heightMapPaths[31];
extern AreaBlock *stageAreaBlocks[31];
extern unsigned char areaMapCounts[31], heightMapCounts[31];
extern StageHeightSet stageHeightSets[31];
extern HeightMap *heightMaps[8];
extern float heightMapSpacing;
extern signed char stageMapIndex;

int loadStageMaps();

extern HeightMap *alternateHeightMap;
HeightMap *firstHeightMap(Vec4 *position);
HeightMap *stage0HeightMap(Vec4 *position);
HeightMap *stage1HeightMap(Vec4 *position);
HeightMap *stage3HeightMap(Vec4 *position);
HeightMap *stage9HeightMap(Vec4 *position);
HeightMap *stage17HeightMap(Vec4 *position);
HeightMap *stage30HeightMap(Vec4 *position);
