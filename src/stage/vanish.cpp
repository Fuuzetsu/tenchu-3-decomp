#include "lighting.h"
#include "replay_effects.h"
#include "screen.h"
#include "spark_jitter.h"
#include "vanish.h"
#include "wind.h"

void createDarkSpout(Vec4 *center)
{
    unsigned outer = 0x181e23;
    unsigned inner = 0;
    createSpout(center, 85, outer, inner);
}

Task *createVanish(ModelLighting *model)
{
    Vanish *current = (Vanish *)createTask(updateVanish, 23000, sizeof(Vanish), "Vanish");
    int i, j;
    if (current) {
        current->alternate = drawVanish;
        current->group = 17;
        current->model = model;
        if (current->model->modelId == 41 || current->model->modelId == 55 ||
            current->model->modelId == 56 || current->model->modelId == 57)
            current->count = 1;
        else
            current->count = 16;
        current->life = 200;
        for (i = 0; i < current->count; ++i) {
            jointPosition(&current->center[i], current->model, vanishJoints[i]);
            current->remaining[i] = vanishDuration[i];
            for (j = 0; j < 8; ++j)
                current->smoke[i].phase[j] = 0;
            for (j = 0; j < 4; ++j)
                current->embers[i].phase[j] = 0;
        }
    }
    return current;
}

void updateVanish(void *data)
{
    Vanish *current = (Vanish *)data;
    int i;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < current->count; ++i) {
        if (current->remaining[i])
            --current->remaining[i];
        updateVanishEmbers(current, &current->embers[i], i);
        updateVanishSmoke(current, &current->smoke[i], i);
    }
    if (current->life)
        --current->life;
    drawVanish(data);
}

void drawVanish(void *data)
{
    Vanish *current = (Vanish *)data;
    for (int i = 0; i < current->count; ++i) {
        drawVanishEmbers(current, &current->embers[i], i);
        drawVanishSmoke(current, &current->smoke[i], i);
    }
}

void updateVanishSmoke(Vanish *effect, JointCloud *layer, int index)
{
    enum { duration = 60 };
#include "joint_cloud.inl"
}

void updateVanishEmbers(Vanish *effect, VanishEmbers *layer, int index)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 4; ++i) {
        switch (layer->phase[i]) {
        case 0:
            SPARK_JITTER(delta, 15);
            addVector(&layer->origin[i], &effect->center[index], &delta);
            SPARK_JITTER(layer->velocity[i], 0.5f);
            layer->atlas[i] = (short)randomBelow(4);
            layer->radius[i] = randomUnit() * 5 + 5;
            layer->opacity[i] = 0;
            layer->life[i] = (short)randomBelow(60);
            ++layer->phase[i];
            break;
        case 1:
            addVector(&layer->origin[i], &layer->origin[i], &layer->velocity[i]);
            layer->radius[i] += 0.1f;
            if (layer->opacity[i] < layer->life[i])
                layer->opacity[i] += 2;
            else
                layer->opacity[i] = (unsigned char)layer->life[i];
            if (layer->life[i])
                --layer->life[i];
            else if (effect->remaining[index] >= 60)
                layer->phase[i] = 0;
        }
    }
}

void createJointFlash(ModelLighting *model, int joint, Vec4 *direction, int option)
{
    Vec4 advance, step, origin;
    normalizedVector(&step, direction);
    scaleXYZ(&step, &step, 10);
    scaleXYZ(&advance, &step, 2);
    jointPosition(&origin, model, joint);
    addVector(&origin, &origin, &advance);
    createMcGunEffect(&origin, &step, option);
}
