#include "effect_render.h"
#include "effect_vertices.h"
#include "view.h"
#include "window_lights.h"

extern int effectViewIndex;

void drawStage1Panes(WindowPane *window, int mode)
{
#define WINDOW_STAGE 1
#define BEAMS stage1Panes
#include "window_beam.inl"
}

void drawStage2Beam(StageWindow *window, int index, int mode)
{
#define WINDOW_STAGE 2
#define BEAMS stage2Beams
#include "window_beam.inl"
}

void drawStage3Beam(StageWindow *window, int index, int mode)
{
#define WINDOW_STAGE 3
#define BEAMS stage3Beams
#include "window_beam.inl"
}

void drawStage4Panes(WindowPane *window, int mode)
{
#define WINDOW_STAGE 4
#define BEAMS stage4Panes
#include "window_beam.inl"
}

void drawStage5Beam(StageWindow *window, int index, int mode)
{
#define WINDOW_STAGE 5
#define BEAMS stage5Beams
#include "window_beam.inl"
}

void drawStage6Beam(StageWindow *window, int index, int mode)
{
#define WINDOW_STAGE 6
#define BEAMS stage6Beams
#include "window_beam.inl"
}

void drawStage7Beam(StageWindow *window, int index, int mode)
{
#define WINDOW_STAGE 7
#define BEAMS stage7Beams
#include "window_beam.inl"
}

void drawStage10Beam(StageWindow *window, int index, int mode)
{
#define WINDOW_STAGE 10
#define BEAMS stage10Beams
#include "window_beam.inl"
}

void drawStage26Beam(StageWindow *window, int index, int mode)
{
#define WINDOW_STAGE 26
#define BEAMS stage26Beams
#include "window_beam.inl"
}
