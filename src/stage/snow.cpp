#include "stage_snow.h"
#include "wind.h"

void createSnowSpray(Actor *actor, Vec4 *position, int spread)
{
    WaterSpray *spray;
    if (actorMaterial(actor) != 11)
        return;
    spray = (WaterSpray *)createTask(updateSnowSpray, 23000, sizeof(WaterSpray), "sibuki");
    if (spray) {
        spray->alternate = drawSnowSpray;
        spray->group = 17;
        copyVector(&spray->center, position);
        spray->spread = (short)spread;
        spray->phase = 0;
    }
    createSnowDust(position);
}

void createFineSnow(Actor *actor, Vec4 *position)
{
    WaterSpray *spray;
    if (actorMaterial(actor) != 11)
        return;
    spray = (WaterSpray *)createTask(updateFineSnow, 23000, sizeof(WaterSpray), "sibuki");
    if (spray) {
        spray->alternate = drawSnowSpray;
        spray->group = 17;
        copyVector(&spray->center, position);
        spray->phase = 0;
    }
    createSnowDust(position);
}

SnowDust *createSnowDust(Vec4 *position)
{
    SnowDust *snow = (SnowDust *)createTask(updateSnowDust, 23000, sizeof(SnowDust), "SDust");
    if (snow) {
        snow->alternate = drawSnowDust;
        position->w = 1;
        copyVector(&snow->center, position);
        snow->life = 40;
        snow->phase = 0;
    }
    return snow;
}

void updateSnowDust(void *task)
{
    SnowDust *snow = (SnowDust *)task;
    int k;
    Vec4 delta;
    if ((stageSignals & EndStage) || !snow->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (snow->phase) {
    case 0:
        snow->group = 17;
        for (k = 0; k < 6; ++k) {
            copyVector(&snow->position[k], &snow->center);
            snow->position[k].x += (randomUnit() + -0.5f) * 5;
            snow->position[k].z += (randomUnit() + -0.5f) * 5;
            subtractVector(&snow->velocity[k], &snow->position[k], &snow->center);
            snow->size[k] = 32;
            snow->alpha[k] = 165;
        }
        ++snow->phase;
        break;
    case 1:
        for (k = 0; k < 6; ++k) {
            snow->velocity[k].y -= 0.01f;
            addVector(&snow->position[k], &snow->position[k], &snow->velocity[k]);
            if (stageWind) {
                scaleXYZ(&delta, &stageWind->velocity, 2);
                addVector(&snow->position[k], &snow->position[k], &delta);
            }
            snow->size[k] += 1;
            if (snow->alpha[k] >= 4)
                snow->alpha[k] -= 4;
        }
        drawSnowDust(task);
    }
    if (snow->life)
        --snow->life;
}

void drawSnowSpray(void *task)
{
    WaterSpray *spray = (WaterSpray *)task;
    renderSnowSpray(spray);
}

void drawSnowDust(void *task)
{
    SnowDust *snow = (SnowDust *)task;
    renderSnowDust(snow);
}
