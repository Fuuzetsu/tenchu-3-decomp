#include "lighting.h"
#include "linkage.h"
#include "ofuda.h"
#include "screen.h"
#include "vanish.h"
#include "wind.h"

DATA_SECTION short vanishJoints[16] = {
    11, 9, 8, 20, 12, 14, 15, 16, 18, 19, 22, 23, 24, 27, 28, 29
};
DATA_SECTION short vanishDuration[16] = {
    180, 160, 140, 160, 160, 180, 200, 160, 180, 200, 160, 180, 200, 160, 180, 200
};
DATA_SECTION short deathAuraDuration[16] = {
    30, 20, 10, 20, 20, 30, 40, 20, 30, 40, 20, 30, 40, 20, 30, 40
};

Task *createDeathAura(ModelLighting *model)
{
    DeathAura *current = (DeathAura *)createTask(updateDeathAura, 23000, sizeof(DeathAura), "DAura");
    int i, j;
    if (current) {
        current->alternate = drawDeathAura;
        current->group = 17;
        current->model = model;
        current->life = 40;
        for (i = 0; i < 16; ++i) {
            jointPosition(&current->center[i], current->model, vanishJoints[i]);
            current->remaining[i] = deathAuraDuration[i];
            for (j = 0; j < 8; ++j)
                current->smoke[i].phase[j] = 0;
            current->beam.phase = 0;
        }
        createOfudaEnd(&current->center[1], 3);
    }
    return current;
}

void updateDeathAura(void *data)
{
    DeathAura *current = (DeathAura *)data;
    int i;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 16; ++i) {
        if (current->remaining[i])
            --current->remaining[i];
        updateDeathSmoke(current, &current->smoke[i], i);
    }
    updateDeathBeam(current, &current->beam);
    if (current->life)
        --current->life;
    drawDeathAura(data);
}

void drawDeathAura(void *data)
{
    DeathAura *current = (DeathAura *)data;
    for (int i = 0; i < 16; ++i)
        drawDeathSmoke(current, &current->smoke[i], i);
    drawDeathBeam(current, &current->beam);
}

void updateDeathSmoke(DeathAura *effect, JointCloud *layer, int index)
{
    enum { duration = 30 };
#define DEATH_AURA
#include "joint_cloud.inl"
}

void updateDeathBeam(DeathAura *effect, DeathBeam *beam)
{
    switch (beam->phase) {
    case 0:
        copyVector(&beam->top, &effect->center[1]);
        copyVector(&beam->bottom, &effect->center[1]);
        beam->width = 70;
        beam->alpha = 0;
        beam->timer = 40;
        ++beam->phase;
        break;
    case 1:
        beam->top.y -= 5;
        beam->bottom.y -= 2;
        beam->width -= 1.7f;
        beam->alpha = (short)(beam->timer * 4);
        if (beam->timer)
            --beam->timer;
        break;
    }
}
