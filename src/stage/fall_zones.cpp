#include "stage.h"
#include "stage_callbacks.h"

int stage1FallZone(const Vec4 *position, int layer)
{
    signed char area = stageArea(position, 0);
    switch (area) {
    case 40:
        if (position->y > -1600.0f)
            return 1;
        break;
    case 34: case 43:
        if (position->y > -400.0f)
            return 1;
        break;
    }
    return 0;
}

int stage2FallZone(const Vec4 *position, int layer)
{
    if (layer == 2) {
        signed char area = stageArea(position, 2);
        if (area == 25 || area == 6 || area == 109 || area == 10) {
            if (position->y > -450.0f)
                return 1;
        } else if (area == 26 || area == 11) {
            if (position->y > -120.0f)
                return 1;
        }
    }
    return 0;
}

// Positive Y runs downward. Equal heights are safe.
#define FALL_BELOW(height) if (position->y > (height)) return 1; break

int stage4FallZone(const Vec4 *position, int layer)
{
    int area = stageArea(position, 0);
    switch (area) {
    case 25: FALL_BELOW(-4500.0f);
    case 26: FALL_BELOW(-4500.0f);
    case 27: FALL_BELOW(-5000.0f);
    case 28: FALL_BELOW(-5000.0f);
    case 8: case 29: FALL_BELOW(-3100.0f);
    case 30: FALL_BELOW(-2900.0f);
    case 5: case 31: FALL_BELOW(-4600.0f);
    case 32: FALL_BELOW(-4900.0f);
    case 33: FALL_BELOW(-4400.0f);
    }
    return 0;
}

int stage6FallZone(const Vec4 *position, int layer)
{
    switch (stageArea(position, 1)) {
    case 25: FALL_BELOW(-1000.0f);
    case 26: FALL_BELOW(-900.0f);
    case 27: FALL_BELOW(-1000.0f);
    case 28: FALL_BELOW(-1500.0f);
    case 29: FALL_BELOW(-2200.0f);
    case 30: FALL_BELOW(-2000.0f);
    case 31: FALL_BELOW(-2000.0f);
    case 32: FALL_BELOW(-2000.0f);
    }
    return 0;
}

signed char stage7AreaAt(const Vec4 *position)
{
    return stageArea(position, stage7Floor(position));
}

int stage7FallZone(const Vec4 *position, int layer)
{
    signed char area = stage7AreaAt(position);
    switch (area) {
    case 80: FALL_BELOW(-330.0f);
    case 81: FALL_BELOW(-330.0f);
    case 82: FALL_BELOW(-330.0f);
    case 83: FALL_BELOW(-1490.0f);
    case 84: FALL_BELOW(-1370.0f);
    case 87: FALL_BELOW(-4200.0f);
    case 90: FALL_BELOW(-3400.0f);
    }
    return 0;
}

int stage8FallZone(const Vec4 *position, int layer)
{
    switch (stageArea(position, 0)) {
    case 25: FALL_BELOW(-2800.0f);
    }
    return 0;
}

int stage9FallZone(const Vec4 *position, int layer)
{
    switch (stageArea(position, 0)) {
    case 25: FALL_BELOW(-100.0f);
    case 26: FALL_BELOW(-1900.0f);
    case 20: case 21: case 27: FALL_BELOW(-3000.0f);
    }
    return 0;
}
#undef FALL_BELOW

int stage30FallZone(const Vec4 *position, int layer)
{
    if (position->y > -600.0f)
        return 1;
    return 0;
}
