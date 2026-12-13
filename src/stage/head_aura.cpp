#include "enemy_aura.h"
#include "model_draw.h"
#include "model_motion.h"
#include "sphere_glow.h"
#include "wind.h"

Task *createHeadEffect(ModelLighting *model, float *health)
{
    HeadEffect *emitter;
    int i;
    emitter = (HeadEffect *)createTask(updateHeadEffect, 23000, sizeof(HeadOrigin) + sizeof(HeadLayers), "HeadA");
    if (emitter) {
        emitter->alternate = drawHeadEffect;
        emitter->group = 17;
        emitter->model = model;
        emitter->health = health;
        emitter->life = 40;
        emitter->fading = 0;
        jointPosition(&emitter->center, emitter->model, 11);
        for (i = 0; i < 14; ++i) {
            emitter->reset.glow[i] = 0;
            emitter->reset.mist[i] = 0;
        }
        emitter->layers.sphere = createSphereGlow(&emitter->center, 40, 0x20130b06, 0);
    }
    return emitter;
}

void updateHeadEffect(void *task)
{
    HeadEffect *emitter = (HeadEffect *)task;
    if ((stageSignals & EndStage) || !emitter->life || (emitter->model->renderFlags & 0x400)) {
        if (emitter->layers.sphere)
            emitter->layers.sphere->stop = 1;
        destroyTask((Task *)task);
        return;
    }
    copyVector(&emitter->previous, &emitter->center);
    jointPosition(&emitter->center, emitter->model, 11);
    stepHeadMist(emitter, &emitter->layers.mist);
    stepHeadGlow(emitter, &emitter->layers.glow);
    if (emitter->fading && emitter->life)
        --emitter->life;
    drawHeadEffect(task);
}

void drawHeadEffect(void *task)
{
    HeadEffect *emitter = (HeadEffect *)task;
    if (((emitter->model->submittedFrame == renderFrame) != 0 && *emitter->health >= 1) ||
        !emitter->model->viewDetail[0]) {
        drawHeadMist(emitter, &emitter->layers.mist);
        drawHeadGlow(emitter, &emitter->layers.glow);
    }
}

#define HEAD_AURA
#define FADE_STEP 2
void stepHeadGlow(HeadEffect *emitter, AuraLayer *effect)
#include "aura_layer.inl"
#undef FADE_STEP

#define AURA_MIST
#define FADE_STEP 6
void stepHeadMist(HeadEffect *emitter, AuraLayer *effect)
#include "aura_layer.inl"
#undef FADE_STEP
#undef AURA_MIST
#undef HEAD_AURA
