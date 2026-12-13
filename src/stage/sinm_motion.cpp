#include "sinm.h"
#include "screen.h"

void updateSinm(void *task)
{
    SinmEffect *emitter = (SinmEffect *)task;
    Vec4 glow, delta;
    int index;
    if ((stageSignals & EndStage) || emitter->stop) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        for (index = 0; index < 4; ++index) {
            delta.x = (randomUnit() + -0.5f) * 110;
            delta.y = -(randomUnit() * 60);
            delta.z = (randomUnit() + -0.5f) * 110;
            delta.w = 0;
            addVector(&emitter->position[index], &emitter->center, &delta);
            emitter->size[index] = randomUnit() * 25 + 10;
            emitter->alpha[index] = 0;
            emitter->remaining[index] = (short)(randomBelow(3) + 72);
        }
        ++emitter->phase;
        copyVector(&emitter->lightPosition, &emitter->center);
        break;
    case 1:
        for (index = 0; index < 4; ++index) {
            if (emitter->remaining[index] <= 12) {
                if (!index) {
                    emitter->lightPosition.y -= 15;
                    if (!emitter->color) {
                        glow.x = 0.64f;
                        glow.y = 0.88f;
                        glow.z = 1.275f;
                        glow.w = 0.5f;
                    } else if (emitter->color == SinmViolet) {
                        glow.x = 1.275f;
                        glow.y = 0.72f;
                        glow.z = 1.275f;
                        glow.w = 0.5f;
                    } else if (emitter->color == SinmGold) {
                        glow.x = 1.275f;
                        glow.y = 1.275f;
                        glow.z = 0.16f;
                        glow.w = 0.5f;
                    } else {
                        glow.x = 0.96f;
                        glow.y = 0.16f;
                        glow.z = 0.16f;
                        glow.w = 0.5f;
                    }
                    addDynamicLight(&emitter->lightPosition, &glow, 100, 1, 0);
                }
                if (emitter->alpha[index] == 32) {
                    emitter->position[index].x = emitter->center.x + (randomUnit() + -0.5f) * 110;
                    emitter->position[index].z = emitter->center.z + (randomUnit() + -0.5f) * 110;
                    emitter->position[index].y -= 40;
                }
                if (!(emitter->remaining[index] % 4))
                    emitter->alpha[index] = 32;
                else
                    emitter->alpha[index] -= 8;
                if (emitter->alpha[index] == 32 && emitter->remaining[index] >= 0)
                    createSinmMotes(&emitter->position[index], emitter->color);
            }
            --emitter->remaining[index];
        }
        drawSinm(task);
    }
    if (emitter->remaining[0] <= -20)
        destroyTask((Task *)task);
}

void drawSinm(void *task)
{
    SinmEffect *emitter = (SinmEffect *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderSinm(emitter, screen);
}

void createSinmMotes(Vec4 *position, int color)
{
    SinmMotes *emitter = (SinmMotes *)createTask(updateSinmMotes, 23000, sizeof(SinmMotes), "chdSIN");
    int i;
    if (emitter) {
        emitter->alternate = drawSinmMotes;
        for (i = 0; i < 6; ++i)
            copyVector(&emitter->position[i], position);
        emitter->color = (short)color;
        emitter->phase = 0;
    }
}

void updateSinmMotes(void *task)
{
    SinmMotes *emitter = (SinmMotes *)task;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->group = 17;
        for (i = 0; i < 6; ++i) {
            emitter->velocity[i].x = (randomUnit() + -0.5f) * 2;
            emitter->velocity[i].y = (randomUnit() + -0.5f) * 2;
            emitter->velocity[i].z = (randomUnit() + -0.5f) * 2;
            emitter->velocity[i].w = 0;
            emitter->alpha[i] = 120;
        }
        emitter->life = 40;
        ++emitter->phase;
        break;
    case 1:
        for (i = 0; i < 6; ++i) {
            emitter->velocity[i].y += 0.04f;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            emitter->alpha[i] -= 3;
        }
        --emitter->life;
        drawSinmMotes(task);
    }
    if (emitter->life <= 0)
        destroyTask((Task *)task);
}

void drawSinmMotes(void *task)
{
    SinmMotes *emitter = (SinmMotes *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderSinmMotes(emitter);
    }
}
