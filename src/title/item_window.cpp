#include "effect_render.h"
#include "effect_vertices.h"
#include "game_state.h"
#include "item_window.h"
#include "linkage.h"
#include "stage.h"
#include "view.h"

DATA_SECTION Task *activeWindow = 0;

// Each slat has four edges. Each pair of points runs from the window
// at Z=300 to the projected end of the light on the room surfaces.
#define WINDOW_BEAM(left, right)                        \
    { {left, -251, 300}, {left, -176, 59},              \
      {left, -155, 300}, {left, -81, 197},              \
      {right, -155, 300}, {right, -81, 197},            \
      {right, -251, 300}, {right, -176, 59} }

DATA_SECTION WindowPoint windowBeams[10][8] = {
    WINDOW_BEAM(82, 95), WINDOW_BEAM(63, 76), WINDOW_BEAM(43, 56),
    WINDOW_BEAM(23, 35), WINDOW_BEAM(4, 16), WINDOW_BEAM(-15, -3),
    WINDOW_BEAM(-35, -23), WINDOW_BEAM(-56, -44), WINDOW_BEAM(-76, -64),
    WINDOW_BEAM(-95, -83)
};

ItemWindow *startItemWindow()
{
    ItemWindow *window = (ItemWindow *)createTask(updateItemWindow, 23000, sizeof(ItemWindow), "winlt");
    if (window) {
        window->alternate = drawItemWindow;
        window->group = 17;
        window->closing = 0;
        window->u = 0;
        window->v = 0;
    }
    activeWindow = window;
    return (ItemWindow *)activeWindow;
}

void stopItemWindow(ItemWindow *window)
{
    window->closing = 1;
}

void updateItemWindow(void *data)
{
    ItemWindow *window = (ItemWindow *)data;
    if (stageSignals & 1 || window->closing) {
        activeWindow = 0;
        destroyTask((Task *)data);
        return;
    }
    window->u += 0.01f;
    if (window->u >= 64)
        window->u -= 64;
    window->v -= 0.1f;
    if (window->v <= 0)
        window->v += 64;
    drawItemWindow(data);
}

void drawItemWindow(void *data)
{
    ItemWindow *window = (ItemWindow *)data;
    int i;
    Vec4 base;
    if (missionFlags & 1)
        return;
    for (i = 0; i < 10; ++i) {
        base.x = windowBeams[i][3].x;
        base.y = windowBeams[i][3].y;
        base.z = windowBeams[i][3].z;
        base.w = 1;
        drawWindowBeam(window, i, 0);
    }
}

void drawWindowBeam(ItemWindow *window, int index, int mode)
{
#define ITEM_ROOM
#define WINDOW_STAGE 0
#define BEAMS windowBeams
#include "../draw/window_beam.inl"
#undef ITEM_ROOM
}
