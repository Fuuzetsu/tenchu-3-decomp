#include "fire_burst.h"
#include "screen.h"

void updateBurstSmoke(void *task)
{
    BurstSmoke *emitter = (BurstSmoke *)task;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 30; ++i) {
        if (emitter->life > 150)
            break;
        switch (emitter->phase[i]) {
        case 0:
            emitter->group = 17;
            copyVector(&emitter->position[i], &emitter->center);
            delta.x = (randomUnit() + -0.5f) * 100;
            delta.y = (randomUnit() + -0.5f) * 100;
            delta.z = (randomUnit() + -0.5f) * 100;
            delta.w = 0;
            addVector(&emitter->position[i], &emitter->position[i], &delta);
            emitter->velocity[i].x = randomUnit() + -0.5f;
            emitter->velocity[i].y = randomUnit() + -0.7f;
            emitter->velocity[i].z = randomUnit() + -0.5f;
            emitter->velocity[i].w = 0;
            scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 5);
            emitter->velocity[i].y *= 0.5f;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            emitter->remaining[i] = (short)randomBelow(60);
            emitter->size[i] = randomUnit() * 5 + 40;
            emitter->tile[i] = (short)randomBelow(4);
            emitter->alpha[i] = (unsigned char)emitter->remaining[i];
            ++emitter->phase[i];
            break;
        case 1:
            emitter->velocity[i].y -= 0.07f;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            if (emitter->remaining[i])
                --emitter->remaining[i];
            emitter->size[i] += 4;
            if (!(emitter->remaining[i] % 10))
                ++emitter->tile[i];
            if (emitter->tile[i] > 3)
                emitter->tile[i] = 0;
            if (emitter->alpha[i] > 0 && (emitter->life > 110 || emitter->life < 60))
                --emitter->alpha[i];
            if (!emitter->remaining[i] && emitter->life > 110)
                emitter->phase[i] = 0;
        }
    }
    drawBurstSmoke(task);
    if (emitter->life)
        --emitter->life;
}

void drawBurstSmoke(void *task)
{
    BurstSmoke *emitter = (BurstSmoke *)task;
    int numScreens = 1, screen;
    if (emitter->life > 150)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderBurstSmoke(emitter, screen);
}

void updateBurstSparks(void *task)
{
    BurstSparks *emitter = (BurstSparks *)task;
    int i;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    if (emitter->life > 240) {
        --emitter->life;
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->group = 17;
        for (i = 0; i < 30; ++i) {
            emitter->velocity[i].x = (randomUnit() + -0.5f) * 5;
            emitter->velocity[i].y = (randomUnit() + -0.8f) * 5;
            emitter->velocity[i].z = (randomUnit() + -0.5f) * 5;
            emitter->velocity[i].w = 0;
            addVector(&emitter->segment[i].head, &emitter->segment[i].tail, &emitter->velocity[i]);
            emitter->alpha[i] = 224;
        }
        ++emitter->phase;
        break;
    case 1:
        for (i = 0; i < 30; ++i) {
            copyVector(&emitter->segment[i].tail, &emitter->segment[i].head);
            emitter->velocity[i].y += 0.05f;
            addVector(&emitter->segment[i].head, &emitter->segment[i].head, &emitter->velocity[i]);
            if (emitter->alpha[i] > 2)
                emitter->alpha[i] -= 2;
        }
        drawBurstSparks(task);
    }
    if (emitter->life)
        --emitter->life;
}

void drawBurstSparks(void *task)
{
    BurstSparks *emitter = (BurstSparks *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderBurstSparks(emitter, screen);
}
