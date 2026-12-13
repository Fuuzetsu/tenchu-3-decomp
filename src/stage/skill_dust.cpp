#include "skill_effects.h"
#include "wind.h"

Task *createDashDust(ModelLighting *model)
{
    DashDust *dust = (DashDust *)createTask(updateDashDust, 23000, sizeof(DashDust), "RFSgd");
    if (dust) {
        dust->alternate = drawDashDust;
        dust->group = 3;
        dust->model = model;
        dust->life = 60;
        dust->phase = 0;
    }
    return dust;
}

void updateDashDust(void *task)
{
    DashDust *dust = (DashDust *)task;
    int j;
    if ((stageSignals & EndStage) || !dust->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (dust->phase) {
    case 0:
        jointPosition(&dust->first, dust->model, 25);
        jointPosition(&dust->second, dust->model, 30);
        ++dust->phase;
        break;
    case 1:
        if (dust->life <= 50)
            ++dust->phase;
        break;
    case 2:
        for (j = 0; j < 4; ++j) {
            if (j < 2)
                copyVector(&dust->position[j], &dust->first);
            else
                copyVector(&dust->position[j], &dust->second);
            dust->position[j].x += (randomUnit() + -0.5f) * 10;
            dust->position[j].z += (randomUnit() + -0.5f) * 10;
            if (j < 2)
                subtractVector(&dust->velocity[j], &dust->position[j], &dust->first);
            else
                subtractVector(&dust->velocity[j], &dust->position[j], &dust->second);
            dust->tile[j] = (short)randomBelow(4);
            dust->size[j] = 38;
            dust->alpha[j] = (unsigned char)(randomBelow(20) + 30);
        }
        ++dust->phase;
        break;
    case 3:
        for (j = 0; j < 4; ++j) {
            dust->velocity[j].y -= 0.01f;
            scaleXYZ(&dust->velocity[j], &dust->velocity[j], 0.95f);
            if (stageWind)
                addVector(&dust->position[j], &dust->position[j], &stageWind->velocity);
            addVector(&dust->position[j], &dust->position[j], &dust->velocity[j]);
            dust->size[j] += 1;
            if (dust->alpha[j] >= 1)
                dust->alpha[j] -= 1;
        }
        break;
    }
    if (dust->life)
        --dust->life;
    drawDashDust(task);
}
