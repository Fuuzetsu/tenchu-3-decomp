#pragma once

#include "task.h"
#include "game_math.h"

struct Moon : Task {
    unsigned short phase;
    unsigned char unknown22[6];
    float radius;
    int enabled;
    struct Camera *camera;
    struct ViewState *view;
    Vec4 position;
    unsigned char unknown48[0xb8];
    short u0, v0, u1, v1;
    unsigned color, texture;
    unsigned char unknown110[0x10];
};

extern int moonActive;
void updateStage30Moon(void *task);
void updateStage13Moon(void *task);
