#include "screen.h"
#include "spotlight.h"
#include "thunder.h"
#include "waterfall.h"
#include "window_lights.h"

extern int effectViewIndex;

Task *startWindowLights()
{
    Task *task = 0;
    switch (currentStage) {
    case 1:
        task = startStage1Windows();
        break;
    case 2:
        task = createTask(updateStage2Windows, 23000, sizeof(StageWindow), "winlt");
        if (task) {
            task->alternate = drawStage2Windows;
            task->group = 17;
            ((StageWindow *)task)->flash = 0;
            ((StageWindow *)task)->u = 0;
            ((StageWindow *)task)->v = 0;
            ((StageWindow *)task)->streak = 0;
        }
        break;
    case 3:
        task = startStage3Windows();
        break;
    case 4:
        task = startStage4Windows();
        break;
    case 5:
        task = startStage5Windows();
        break;
    case 6:
        task = startStage6Windows();
        break;
    case 7:
        task = startStage7Windows();
        break;
    case 10:
        task = startStage10Windows();
        break;
    case 26:
        task = startStage26Windows();
        break;
    }
    activeWindow = task;
    return activeWindow;
}

#define WINDOW_STAGE 2
#define START_WINDOWS startStage2Windows
#define UPDATE_WINDOWS updateStage2Windows
#define DRAW_WINDOWS drawStage2Windows
#define BEAMS stage2Beams
#define DRAW_BEAM drawStage2Beam
#include "window_sequence.inl"

#define WINDOW_STAGE 3
#define START_WINDOWS startStage3Windows
#define UPDATE_WINDOWS updateStage3Windows
#define DRAW_WINDOWS drawStage3Windows
#define BEAMS stage3Beams
#define DRAW_BEAM drawStage3Beam
#include "window_sequence.inl"

#define WINDOW_STAGE 5
#define START_WINDOWS startStage5Windows
#define UPDATE_WINDOWS updateStage5Windows
#define DRAW_WINDOWS drawStage5Windows
#define BEAMS stage5Beams
#define DRAW_BEAM drawStage5Beam
#include "window_sequence.inl"

#define WINDOW_STAGE 6
#define START_WINDOWS startStage6Windows
#define UPDATE_WINDOWS updateStage6Windows
#define DRAW_WINDOWS drawStage6Windows
#define BEAMS stage6Beams
#define DRAW_BEAM drawStage6Beam
#include "window_sequence.inl"

#define WINDOW_STAGE 7
#define START_WINDOWS startStage7Windows
#define UPDATE_WINDOWS updateStage7Windows
#define DRAW_WINDOWS drawStage7Windows
#define BEAMS stage7Beams
#define DRAW_BEAM drawStage7Beam
#include "window_sequence.inl"

#define WINDOW_STAGE 10
#define START_WINDOWS startStage10Windows
#define UPDATE_WINDOWS updateStage10Windows
#define DRAW_WINDOWS drawStage10Windows
#define BEAMS stage10Beams
#define DRAW_BEAM drawStage10Beam
#include "window_sequence.inl"

#define WINDOW_STAGE 26
#define START_WINDOWS startStage26Windows
#define UPDATE_WINDOWS updateStage26Windows
#define DRAW_WINDOWS drawStage26Windows
#define BEAMS stage26Beams
#define DRAW_BEAM drawStage26Beam
#include "window_sequence.inl"

WindowPane *startStage1Windows()
{
    WindowPane *window = (WindowPane *)createTask(updateStage1Windows, 23000, sizeof(WindowPane), "winlt");
    if (window) {
        window->alternate = drawStage1Windows;
        window->group = 17;
        window->u = 0;
        window->v = 0;
    }
    return window;
}

void updateStage1Windows(void *data)
{
    WindowPane *window = (WindowPane *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
#define WINDOW_STAGE 1
#include "window_scroll.inl"
#undef WINDOW_STAGE
    drawStage1Windows(data);
}

void drawStage1Windows(void *data)
{
    WindowPane *window = (WindowPane *)data;
    drawStage1Panes(window, 0);
}

WindowPane *startStage4Windows()
{
    WindowPane *window;
    Vec4 origin;
    origin.x = 10000;
    origin.y = 0;
    origin.z = 0;
    origin.w = 1;
    window = (WindowPane *)createTask(updateStage4Windows, 23000, sizeof(WindowPane), "winlt");
    if (window) {
        window->areaMask = stage4EffectMask(&origin);
        window->alternate = drawStage4Windows;
        window->group = 17;
        window->u = 0;
        window->v = 0;
    }
    return window;
}

void updateStage4Windows(void *data)
{
    WindowPane *window = (WindowPane *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
#define WINDOW_STAGE 4
#include "window_scroll.inl"
#undef WINDOW_STAGE
    drawStage4Windows(data);
}

void drawStage4Windows(void *data)
{
    WindowPane *window = (WindowPane *)data;
    if (missionFlags & 1)
        return;
    if (!effectMaskActive(window->areaMask))
        return;
    drawStage4Panes(window, 0);
}
