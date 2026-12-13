#include "audio.h"
#include "change_effect.h"
#include "screen.h"

Task *spawnChangeEffect(const Vec4 *position, int frames)
{
    ChangeCloud *emitter = (ChangeCloud *)createTask(updateChangeCloud, 23000, sizeof(ChangeCloud), "ef_utu");
    int i;
    if (emitter) {
        emitter->alternate = drawChangeCloud;
        emitter->group = 17;
        copyVector(&emitter->center, position);
        // Callers request different durations. The effect always runs for sixty ticks.
        emitter->expansion = 50;
        emitter->life = (short)(emitter->expansion + 10);
        for (i = 0; i < 30; ++i)
            emitter->phase[i] = 0;
    }
    return emitter;
}

void updateChangeCloud(void *task)
{
    ChangeCloud *emitter = (ChangeCloud *)task;
    int i;
    float angle;
    Vec4 delta;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 30; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 30;
            delta.y = (randomUnit() + -0.5f) * 20;
            delta.z = (randomUnit() + -0.5f) * 30;
            delta.w = 0;
            addVector(&emitter->position[i], &emitter->center, &delta);
            angle = wrapAngle(i / 30.0f * 6.2831855f);
            emitter->velocity[i].x = sine(angle) * 15;
            emitter->velocity[i].y = 0;
            emitter->velocity[i].z = cosine(angle) * 15;
            emitter->velocity[i].w = 0;
            if (emitter->expansion < 40)
                scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 0.4f);
            emitter->size[i] = randomUnit() * 50 + 100;
            emitter->tile[i] = (short)randomBelow(4);
            emitter->alpha[i] = 0;
            emitter->remaining[i] = (short)randomBelow(40);
            ++emitter->phase[i];
            break;
        case 1:
            if (emitter->expansion > 10)
                scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 0.9f);
            else
                scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 0.98f);
            emitter->velocity[i].y -= 0.15f;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            emitter->size[i] -= 0.5f;
            emitter->alpha[i] = (unsigned char)(emitter->remaining[i] * 2);
            if (emitter->remaining[i])
                --emitter->remaining[i];
            else if (emitter->life > 40)
                emitter->phase[i] = 0;
        }
    }
    drawChangeCloud(task);
    if (emitter->expansion)
        --emitter->expansion;
    if (emitter->life)
        --emitter->life;
    if (!(emitter->life % 13))
        playEffect(10, 0);
}

void drawChangeCloud(void *task)
{
    ChangeCloud *emitter = (ChangeCloud *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderChangeCloud(emitter, screen);
}
