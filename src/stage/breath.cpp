#include "model_draw.h"
#include "model_effects.h"
#include "model_motion.h"
#include "stage.h"
#include "wind.h"

Breath *createBreath(ModelLighting *model, float *health)
{
    Breath *breath = (Breath *)createTask(updateBreath, 23000, sizeof(Breath), "breath");
    int slot;
    if (breath) {
        breath->alternate = drawBreath;
        breath->group = 17;
        breath->model = model;
        breath->health = health;
        for (slot = 0; slot < 6; ++slot)
            breath->phase[slot] = 0;
        breath->stop = 0;
    }
    return breath;
}

void updateBreath(void *task)
{
    Breath *breath = (Breath *)task;
    int slot;
    Vec4 delta;
    Matrix4 transform;
    if ((stageSignals & EndStage) || breath->stop || (breath->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    for (slot = 0; slot < 6; ++slot) {
        switch (breath->phase[slot]) {
        case 0:
            breath->size[slot] = randomUnit() * 10;
            breath->alpha[slot] = 0;
            breath->life[slot] = (short)(randomBelow(20) + 10);
            breath->delay[slot] = (short)randomBelow(10);
            ++breath->phase[slot];
            break;
        case 1:
            if (breath->delay[slot])
                --breath->delay[slot];
            else {
                delta.x = 0;
                delta.y = 4;
                delta.z = -15;
                delta.w = 0;
                jointPosition(&breath->mouth, breath->model, 11);
                attachmentMatrix(&transform, breath->model, 11, 0);
                applyMatrix(&delta, &transform, &delta);
                addVector(&breath->mouth, &breath->mouth, &delta);
                delta.x = (randomUnit() + -0.5f) * 6;
                delta.y = (randomUnit() + -0.5f) * 6;
                delta.z = (randomUnit() + -0.5f) * 6;
                delta.w = 0;
                addVector(&breath->positions[slot], &breath->mouth, &delta);
                delta.x = randomUnit() + -0.5f;
                delta.y = 0;
                delta.z = randomUnit() + -3;
                delta.w = 0;
                applyMatrix(&breath->velocities[slot], &transform, &delta);
                ++breath->phase[slot];
            }
            break;
        case 2:
            breath->velocities[slot].y -= 0.1f;
            scaleXYZ(&breath->velocities[slot], &breath->velocities[slot], 0.85f);
            addVector(&breath->positions[slot], &breath->positions[slot], &breath->velocities[slot]);
            if (stageWind)
                addVector(&breath->positions[slot], &breath->positions[slot], &stageWind->velocity);
            breath->size[slot] += 0.5f;
            breath->alpha[slot] = (unsigned char)(breath->life[slot] * 2);
            if (breath->life[slot])
                --breath->life[slot];
            else
                ++breath->phase[slot];
        }
    }
    if (breath->interval)
        --breath->interval;
    else {
        breath->interval = 120;
        for (slot = 0; slot < 6; ++slot)
            breath->phase[slot] = 0;
    }
    drawBreath(task);
}

void drawBreath(void *task)
{
    Breath *breath = (Breath *)task;
    if ((breath->model->submittedFrame == renderFrame) != 0 && *breath->health > 0)
        renderBreath(breath);
}
