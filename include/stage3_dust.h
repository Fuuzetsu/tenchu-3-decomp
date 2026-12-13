#pragma once

#include "stage.h"

struct Stage3DustGroup {
    Vec4 position[4], velocity[4];
    unsigned char life[4], tile[4], puffTimer, pointTimer;
    Vec4 point[4], step[4];
    unsigned char pointLife[4];
};

struct Stage3Dust : Task {
    Stage3DustGroup *groups;
};

extern Vec4 stage3DustSites[2];
void createStage3Dust();
void updateStage3Dust(void *data);
void drawStage3Dust(void *data);
