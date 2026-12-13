#pragma once

#include "game_math.h"

// Counts are in cells. The height and material planes both use a stride
// of width + 1 vertices and start at byte offsets from this header.
struct HeightMap {
    char magic[4];  // THIT
    unsigned short version;
    unsigned short width, depth;
    unsigned short unknown0a;
    float scale[3];
    float spacing;
    Vec4 origin;
    int unknown2c;
    int heightOffset, materialOffset;
    int unknown38, unknown3c;
};

extern HeightMap *(*findHeightMap)(Vec4 *position);

float terrainHeight(const Vec4 *position);
float terrainMaterialHeight(const Vec4 *position, unsigned char *material);
int terrainTriangleSide(const Vec4 *position, Vec4 *a, Vec4 *b, Vec4 *c, int *side);
int terrainTriangle(const Vec4 *position, Vec4 *a, Vec4 *b, Vec4 *c);
int terrainQuadMaterial(const Vec4 *position, Vec4 *corners, unsigned char *material);
int terrainQuad(const Vec4 *position, Vec4 *corners);

enum TerrainEdge {
    EdgeX = 1, EdgeZ = 2, InsideEdgeX = 4, InsideEdgeZ = 8
};

int terrainEdges(const Vec4 *point, Vec4 *crossing, Vec4 *normal, int axes);

float terrainContactHeight(const Vec4 *point, Vec4 *normal, int *steep, unsigned char *material);
