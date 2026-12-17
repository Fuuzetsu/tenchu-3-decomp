#include "mini_map.h"
#include "controller.h"
#include "projection.h"
#include "view.h"

// Map bounds are in world X/Z. Output is in sixteenths of a pixel.
// The full-screen map is 320 pixels wide and each local half uses 256.
int mapX(const Vec4 *point, float from, float to, float left, float right, int viewport)
{
    float x;
    if (isSessionConnected())
        x = ((point->x - from) / (to - from) * (right - left) + left) * 1.25f;
    else if (!viewport)
        x = ((point->x - from) / (to - from) * (right - left) + left) * 1.25f;
    else
        x = ((point->x - from) / (to - from) * (right - left) + left) * 1.0f;
    return fixedCoordinate(x);
}

int mapY(const Vec4 *point, float from, float to, float bottom, float top, int viewport)
{
    float y;
    if (isSessionConnected()) {
        y = ((point->z - from) / (to - from) * (top - bottom) + bottom) * 1.25f;
        y = viewports[viewport].scaleY * 2.0f * y;
    } else if (!viewport) {
        y = ((point->z - from) / (to - from) * (top - bottom) + bottom) * 1.25f;
        y = viewports[viewport].scaleY * 2.0f * y;
    } else {
        y = ((point->z - from) / (to - from) * (top - bottom) + bottom) * 1.0f;
        y = viewports[viewport].scaleY * 2.0f * y;
    }
    return fixedCoordinate(y) >> 1;
}

#define MAP_POINT(bounds, rect) \
    *x = mapX(point, bounds.minX, bounds.maxX, (float)rect.left, (float)rect.right, viewport); \
    *y = mapY(point, bounds.minZ, bounds.maxZ, (float)rect.bottom, (float)rect.top, viewport); \
    return 1
#define PROJECT(layout) MAP_POINT(layout.world, layout.pixels)

int mapCoordinates(int *x, int *y, int area, const Vec4 *point, int viewport)
{
    switch (currentStage) {
    case 0: PROJECT(stage0Map);
    case 1: PROJECT(stage1Map);
    case 2:
        --area;
        MAP_POINT(stage2Floors[area], stage2Rects[area]);
    case 3:
        if (area <= 5 || area == 13)
            area = 0;
        else
            area = 1;
        MAP_POINT(stage3MapBounds[area], stage3Rects[area]);
    case 4: PROJECT(stage4Map);
    case 5: PROJECT(stage5Map);
    case 6: PROJECT(stage6Map);
    case 7:
        --area;
        MAP_POINT(stage7Floors[area], stage7Rects[area]);
    case 8: PROJECT(stage8Map);
    case 9: PROJECT(stage9Map);
    case 10: case 20: PROJECT(stage10Map);
    case 11: case 21: PROJECT(stage11Map);
    case 12: case 22: PROJECT(stage12Map);
    case 13: case 23: PROJECT(stage13Map);
    case 14: case 24: PROJECT(stage14Map);
    case 15: case 25: PROJECT(stage15Map);
    case 17:
        if (area <= 3)
            area = 0;
        else
            area = 1;
        MAP_POINT(stage17MapBounds[area], stage17Rects[area]);
    case 29: PROJECT(stage29Map);
    case 30: PROJECT(stage30Map);
    }
    if (currentStage == 16 || currentStage == 28) {
        PROJECT(stage16Map);
    }
    return 0;
}
