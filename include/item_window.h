#pragma once

#include "task.h"

struct ItemWindow : Task {
    short closing, unknown22;
    float u, v;
    int unknown2c;
};

struct WindowPoint {
    float x, y, z;
};

extern ItemWindow *itemWindow;
extern WindowPoint windowBeams[10][8];

ItemWindow *startItemWindow();
void stopItemWindow(ItemWindow *window);
void updateItemWindow(void *data);
void drawItemWindow(void *data);
void drawWindowBeam(ItemWindow *window, int index, int mode);
