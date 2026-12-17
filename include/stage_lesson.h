#pragma once

#include "sprite.h"
#include "task.h"

struct StageLesson : Task {
    int *done;
    unsigned char unknown24[8];
    int finished, phase;
    unsigned char unknown34[10];
    short lesson, page, pages;
    short unknown44;
    signed char visible;
    unsigned char unknown47[17];
    SpritePacket image, prompt;
};

StageLesson *startStageLesson(int *done, short lesson);
void updateStageLesson(void *data);
void drawLessonBars();
