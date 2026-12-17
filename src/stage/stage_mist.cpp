#include "effect_surface.h"
#include "stage.h"
#include "stage_rain.h"
#include "view.h"
#include "wind.h"

StageMist *createStageMist()
{
    StageMist *current = (StageMist *)createTask(updateStageMist, 23000, sizeof(StageMist), "Mist");
    int i;
    if (current) {
        current->alternate = drawStageMist;
        current->group = 17;
        for (i = 0; i < 48; ++i)
            current->phase[i] = 0;
    }
    return current;
}

void updateStageMist(void *data)
{
    short alpha;
    StageMist *mist = (StageMist *)data;
    int slot;
    Vec4 drift;
    float depth;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&drift, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&drift, &drift);
    scaleXYZ(&drift, &drift, 200);
    addVector(&mist->center, &primaryCamera->eye, &drift);
    for (slot = 0; slot < 48; ++slot) {
        switch (mist->phase[slot]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 1200;
            drift.y = 0;
            drift.z = (randomUnit() + -0.5f) * 1200;
            drift.w = 0;
            addVector(&mist->position[slot], &mist->center, &drift);
            if (currentStage == 7)
                mist->position[slot].y = effectFloor(&mist->position[slot], 0) - randomUnit() * 50;
            else
                mist->position[slot].y = effectClearance(&mist->position[slot], 1) - randomUnit() * 50;
            if (currentStage == 7) {
                mist->velocity[slot].x = (randomUnit() + -0.5f) * 0.7f;
                mist->velocity[slot].y = -0.01f;
                mist->velocity[slot].z = (randomUnit() + -0.5f) * 0.7f;
                mist->velocity[slot].w = 0;
            } else {
                mist->velocity[slot].x = (randomUnit() + -0.5f) * 1.5f;
                mist->velocity[slot].y = -0.01f;
                mist->velocity[slot].z = (randomUnit() + -0.5f) * 1.5f;
                mist->velocity[slot].w = 0;
            }
            mist->tile[slot] = randomBelow(4);
            mist->radius[slot] = randomUnit() * 90 + 90;
            mist->alpha[slot] = 0;
            mist->life[slot] = (short)(randomBelow(600) + 600);
            ++mist->phase[slot];
            break;
        case 1:
            addVector(&mist->position[slot], &mist->position[slot], &mist->velocity[slot]);
            if (stageWind)
                addVector(&mist->position[slot], &mist->position[slot], &stageWind->velocity);
            mist->radius[slot] += (randomUnit() + -0.5f) * 0.2f;
            depth = distanceXYZ(&mist->center, &mist->position[slot]);
            if (depth < 1200)
                alpha = (short)truncateFloat((1200 - depth) / 1200 * 20);
            else
                alpha = 0;
            if (mist->alpha[slot] < alpha)
                ++mist->alpha[slot];
            else
                mist->alpha[slot] = (unsigned char)alpha;
            if (mist->life[slot] / 4 < alpha)
                mist->alpha[slot] = (unsigned char)(mist->life[slot] / 4);
            if (mist->life[slot])
                --mist->life[slot];
            else
                mist->phase[slot] = 0;
            if (distanceXZ(&mist->center, &mist->position[slot]) > 1200)
                mist->phase[slot] = 0;
        }
    }
    drawStageMist(data);
}

void drawStageMist(void *data)
{
    StageMist *current = (StageMist *)data;
    if (currentStage == 7 &&
        current->center.x >= -500 && current->center.x < 500 &&
        current->center.y >= -1000 && current->center.y < 0 &&
        current->center.z >= -500 && current->center.z < 500)
        return;
    renderStageMist(current);
}
