#pragma once

#include "game_math.h"
#include "task.h"

// The stage and item room tasks share one pointer. Stages 1 and 4
// use individual flat panes in place of eight-point shafts of light.
extern Task *activeWindow;
Task *startWindowLights();

struct StageWindow : Task {
    short flash;
    float u, v, streak;
};

struct WindowPane : Task {
    float u, v;
    unsigned areaMask;
};

struct WindowPoint {
    float x, y, z;
};

extern Vec4 stage1Panes[9][4];
extern WindowPoint stage2Beams[41][8];
extern WindowPoint stage3Beams[1][8];
extern Vec4 stage3SpotAxes[5][2];
extern float stage3SpotRadii[5][2];
extern Vec4 stage4Panes[8][4];
extern WindowPoint stage5Beams[26][8];
extern WindowPoint stage6Beams[16][8];
extern WindowPoint stage7Beams[28][8];
extern WindowPoint stage10Beams[1][8];
extern WindowPoint stage26Beams[6][8];

WindowPane *startStage1Windows();
void updateStage1Windows(void *data);
void drawStage1Windows(void *data);
void drawStage1Panes(WindowPane *window, int mode);

void updateStage2Windows(void *data);
void drawStage2Windows(void *data);
void drawStage2Beam(StageWindow *window, int index, int mode);

StageWindow *startStage3Windows();
void updateStage3Windows(void *data);
void drawStage3Windows(void *data);
void drawStage3Beam(StageWindow *window, int index, int mode);

WindowPane *startStage4Windows();
void updateStage4Windows(void *data);
void drawStage4Windows(void *data);
void drawStage4Panes(WindowPane *window, int mode);

StageWindow *startStage5Windows();
void updateStage5Windows(void *data);
void drawStage5Windows(void *data);
void drawStage5Beam(StageWindow *window, int index, int mode);

StageWindow *startStage6Windows();
void updateStage6Windows(void *data);
void drawStage6Windows(void *data);
void drawStage6Beam(StageWindow *window, int index, int mode);

StageWindow *startStage7Windows();
void updateStage7Windows(void *data);
void drawStage7Windows(void *data);
void drawStage7Beam(StageWindow *window, int index, int mode);

StageWindow *startStage10Windows();
void updateStage10Windows(void *data);
void drawStage10Windows(void *data);
void drawStage10Beam(StageWindow *window, int index, int mode);

StageWindow *startStage26Windows();
void updateStage26Windows(void *data);
void drawStage26Windows(void *data);
void drawStage26Beam(StageWindow *window, int index, int mode);
