#include "mini_map.h"
#include "linkage.h"
#include "projection.h"
#include "stage_resources.h"
#include "view.h"

struct MapObjective {
    short x, y;
    short area, untilEvent;
};

struct ObjectiveTrigger {
    short area, event;
};

// Two candidate points per character. Zero allows any area or event.
#define NONE {0, 0, -1, 0}
DATA_SECTION MapObjective mapObjectives[13][3][2] = {
    { // Stage 0
        {{213, 142, 0, 0}, NONE},
        {{198, 134, 0, 0}, NONE},
        {{198, 134, 0, 1}, {63, 161, 0, 99}},
    },
    { // Stage 1
        {{184, 46, 0, 0}, NONE},
        {{184, 46, 0, 0}, NONE},
        {NONE, NONE},
    },
    { // Stage 2
        {{128, 119, 2, 2}, {155, 48, 2, 99}},
        {{155, 48, 2, 0}, NONE},
        {{155, 48, 2, 0}, NONE},
    },
    { // Stage 3
        {{83, 71, 8, 0}, NONE},
        {{83, 71, 8, 2}, {136, 112, 8, 99}},
        {{83, 71, 8, 0}, NONE},
    },
    { // Stage 4
        {{175, 49, 0, 0}, NONE},
        {{161, 88, 0, 1}, {185, 35, 0, 99}},
        {{185, 35, 0, 0}, NONE},
    },
    { // Stage 5
        {{90, 93, 0, 0}, NONE},
        {{135, 81, 0, 0}, NONE},
        {{135, 81, 0, 0}, NONE},
    },
    { // Stage 6
        {{79, 68, 0, 0}, NONE},
        {{79, 68, 0, 0}, NONE},
        {{86, 123, 0, 0}, NONE},
    },
    { // Stage 7
        {{152, 59, 4, 0}, NONE},
        {{155, 181, 1, 0}, NONE},
        {NONE, NONE},
    },
    { // Stage 8
        {{90, 163, 0, 0}, NONE},
        {{90, 163, 0, 0}, NONE},
        {NONE, NONE},
    },
    { // Stage 9
        {{61, 62, 0, 0}, NONE},
        {{61, 62, 0, 0}, NONE},
        {NONE, NONE},
    },
    { // Stage 17
        {{128, 150, 4, 0}, NONE},
        {NONE, NONE},
        {NONE, NONE},
    },
    { // Stage 29
        {{999, 999, 2, 1}, {64, 144, 2, 99}},
        {{120, 119, 1, 2}, {64, 144, 2, 99}},
        {{120, 119, 1, 1}, {64, 144, 2, 99}},
    },
    { // Stage 30
        {NONE, NONE},
        {{87, 77, 0, 0}, NONE},
        {{87, 77, 0, 0}, NONE},
    },
};

DATA_SECTION Vec4 stage28Targets[3] = {
    {10440, 0, -4110}, {13392, 0, -3725}, {13400, 0, -4880}
};
DATA_SECTION ObjectiveTrigger stage28Triggers[3] = {{0, 1}, {0, 2}, {0, 3}};

#define OBJECTIVE mapObjectives[group][stageLayout][i]
#define PROJECT_TARGET(axis, low, high, start, end) \
    (int)((stage28Targets[i].axis - stage16Map.world.low) / (stage16Map.world.high - stage16Map.world.low) * \
          (stage16Map.pixels.end - stage16Map.pixels.start) + stage16Map.pixels.start)

void drawMapObjective(MiniMap *display)
{
    short area, event, active = 0, group;
    int i, x, y;
    if (display->layout > 9 && display->layout != 17 && display->layout < 18)
        return;
    if (display->layout == 18) {
        for (i = 0; i < 3; ++i) {
            group = display->layout;
            area = stage28Triggers[i].area;
            event = stage28Triggers[i].event;
            if (area >= 0) {
                if (area > 0 && area != display->area)
                    continue;
                if (event == stageEventIndex) {
                    x = PROJECT_TARGET(x, minX, maxX, left, right);
                    y = PROJECT_TARGET(z, minZ, maxZ, bottom, top);
                    active = 1;
                    break;
                }
            }
        }
    } else {
        for (i = 0; i < 2; ++i) {
            group = display->layout;
            if (group == 17)
                group = 10;
            if (group == 19)
                group = 11;
            if (group == 20)
                group = 12;
            x = OBJECTIVE.x;
            y = OBJECTIVE.y;
            area = OBJECTIVE.area;
            event = OBJECTIVE.untilEvent;
            if (area >= 0) {
                if (area > 0 && area != display->area)
                    continue;
                if (event) {
                    if (event > stageEventIndex) {
                        active = 1;
                        break;
                    }
                } else {
                    active = 1;
                    break;
                }
            }
        }
    }
    if (active) {
        if (!display->viewport) {
            x = fixedCoordinate(x * 320.0f / 256.0f);
            y = fixedCoordinate(y * 320.0f / 256.0f * viewports[display->viewport].scaleY);
        } else {
            x = fixedCoordinate(x * 256.0f / 256.0f);
            y = fixedCoordinate(y * 256.0f / 256.0f * viewports[display->viewport].scaleY);
        }
        drawObjectiveIcon(display, x, y);
    }
}
