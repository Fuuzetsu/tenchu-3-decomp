#pragma once

#include "stage.h"

struct ChangeCloud : Task {
    Vec4 center, position[30], velocity[30];
    float size[30];
    short tile[30];
    unsigned char alpha[30];
    short remaining[30], expansion, life, phase[30];
};

void updateChangeCloud(void *task);
void drawChangeCloud(void *task);
void renderChangeCloud(ChangeCloud *cloud, int screen);
