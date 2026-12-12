#pragma once

#include "game_math.h"

// Counts are in cells. The height and material planes both use a stride
// of width + 1 vertices and start at byte offsets from this header.
struct HeightMap {
    unsigned char unknown00[6];
    unsigned short width, depth;
    unsigned char unknown0a[14];
    float spacing;
    Vec4 origin;
    int unknown2c;
    int heightOffset, materialOffset;
};

extern HeightMap *(*findHeightMap)(Vec4 *position);

float terrainHeight(const Vec4 *position);
float terrainMaterialHeight(const Vec4 *position, unsigned char *material);
int terrainTriangleSide(const Vec4 *position, Vec4 *a, Vec4 *b, Vec4 *c, int *side);
int terrainTriangle(const Vec4 *position, Vec4 *a, Vec4 *b, Vec4 *c);
int terrainQuadMaterial(const Vec4 *position, Vec4 *corners, unsigned char *material);
int terrainQuad(const Vec4 *position, Vec4 *corners);
