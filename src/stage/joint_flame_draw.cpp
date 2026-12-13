#include "effect_render.h"
#include "effect_vertices.h"
#include "joint_flames.h"
#include "model_draw.h"
#include "screen.h"

void drawBurning(void *task)
{
    JointFlames *burning = (JointFlames *)task;
    int count = 1, i;
    if (!burning->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderBurning(burning, i);
}

void drawKWarp(void *task)
{
    JointFlames *burning = (JointFlames *)task;
    int count = 1, i;
    if ((burning->model->submittedFrame == renderFrame) == 0)
        return;
    if (!burning->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderKWarp(burning, i);
}

void renderBurning(JointFlames *fire, int screen)
#include "joint_flame_draw.inl"

#define WARP
void renderKWarp(JointFlames *fire, int screen)
#include "joint_flame_draw.inl"
