#include "enemy_aura.h"
#include "mission_event.h"
#include "model_draw.h"

Task *createAura(ModelLighting *model, float *health, unsigned color)
{
    Aura *emitter = (Aura *)createTask(updateAura, 23000, sizeof(Aura), "Aura");
    int i, j;
    if (emitter) {
        emitter->alternate = drawAura;
        emitter->group = 17;
        emitter->model = model;
        emitter->health = health;
        emitter->color = color & 0xffffff;
        emitter->life = 40;
        emitter->fading = 0;
        for (i = 0; i < 14; ++i)
            jointPosition(&emitter->position[i], emitter->model, auraJoints[i]);
        for (i = 0; i < 14; ++i) {
            for (j = 0; j < 8; ++j) {
                emitter->glow[i].phase[j] = 0;
                emitter->mist[i].phase[j] = 0;
            }
        }
        for (i = 0; i < 3; ++i) {
            emitter->arcs.delay[i] = 0;
            emitter->arcs.phase[i] = 0;
        }
        for (i = 0; i < 3; ++i) {
            emitter->bursts[i].timer = 0;
            emitter->bursts[i].phase = 0;
        }
    }
    return emitter;
}

void updateAura(void *task)
{
    Aura *emitter = (Aura *)task;
    int i;
    if ((stageSignals & EndStage) || !emitter->life || (emitter->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 14; ++i) {
        copyVector(&emitter->previous[i], &emitter->position[i]);
        jointPosition(&emitter->position[i], emitter->model, auraJoints[i]);
        stepAuraMist(emitter, &emitter->mist[i], i);
        stepAuraGlow(emitter, &emitter->glow[i], i);
    }
    stepAuraArcs(emitter, &emitter->arcs);
    for (i = 0; i < 3; ++i)
        stepAuraBurst(emitter, &emitter->bursts[i]);
    if (emitter->fading && emitter->life)
        --emitter->life;
    drawAura(task);
}

void drawAura(void *task)
{
    Vec4 color;
    Aura *aura = (Aura *)task;
    int idx, numScreens = 1;
    (void)numScreens;
    if (aura->model->modelId == 18 && (missionFlags & 1) && eventCut <= 6)
        return;
    if (aura->model->modelId != 18 && !(missionFlags & 1)) {
        color.x = (aura->color & 255) / 25.0f;
        color.y = ((aura->color >> 8) & 255) / 25.0f;
        color.z = ((aura->color >> 16) & 255) / 25.0f;
        color.w = 1;
        addDynamicLight(&aura->model->position, &color, 200, 1, 0);
    }
    if (((aura->model->submittedFrame == renderFrame) != 0 && *aura->health >= 1) ||
        !aura->model->viewDetail[0]) {
        for (idx = 0; idx < 14; ++idx) {
            drawAuraMist(aura, &aura->mist[idx], idx);
            drawAuraGlow(aura, &aura->glow[idx], idx);
        }
        drawAuraArcs(aura, &aura->arcs);
        for (idx = 0; idx < 3; ++idx)
            drawAuraBurst(aura, &aura->bursts[idx]);
    }
}
