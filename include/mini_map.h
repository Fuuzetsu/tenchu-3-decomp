#pragma once

#include "stage.h"

enum { MapMarkerLimit = 30 };

struct MiniMap : Task {
    short open, slide, pulse, unknown26;
    float area;
    short phase, layout, viewport, player;
    WorldItem *markers[MapMarkerLimit];
};

MiniMap *startMiniMaps();
void updateMiniMap(void *task);
void drawMiniMap(void *task);
int mapArea(const Vec4 *point);
void drawMapBackground(MiniMap *display);
void drawMapTile(MiniMap *display, int tile, int dim);
void drawMapPlayers(MiniMap *display);
int mapCoordinates(int *x, int *y, int area, const Vec4 *point, int viewport);
int mapX(const Vec4 *point, float from, float to, float left, float right, int viewport);
int mapY(const Vec4 *point, float from, float to, float bottom, float top, int viewport);
void drawMapPlayer(MiniMap *display, int x, int y, int player);
void drawMapItems(MiniMap *display);
void drawMapItem(MiniMap *display, int x, int y, int index);
void drawMapObjective(MiniMap *display);
void drawObjectiveIcon(MiniMap *display, int x, int y);

struct MapBounds { float minX, maxX, minZ, maxZ; };
struct MapFloor { float minX, maxX, minZ, maxZ, height; };
struct MapRect { short left, right, bottom, top; };
struct MapProjection {
    MapBounds world;
    MapRect pixels;
};

extern MapProjection stage0Map;
extern MapProjection stage1Map;
extern MapFloor stage2Floors[3];
extern MapRect stage2Rects[3];
extern MapBounds stage3MapBounds[2];
extern MapRect stage3Rects[2];
extern MapFloor stage3Rooms[11];
extern MapProjection stage4Map;
extern MapProjection stage5Map;
extern MapProjection stage6Map;
extern MapFloor stage7Floors[4];
extern MapRect stage7Rects[4];
extern MapProjection stage8Map;
extern MapProjection stage9Map;
extern MapProjection stage10Map;
extern MapProjection stage11Map;
extern MapProjection stage12Map;
extern MapProjection stage13Map;
extern MapProjection stage14Map;
extern MapProjection stage15Map;
extern MapProjection stage16Map;
extern MapBounds stage17MapBounds[2];
extern MapRect stage17Rects[2];
extern MapProjection stage29Map;
extern MapProjection stage30Map;

struct MapTile {
    unsigned short layer, u, v;
    unsigned short x, y, width, height;
    unsigned short area, underlay;
};

extern short mapTileCounts[24];
extern MapTile mapTiles[20][28];
