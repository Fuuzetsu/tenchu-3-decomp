#include "screen.h"
#include "enemy_aura.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"

DATA_SECTION short skullJoints[11] = {20, 12, 14, 15, 16, 18, 19, 23, 24, 28, 29};

Task *createSkullAura(ModelLighting *model, float *health)
{
    SkullAura *aura = (SkullAura *)createTask(updateSkullAura, 23000, sizeof(SkullAura), "skAura");
    if (aura) {
        aura->alternate = drawSkullAura;
        aura->group = 3;
        aura->model = model;
        aura->health = health;
        aura->ready = 0;
        aura->stop = 0;
    }
    return aura;
}

void updateSkullAura(void *task)
{
    SkullAura *emitter = (SkullAura *)task;
    int i, joint;
    if ((stageSignals & EndStage) || emitter->stop || (emitter->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->ready) {
    case 0:
        for (joint = 0; joint < 11; ++joint) {
            sampleSkullJoint(emitter, joint);
            for (i = 0; i < 4; ++i)
                seedSkullParticle(emitter, i, joint, 0);
        }
        ++emitter->ready;
        break;
    case 1:
        if (((emitter->model->submittedFrame == renderFrame) != 0 && *emitter->health > 0) ||
            !emitter->model->viewDetail[0]) {
            for (joint = 0; joint < 11; ++joint) {
                sampleSkullJoint(emitter, joint);
                for (i = 0; i < 4; ++i) {
                    if (emitter->life[joint][i] < 16)
                        seedSkullParticle(emitter, i, joint, 1);
                    stepSkullParticle(emitter, i, joint);
                }
            }
            drawSkullAura(task);
        }
        break;
    }
}

void sampleSkullJoint(SkullAura *aura, int joint)
{
    jointPosition(&aura->center[joint], aura->model, skullJoints[joint]);
    aura->center[joint].y -= 5;
    copyVector(&aura->previous[joint], &aura->center[joint]);
}

void seedSkullParticle(SkullAura *aura, int i, int joint, int respawn)
{
    copyVector(&aura->position[joint][i], &aura->center[joint]);
    aura->position[joint][i].x += (-0.5f + randomUnit()) * 20;
    aura->position[joint][i].z += (-0.5f + randomUnit()) * 20;
    aura->velocity[joint][i].x = 0;
    aura->velocity[joint][i].y = -randomUnit() - 4;
    aura->velocity[joint][i].z = 0;
    aura->velocity[joint][i].w = 0;
    aura->size[joint][i] = randomUnit() * 10 + 18;
    if (!respawn)
        aura->life[joint][i] = randomBelow(32);
    else
        aura->life[joint][i] = randomBelow(16) + 16;
}

void stepSkullParticle(SkullAura *aura, int i, int joint)
{
    Vec4 delta;
    aura->velocity[joint][i].y += 0.05f;
    aura->velocity[joint][i].x += (-0.5f + randomUnit()) * 1.5f;
    aura->velocity[joint][i].z += (-0.5f + randomUnit()) * 1.5f;
    addVector(&aura->position[joint][i], &aura->position[joint][i], &aura->velocity[joint][i]);
    // Both seed paths cap life at 31, below the inherited tracking window.
    if (aura->life[joint][i] > 48 && aura->life[joint][i] < 239) {
        subtractVector(&delta, &aura->center[joint], &aura->previous[joint]);
        scaleXYZ(&delta, &delta, 0.25f);
        addVector(&aura->position[joint][i], &aura->position[joint][i], &delta);
        copyVector(&aura->previous[joint], &aura->center[joint]);
    }
    aura->size[joint][i] -= 0.6f;
    if (aura->life[joint][i] > 1)
        aura->life[joint][i] -= 1;
}

void drawSkullAura(void *task)
{
    SkullAura *aura = (SkullAura *)task;
    int numScreens = 1, screen;
    if (!aura->ready)
        return;
    if (((aura->model->submittedFrame == renderFrame) != 0 && *aura->health > 0) ||
        !aura->model->viewDetail[0]) {
        if (gameFlags & SplitScreen)
            numScreens = 2;
        for (screen = 0; screen < numScreens; ++screen)
            renderSkullAura(aura, screen);
    }
}
