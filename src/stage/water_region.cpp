#include "linkage.h"
#include "stage.h"
#include "surface_effects.h"
#include "terrain.h"

struct WaterBounds {
    float left, right, back, front;
};

DATA_SECTION WaterBounds stage4Shallows[2] = {
    {13000, 14800, -12400, -9100},
    {12600, 13000, -12400, -11650}
};

#define INSIDE(left, right, back, front) \
    (p->x >= (left) && p->x < (right) && p->z >= (back) && p->z < (front))

#define SURFACE(level) \
    if (height) \
        *height = (level); \
    return 1

// The return value also distinguishes shallow ground from a ripple site.
// Stage 28 checks the same bounds but suppresses the positive result.
#define STAGE_ZERO(result) \
    if (INSIDE(9000, 11000, -7500, -5600)) { \
        if (height && (p->y > -20 || p->y < -700)) \
            *height = -20; \
        return result; \
    } \
    if (INSIDE(12050, 12750, -7200, -6350) && p->y > -500) \
        return 0; \
    if (p->y < terrainHeight(p) - 20) \
        return -1; \
    return result

int waterRegion(const Vec4 *p, float *height)
{
    int i;
    switch (currentStage) {
    case 0: case 16:
        STAGE_ZERO(1);
    case 28:
        STAGE_ZERO(-1);
    case 1:
        if (INSIDE(7050, 8250, -23850, -22500)) {
            SURFACE(-889);
        }
        if (INSIDE(6600, 7800, -21400, -14100)) {
            SURFACE(-1123);
        }
        if (INSIDE(6600, 7300, -21750, -21400)) {
            SURFACE(-1123);
        }
        break;
    case 3:
        if (INSIDE(5541, 6510, -2782, -1824)) {
            if (p->y < -1070)
                return 0;
            SURFACE(-1020);
        }
        if (INSIDE(-292, 822, -12016, -6913)) {
            if (p->y < -251)
                return 0;
            SURFACE(-201);
        }
        if (INSIDE(822, 7878, -12016, -11137)) {
            if (p->y < -251)
                return 0;
            SURFACE(-201);
        }
        break;
    case 4:
        if (INSIDE(1200, 4800, -19500, -16950)) {
            SURFACE(-5330);
        }
        if (INSIDE(10466, 12610, -7855, -5711)) {
            SURFACE(-3568);
        }
        if (INSIDE(13600, 14450, -8250, -7800)) {
            if (p->y < -2910)
                return 0;
            SURFACE(-2860);
        }
        if (INSIDE(14500, 15200, -8900, -8500)) {
            if (p->y < -2937)
                return 0;
            SURFACE(-2887);
        }
        for (i = 0; i < 2; ++i) {
            if (stage4Shallows[i].left <= p->x && p->x < stage4Shallows[i].right &&
                stage4Shallows[i].back <= p->z && p->z < stage4Shallows[i].front) {
                if (p->y < terrainHeight(p) - 50)
                    return 0;
                return -1;
            }
        }
        break;
    case 5:
        if (INSIDE(0, 1498, -14699, -13400)) {
            if (p->y < -683)
                return 0;
            SURFACE(-633);
        }
        break;
    case 7:
        if (INSIDE(2165, 2535, -6750, -4350)) {
            SURFACE(-325);
        }
        if (INSIDE(3665, 4035, -6750, -4350)) {
            SURFACE(-325);
        }
        break;
    case 29:
        if (p->x > 6000) {
            if (INSIDE(11800, 12000, -3350, -1550) && p->y > -1250) {
                SURFACE(-1230);
            }
            if (INSIDE(7750, 12000, -3650, -3350) && p->y > -1250) {
                SURFACE(-1230);
            }
            if (INSIDE(9000, 9800, -3350, -250) && p->y >= -1050 && p->y < -1000) {
                SURFACE(-1060);
            }
            if (INSIDE(8400, 8600, -2700, -2250) && p->y > -450) {
                SURFACE(-460);
            }
        } else {
            if (INSIDE(2750, 3000, -5850, -5000) && p->y > -1250) {
                SURFACE(-1230);
            }
            if (INSIDE(2750, 3550, -5000, -4750) && p->y > -1250) {
                SURFACE(-1230);
            }
            if (INSIDE(3300, 3600, -4000, -3200) && p->y > -1250) {
                SURFACE(-1230);
            }
            if (INSIDE(2700, 3300, -3450, -3200) && p->y > -1250) {
                SURFACE(-1230);
            }
        }
    }
    return 0;
}

#undef STAGE_ZERO
#undef SURFACE
#undef INSIDE
