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
#include "aura_layer.inl"
