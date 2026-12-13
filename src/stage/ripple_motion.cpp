#include "screen.h"
#include "stage.h"
#include "stage_ripple.h"

extern int effectViewIndex;

#define EXPAND_RING(step) \
    effect->edge[0].x += step; \
    effect->edge[1].z += step; \
    effect->edge[2].z -= step; \
    effect->edge[3].x -= step

void updateStageRipple(void *task)
{
    StageRipple *effect = (StageRipple *)task;
    int edge;
    if ((stageSignals & EndStage) || !effect->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (effect->phase) {
    case 0:
        for (edge = 0; edge < 4; ++edge)
            copyVector(&effect->edge[edge], &effect->center);
        EXPAND_RING(16);
        effect->alpha = 80;
        effect->crossfade = 0;
        ++effect->phase;
        break;
    case 1:
        EXPAND_RING(4);
        if (effect->life > 30) {
            effect->alpha -= 8;
            effect->crossfade += 6;
        } else if (effect->life <= 30 && effect->life > 20) {
            effect->alpha += 4;
            effect->crossfade -= 6;
        } else if (effect->life <= 20 && effect->life > 10) {
            effect->alpha -= 4;
            effect->crossfade += 2;
        } else {
            effect->alpha = 0;
            effect->crossfade -= 1;
        }
        drawStageRipple(task);
        --effect->life;
    }
}

void updateWideRipple(void *task)
{
    StageRipple *effect = (StageRipple *)task;
    int edge;
    if ((stageSignals & EndStage) || !effect->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (effect->phase) {
    case 0:
        for (edge = 0; edge < 4; ++edge)
            copyVector(&effect->edge[edge], &effect->center);
        EXPAND_RING(60);
        effect->alpha = 80;
        ++effect->phase;
        break;
    case 1:
        EXPAND_RING(5);
        if (effect->alpha >= 40)
            effect->alpha -= 2;
        else if (effect->alpha)
            --effect->alpha;
    }
    drawWideRipple(task);
    if (effect->life)
        --effect->life;
}

#undef EXPAND_RING

void drawStageRipple(void *task)
{
    StageRipple *effect = (StageRipple *)task;
    int numScreens = 1;
    int screen;
    if (!effect->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        if (effect->life > 30)
            renderStageRipple(effect, 0, effect->alpha, 1);
        else if (effect->life > 10)
            renderStageRipple(effect, 2, effect->alpha, 1);
        if (effect->life > 20)
            renderStageRipple(effect, 1, effect->crossfade, 1);
        else
            renderStageRipple(effect, 3, effect->crossfade, 1);
        if (effect->life > 30)
            renderStageRipple(effect, 0, 16, 2);
        else if (effect->life > 20)
            renderStageRipple(effect, 1, 16, 2);
        else if (effect->life > 10)
            renderStageRipple(effect, 2, 16, 2);
        else
            renderStageRipple(effect, 3, effect->crossfade, 1);
    }
}

void drawWideRipple(void *task)
{
    StageRipple *effect = (StageRipple *)task;
    int numScreens = 1;
    int screen;
    if (!effect->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderWideRipple(effect, 0);
        renderWideRipple(effect, 1);
    }
}
