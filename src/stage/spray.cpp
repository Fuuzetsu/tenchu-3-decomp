#include "screen.h"
#include "stage.h"
#include "stage_ripple.h"

extern int effectViewIndex;

void createStandingSpray(const Vec4 *position)
{
    WaterSpray *spray = (WaterSpray *)createTask(updateStandingSpray, 23000, sizeof(WaterSpray), "sibuki");
    int i;
    if (spray) {
        spray->alternate = drawStandingSpray;
        spray->group = 17;
        copyVector(&spray->center, position);
        spray->region = (short)waterRegion(&spray->center, &spray->center.y);
        if (spray->region) {
            spray->life[0] = 25;
            for (i = 1; i < 4; ++i)
                spray->life[i] = (short)(randomBelow(10) + 25);
        } else {
            for (i = 0; i < 4; ++i)
                spray->life[i] = 0;
        }
        spray->phase = 0;
    }
}

void createWaterSpray(Vec4 *position, int spread)
{
    WaterSpray *spray;
    switch (currentStage) {
    case 0: case 1: case 3: case 4: case 5: case 7:
    case 12: case 16: case 26: case 28: case 29:
        spray = (WaterSpray *)createTask(updateWaterSpray, 23000, sizeof(WaterSpray), "sibuki");
        if (spray) {
            spray->alternate = drawWaterSpray;
            spray->group = 17;
            position->w = 1;
            copyVector(&spray->center, position);
            spray->spread = (short)spread;
            spray->region = (short)waterRegion(&spray->center, &spray->center.y);
            if (spray->region)
                spray->life[0] = 25;
            else
                spray->life[0] = 0;
            spray->phase = 0;
        }
    }
}

void createFineSpray(const Vec4 *position)
{
    WaterSpray *spray;
    switch (currentStage) {
    case 0: case 1: case 3: case 4: case 5:
    case 12: case 16: case 26: case 28: case 29:
        spray = (WaterSpray *)createTask(updateFineSpray, 23000, sizeof(WaterSpray), "sibuki");
        if (spray) {
            spray->alternate = drawWaterSpray;
            spray->group = 17;
            copyVector(&spray->center, position);
            if (currentStage == 5)
                spray->region = (short)waterRegion(&spray->center, &spray->center.y);
            else
                spray->region = (short)waterRegion(&spray->center, 0);
            if (spray->region)
                spray->life[0] = 25;
            else
                spray->life[0] = 0;
            spray->phase = 0;
        }
    }
}

void drawStandingSpray(void *task)
{
    WaterSpray *spray = (WaterSpray *)task;
    int i, numScreens = 1, screen;
    if (!spray->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        for (i = 0; i < 4; ++i) {
            if (spray->life[i] <= 25) {
                if (i % 2)
                    renderStandingSpray(spray, i, 0);
                else
                    renderStandingSpray(spray, i, 2);
            }
        }
    }
}

void drawWaterSpray(void *task)
{
    WaterSpray *spray = (WaterSpray *)task;
    int i, numScreens = 1, screen;
    if (!spray->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        for (i = 0; i < 4; ++i) {
            if (spray->life[i] <= 25)
                renderWaterSpray(spray, i);
        }
    }
}
