#include "enemy_aura.h"
#include "linkage.h"
#include "mission_event.h"
#include "model_draw.h"
#include "model_motion.h"

DATA_SECTION Vec4 auraBreathOffset = {0, 5, -6, 0};

Task *createAuraBreath(ModelLighting *model, float *health, unsigned color)
{
    AuraBreath *emitter = (AuraBreath *)createTask(updateAuraBreath, 23000, sizeof(AuraBreath), "FBrth");
    int i;
    if (emitter) {
        emitter->alternate = drawAuraBreath;
        emitter->group = 17;
        emitter->model = model;
        emitter->health = health;
        emitter->color = color & 0xffffff;
        for (i = 0; i < 8; ++i)
            emitter->phase[i] = 0;
        emitter->stop = 0;
    }
    return emitter;
}

void updateAuraBreath(void *task)
{
    AuraBreath *emitter = (AuraBreath *)task;
    int i;
    Vec4 offset;
    Matrix4 joint;
    if ((stageSignals & EndStage) || emitter->stop || (emitter->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 8; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            emitter->angle[i] = wrapAngle((-0.5f + randomUnit()) * 3.1415927f);
            emitter->spin[i] = wrapAngle((-0.5f + randomUnit()) * 0.1f);
            emitter->tile[i] = randomBelow(4);
            emitter->size[i] = randomUnit() * 5 + 8;
            emitter->alpha[i] = 0;
            emitter->timer[i] = randomBelow(30);
            emitter->delay[i] = randomBelow(10);
            ++emitter->phase[i];
            break;
        case 1:
            if (emitter->delay[i]) {
                --emitter->delay[i];
            } else {
                jointPosition(&emitter->center, emitter->model, 11);
                attachmentMatrix(&joint, emitter->model, 11, 0);
                applyMatrix(&offset, &joint, &auraBreathOffset);
                addVector(&emitter->center, &emitter->center, &offset);
                offset.x = (-0.5f + randomUnit()) * 6;
                offset.y = (-0.5f + randomUnit()) * 6;
                offset.z = (-0.5f + randomUnit()) * 6;
                offset.w = 0;
                addVector(&emitter->position[i], &emitter->center, &offset);
                offset.x = -0.5f + randomUnit();
                offset.y = 0;
                offset.z = -2.0f + randomUnit();
                offset.w = 0;
                applyMatrix(&emitter->velocity[i], &joint, &offset);
                ++emitter->phase[i];
            }
            break;
        case 2:
            emitter->velocity[i].y -= 0.03f;
            scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 0.95f);
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            emitter->angle[i] = wrapAngle(emitter->angle[i] + emitter->spin[i]);
            if (!(emitter->timer[i] % 5))
                emitter->tile[i] = (emitter->tile[i] + 1) & 3;
            emitter->size[i] -= 0.3f;
            if (emitter->timer[i] > 5)
                emitter->alpha[i] = 200;
            else
                emitter->alpha[i] = (unsigned char)(emitter->timer[i] * 40);
            if (emitter->timer[i])
                --emitter->timer[i];
            else
                ++emitter->phase[i];
            break;
        }
    }
    if (emitter->cycle) {
        --emitter->cycle;
    } else {
        emitter->cycle = 60;
        for (i = 0; i < 8; ++i)
            emitter->phase[i] = 0;
    }
    drawAuraBreath(task);
}

void drawAuraBreath(void *task)
{
    AuraBreath *emitter = (AuraBreath *)task;
    if (emitter->model->modelId == 18 && (missionFlags & 1) && eventCut <= 6)
        return;
    if ((emitter->model->submittedFrame == renderFrame) != 0 && *emitter->health > 0)
        renderAuraBreath(emitter);
}
