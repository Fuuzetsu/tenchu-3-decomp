#include "camera_control.h"
#include "linkage.h"
#include "screen.h"

struct ViewBox {
    Vec4 min, max;
};

DATA_SECTION ViewBox viewBoxes[2][6] = {};
DATA_SECTION int viewBoxCount = 0;

void clearViewBoxes()
{
    viewBoxCount = 0;
}

int buildViewBoxes(float distance, int count)
{
    struct {
        int views;
        Vec4 center;
        Camera *camera[2];
        Vec4 direction;
        int box;
        float radius;
        int player;
        float step;
    } b;

    b.views = 0;
    b.camera[b.views++] = primaryCamera;
    if (gameFlags & SplitScreen)
        b.camera[b.views++] = secondaryCamera;
    viewBoxCount = count;
    b.step = distance / (count * 2.0f);
    for (b.player = 0; b.player < b.views; ++b.player) {
        subtractVector(&b.direction, &b.camera[b.player]->target, &b.camera[b.player]->eye);
        normalizeXYZ(&b.direction);
        for (b.box = 0; b.box < viewBoxCount; ++b.box) {
            b.radius = (b.box + 1) * b.step;
            offsetAlong(&b.center, &b.camera[b.player]->eye, &b.direction, b.radius);
            viewBoxes[b.player][b.box].min.x = b.center.x - b.radius;
            viewBoxes[b.player][b.box].min.y = b.center.y - b.radius;
            viewBoxes[b.player][b.box].min.z = b.center.z - b.radius;
            viewBoxes[b.player][b.box].min.w = 1.0f;
            viewBoxes[b.player][b.box].max.x = b.center.x + b.radius;
            viewBoxes[b.player][b.box].max.y = b.center.y + b.radius;
            viewBoxes[b.player][b.box].max.z = b.center.z + b.radius;
            viewBoxes[b.player][b.box].max.w = 1.0f;
        }
    }
    return 0;
}

#define INSIDE(box) (point->y > (box).min.y && point->y < (box).max.y && \
                     point->x > (box).min.x && point->x < (box).max.x && \
                     point->z > (box).min.z && point->z < (box).max.z)

// Negative player numbers search both views, nearest box first.
int viewBoxIndex(int player, const Vec4 *point)
{
    int i, view;
    if (player > -1) {
        for (i = 0; i < viewBoxCount; ++i) {
            if (INSIDE(viewBoxes[player][i]))
                return i + 1;
        }
    } else {
        for (i = 0; i < viewBoxCount; ++i) {
            for (view = 0; view < 2; ++view) {
                if (INSIDE(viewBoxes[view][i]))
                    return i + 1;
            }
        }
    }
    return 0;
}
