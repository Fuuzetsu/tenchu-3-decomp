#pragma once

#include "stage_props.h"

struct Moon : Task {
    unsigned short phase;
    unsigned char unknown22[6];
    float radius;
    unsigned char unknown2c[12];
    Vec4 position;
    unsigned char unknown48[0xd8];
};

extern int moonActive;
void updateStage30Moon(void *task);
void createHangingProps();
void selectStage30View(signed char area);
