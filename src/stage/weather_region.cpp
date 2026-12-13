#include "stage.h"
#include "stage_rain.h"
#include "stage_resources.h"

int weatherRegion(int stage, const Vec4 *point)
{
    float x = FLOAT_COMPONENT(point->x);
    float y = FLOAT_COMPONENT(point->y);
    float z = FLOAT_COMPONENT(point->z);
    if (stage != currentStage)
        return -1;
    switch (stage) {
    case 0:
        if (x < 4500 && z < -6900)
            return 1;
        if (x < 8350 && z >= -4700)
            return 2;
        if (x >= 8400 && x < 9700 && z >= -7500 && z < -3000)
            return 5;
        if (x >= 2450 && x < 3350 && z >= -7500 && z < -4700)
            return 4;
        return 3;
    case 5:
        if (x < 3900 && z >= -5300)
            return 1;
        if (x >= 3900 && z >= -2350)
            return 6;
        if (x >= 4900 && z >= -6600 && z < -2350 && y < -890)
            return 2;
        if (x >= 6500 && z >= -7750 && z < -5550)
            return 7;
        if (x >= 7500 && x < 9400 && z >= -10700 && z < -7750)
            return 3;
        if (x >= 7400 && z >= -12250)
            return 8;
        if ((x >= 5800 && z < -12250) ||
            (x >= 5400 && x < 5800 && z < -13300))
            return 4;
        if ((x >= 5400 && x < 5800 && z >= -13300 && z < -12100) ||
            (x < 5400 && z < -10600))
            return 9;
        if (x < 4850 && z >= -10600 && z < -5300)
            return 5;
        return 5;
    }
    return -1;
}

void limitRainCount(int *count, const Vec4 *point)
{
    switch (weatherRegion(0, point)) {
    case 1:
        *count /= 3;
        break;
    case 2:
        if (stageLayout == 1)
            *count = 0;
        break;
    case 3:
        if (stageLayout == 1)
            *count = 0;
        else
            *count /= 2;
        break;
    }
}
