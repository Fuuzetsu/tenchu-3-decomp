#include "mini_map.h"
#include "snowfall.h"
#include "stage_rain.h"

#define INSIDE_ROOM(index, inset) \
    (x >= stage3Rooms[index].minX + inset && x < stage3Rooms[index].maxX - inset && \
     depth >= stage3Rooms[index].minZ + inset && depth < stage3Rooms[index].maxZ - inset && \
     y > stage3Rooms[index].height)

#define IN_PASSAGE(index) \
    (x >= stage3Rooms[index].minX && x < stage3Rooms[index].maxX && \
     depth >= stage3Rooms[index].minZ && depth < stage3Rooms[index].maxZ && \
     y > stage3Rooms[index].height)

// Even when locating a marker, the special visibility tests use player one.
int mapArea(const Vec4 *point)
{
    float depth;
    int i;
    float x, y;
    x = point->x;
    y = point->y;
    depth = point->z;
    switch (currentStage) {
    case 0:
        switch (weatherRegion(0, point)) {
        case 1: return 1;
        case 4: return 2;
        case 2: return 3;
        case 3: return 4;
        case 5: return 5;
        }
        return 1;
    case 1:
        switch (snowRegion(point)) {
        case 2: return 4;
        case 3: return 5;
        case 4: return 3;
        }
        if (depth < -16000.0f)
            return 1;
        return 2;
    case 2:
        if (y > stage2Floors[1].height + 5.0f &&
            (playerActors[0]->lighting.renderFlags & 0x80000000) && !playerActors[0]->usingCamouflage)
            return 1;
        if (y > stage2Floors[2].height + 5.0f) {
            if (x > 4000.0f && depth < -1400.0f)
                return 3;
            return 2;
        }
        return 3;
    case 3:
        if (x > 12000.0f) {
            if (y > stage3Rooms[6].height + 5.0f) {
                if ((playerActors[0]->lighting.renderFlags & 0x80000000) && !playerActors[0]->usingCamouflage)
                    return 7;
                return 6;
            }
            if (y > stage3Rooms[7].height + 5.0f)
                return 8;
            if (y > stage3Rooms[8].height + 5.0f) {
                if ((playerActors[0]->lighting.renderFlags & 0x80000000) &&
                    depth < -4650.0f && !playerActors[0]->usingCamouflage)
                    return 11;
                return 9;
            }
            if (x > 16500.0f)
                return 12;
            return 10;
        }
        if ((playerActors[0]->lighting.renderFlags & 0x80000000) && !playerActors[0]->usingCamouflage) {
            if (x >= 6300.0f && x < 7400.0f && depth >= -5200.0f && depth < -5000.0f)
                return 4;
            if (x >= 6000.0f && x < 6300.0f && depth >= -4800.0f && depth < -3800.0f)
                return 3;
            if (x >= 6900.0f && x < 7200.0f && depth >= -11200.0f && depth < -10700.0f)
                return 5;
        }
        for (i = 0; i < 3; ++i) {
            if (INSIDE_ROOM(i, 10.0f))
                return 2;
        }
        if (INSIDE_ROOM(3, 10.0f))
            return 2;
        if (x >= stage3Rooms[4].minX + 10.0f && x < stage3Rooms[4].maxX - 10.0f &&
            depth >= stage3Rooms[4].minZ + 10.0f && depth < -9550.0f && y > stage3Rooms[4].height)
            return 2;
        if (x >= 5360.0f && x < 6490.0f && depth >= -9550.0f &&
            depth < stage3Rooms[4].maxZ - 10.0f && y > stage3Rooms[4].height)
            return 2;
        if (IN_PASSAGE(9) || IN_PASSAGE(10))
            return 13;
        return 1;
    case 5:
        switch (weatherRegion(5, point)) {
        case 1: return 1;
        case 6: return 2;
        case 2: return 3;
        case 7: return 4;
        case 3: return 5;
        case 8: return 6;
        case 4: return 7;
        case 9: return 8;
        }
        return 9;
    case 6:
        if (x < 6000.0f && depth > -4500.0f && y < -4480.0f)
            return 2;
        return 1;
    case 7:
        if (y > stage7Floors[0].height + 10.0f)
            return 1;
        if (y > stage7Floors[1].height + 10.0f)
            return 2;
        if (y > stage7Floors[2].height + 10.0f)
            return 3;
        return 4;
    case 8:
        if (y < -2400.0f && x < 7750.0f)
            return 2;
        if (x < 3800.0f)
            return 2;
        return 1;
    case 9:
        if (y < -3250.0f)
            return 2;
        if (x > 4400.0f && x < 6400.0f && y < -3000.0f)
            return 2;
        return 1;
    case 15: case 25:
        if (y > -690.0f)
            return 1;
        return 2;
    case 17:
        if ((playerActors[0]->lighting.renderFlags & 0x80000000) && !playerActors[0]->usingCamouflage) {
            if (depth < -4000.0f)
                return 2;
            return 3;
        }
        if (x < 10000.0f)
            return 1;
        return 4;
    case 29:
        if (x > 6000.0f)
            return 1;
        return 2;
    }
    return 0;
}
