#pragma once

#include "draw_packets.h"
#include "sky.h"

enum { SkyGridSize = 8, SkyGridQuads = 364, SkyVertexCapacity = SkyGridQuads * 4 };
extern int skyLayer, skyPointCount, skyFaceCount, skyBandCount, skyCapCount;
extern Vec4 skyPoints[SkyVertexCapacity];
extern short skyIndices[SkyVertexCapacity];
extern TexturedPoint skyVertices[SkyVertexCapacity];

int skySubdivisions(int col, int row);
void skyGridPoint(Vec4 *point, int size, float height, int col, int row);
void indexSkyPoint(const Vec4 *point, int slot, int *count);
int splitSkyCell(const Vec4 *corners, int slot, int *count, int divisions);
int mapSkyCell(int layer, int u, int v, int width, int height, int divisions);
void skyGridColor(int size, unsigned *color, unsigned inner, unsigned outer, int col, int row);
void shadeSkyCell(int layer, unsigned *colors, int divisions);
void expandSkyGrid(int count);
void expandSkyRings(int count);
