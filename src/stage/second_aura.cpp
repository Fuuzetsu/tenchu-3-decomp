#include "bleed.h"
#include "enemy_aura.h"
#include "linkage.h"
#include "model_draw.h"
#include "wind.h"

DATA_SECTION short auraJoints[14] = {8, 20, 12, 14, 15, 16, 18, 19, 22, 23, 24, 27, 28, 29};

Task *createSecondAura(ModelLighting *model, float *health)
{
    SecondAura *emitter;
    int i, j;
    emitter = (SecondAura *)createTask(updateSecondAura, 23000, sizeof(SecondAura), "Aura2");
    if (emitter) {
        emitter->alternate = drawSecondAura;
        emitter->group = 17;
        emitter->model = model;
        emitter->health = health;
        emitter->life = 40;
        emitter->fading = 0;
        for (i = 0; i < 14; ++i)
            jointPosition(&emitter->position[i], emitter->model, auraJoints[i]);
        emitter->bleedDelay = 0;
        emitter->smokeDelay = 0;
        for (i = 0; i < 14; ++i)
            for (j = 0; j < 8; ++j)
                emitter->heat[i].phase[j] = 0;
    }
    return emitter;
}

void updateSecondAura(void *task)
{
    SecondAura *emitter = (SecondAura *)task;
    short point, frames, bloodIndex;
    int i;
    Vec4 angle, origin;
    if ((stageSignals & EndStage) || !emitter->life || (emitter->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 14; ++i) {
        copyVector(&emitter->previous[i], &emitter->position[i]);
        jointPosition(&emitter->position[i], emitter->model, auraJoints[i]);
        stepAuraHeat(emitter, &emitter->heat[i], i);
    }
    if (emitter->bleedDelay) {
        --emitter->bleedDelay;
    } else {
        bloodIndex = randomBelow(14);
        angle.x = (-0.5f + randomUnit()) * 6.2831855f;
        angle.y = (-0.5f + randomUnit()) * 6.2831855f;
        angle.z = (-0.5f + randomUnit()) * 6.2831855f;
        angle.w = 0;
        zeroVector(&origin);
        createBleed(emitter->model, auraJoints[bloodIndex], &origin, &angle, 0);
        emitter->bleedDelay = randomBelow(60);
    }
    if (emitter->smokeDelay) {
        --emitter->smokeDelay;
    } else {
        point = randomBelow(14);
        frames = randomBelow(100) + 100;
        createAuraSmoke(&emitter->position[point], frames);
        emitter->smokeDelay = frames + randomBelow(100);
    }
    if (emitter->fading && emitter->life)
        --emitter->life;
    drawSecondAura(task);
}

void drawSecondAura(void *task)
{
    SecondAura *emitter = (SecondAura *)task;
    int i, numScreens = 1;
    (void)numScreens;
    if (((emitter->model->submittedFrame == renderFrame) != 0 && *emitter->health >= 1) ||
        !emitter->model->viewDetail[0]) {
        // Fourteen joint positions update but only eight refract the capture.
        for (i = 0; i < 8; ++i)
            drawAuraHeat(emitter, &emitter->heat[i], i);
    }
}

void stepAuraHeat(SecondAura *emitter, AuraHeat *effect, int joint)
{
    int i;
    Vec4 delta;
    subtractVector(&delta, &emitter->position[joint], &emitter->previous[joint]);
    for (i = 0; i < 8; ++i) {
        switch (effect->phase[i]) {
        case 0:
            effect->position[i].x = (-0.5f + randomUnit()) * 30;
            effect->position[i].y = (-0.2f + randomUnit()) * 30;
            effect->position[i].z = (-0.5f + randomUnit()) * 30;
            effect->position[i].w = 0;
            addVector(&effect->position[i], &emitter->position[joint], &effect->position[i]);
            effect->velocity[i].x = 0;
            effect->velocity[i].y = -randomUnit() - 0.7f;
            effect->velocity[i].z = 0;
            effect->velocity[i].w = 0;
            effect->size[i] = randomUnit() * 16 + 24;
            effect->timer[i] = randomBelow(40);
            ++effect->phase[i];
            break;
        case 1:
            addVector(&effect->position[i], &effect->position[i], &effect->velocity[i]);
            if (stageWind) {
                effect->position[i].x += stageWind->velocity.x * 0.2f;
                effect->position[i].z += stageWind->velocity.z * 0.2f;
            }
            if (effect->timer[i] > 15)
                addVector(&effect->position[i], &effect->position[i], &delta);
            effect->size[i] -= 0.5f;
            if (effect->timer[i])
                --effect->timer[i];
            else if (emitter->life >= 40)
                effect->phase[i] = 0;
            break;
        }
    }
}
