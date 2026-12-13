#include "actor_events.h"
#include "cut_circle.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "enemy_aura.h"
#include "explosion.h"
#include "linkage.h"
#include "model_draw.h"
#include "screen_capture.h"

// The delayed explosion keeps a pointer to the position after the
// command has returned. Other types use the current actor immediately.
DATA_SECTION Vec4 cutExplosionPosition = {};

void triggerCutEffect(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        copyVector(&cutExplosionPosition, value);
        startExplosion(&cutExplosionPosition);
        break;
    case 1:
        createMirrorEffect(&actor->lighting);
        break;
    case 2:
        createCutEffect(actor, &actor->lighting, joint, value, 1);
    }
}

void createMirrorEffect(ModelLighting *model)
{
    MirrorEffect *emitter;
    int i;
    emitter = (MirrorEffect *)createTask(updateMirrorEffect, 23000, sizeof(MirrorEffect), "TRmir");
    if (emitter) {
        emitter->alternate = drawMirrorEffect;
        emitter->group = 17;
        emitter->model = model;
        emitter->model->lightScale.w = 32;
        for (i = 0; i < 60; ++i) {
            emitter->height[i] = (i % 30) * -5.0f;
            emitter->radius[i] = 50;
            emitter->angle[i] = (-0.5f + randomUnit()) * 6.2831855f;
            emitter->spin[i] = (-0.5f + randomUnit()) * 6.2831855f;
            emitter->position[i].x = sine(emitter->angle[i]) * emitter->radius[i];
            emitter->position[i].z = cosine(emitter->angle[i]) * emitter->radius[i];
            emitter->position[i].y = emitter->height[i];
            emitter->position[i].w = 0;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->model->position);
        }
        createSkullAura(model, &playerActors[0]->health);
    }
}

void updateMirrorEffect(void *task)
{
    MirrorEffect *emitter = (MirrorEffect *)task;
    int i;
    if ((stageSignals & EndStage) || (emitter->model->renderFlags & 0x400) || !(missionFlags & 1)) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 60; ++i) {
        emitter->angle[i] = wrapAngle(emitter->angle[i] + emitter->spin[i]);
        emitter->position[i].x = sine(emitter->angle[i]) * emitter->radius[i];
        emitter->position[i].z = cosine(emitter->angle[i]) * emitter->radius[i];
        emitter->position[i].y = emitter->height[i];
        addVector(&emitter->position[i], &emitter->position[i], &emitter->model->position);
        emitter->position[i].w = 1;
    }
    drawMirrorEffect(task);
}

void drawMirrorEffect(void *task)
{
    MirrorEffect *effect = (MirrorEffect *)task;
    if ((effect->model->submittedFrame == renderFrame) == 0)
        return;
    renderMirrorEffect(effect);
}

#define FULL_CAPTURE
#define MIRROR_CAPTURE
void renderMirrorEffect(MirrorEffect *effect)
#include "capture_diamond.inl"
#undef MIRROR_CAPTURE
#undef FULL_CAPTURE
