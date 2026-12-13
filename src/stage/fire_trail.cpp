#include "fire_effect.h"
#include "screen.h"
#include "stage.h"

void updateFireFlash(void *task)
{
    FireFlash *emitter = (FireFlash *)task;
    if ((stageSignals & EndStage) || emitter->alpha < 20) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->group = 17;
        emitter->size = 0;
        emitter->alpha = 255;
        ++emitter->phase;
        break;
    case 1:
        emitter->size += 20;
        if (emitter->alpha >= 40)
            emitter->alpha -= 40;
        drawFireFlash(task);
    }
}

void drawFireFlash(void *task)
{
    FireFlash *emitter = (FireFlash *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderFireFlash(emitter, screen);
}

void updateFireTrail(void *task)
{
    FireTrail *emitter = (FireTrail *)task;
    int i;
    // The life check precedes initialization, even on the first tick.
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->group = 17;
        for (i = 0; i < 20; ++i) {
            emitter->velocity[i].x = (randomUnit() + -0.5f) * 5;
            emitter->velocity[i].y = (randomUnit() + -0.8f) * 3;
            emitter->velocity[i].z = (randomUnit() + -0.5f) * 5;
            emitter->velocity[i].w = 0;
            emitter->points[i].x += emitter->velocity[i].x;
            emitter->points[i].z += emitter->velocity[i].z;
            emitter->size[i] = 30;
            emitter->alpha[i] = (unsigned char)(randomBelow(30) + 30);
            emitter->tile[i] = 0;
        }
        emitter->life = 60;
        ++emitter->phase;
        break;
    case 1:
        for (i = 0; i < 20; ++i) {
            emitter->velocity[i].y -= 0.01f;
            emitter->velocity[i].x += (randomUnit() + -0.5f) * 0.5f;
            emitter->velocity[i].z += (randomUnit() + -0.5f) * 0.5f;
            addVector(&emitter->points[i], &emitter->points[i], &emitter->velocity[i]);
            emitter->size[i] += 2;
            if (emitter->alpha[i] >= 1)
                emitter->alpha[i] -= 1;
            if (emitter->tile[i] < 3 && !(emitter->alpha[i] % 30))
                ++emitter->tile[i];
        }
        drawFireTrail(task);
    }
    if (emitter->life)
        --emitter->life;
}

void drawFireTrail(void *task)
{
    FireTrail *emitter = (FireTrail *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderFireTrail(emitter, screen);
}
