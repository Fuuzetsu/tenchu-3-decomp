#include "blood_effects.h"
#include "snowfall.h"
#include "view.h"
#include "wind.h"

StageHaze *startStageHaze()
{
    StageHaze *current = (StageHaze *)createTask(updateStageHaze, 23000, sizeof(StageHaze), "Haze");
    int i;
    if (current) {
        current->alternate = drawStageHaze;
        current->group = 17;
        for (i = 0; i < 32; ++i)
            current->particles.phase[i] = 0;
    }
    return current;
}

void updateStageHaze(void *data)
{
    StageHaze *current = (StageHaze *)data;
    Vec4 offset;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&offset, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&offset, &offset);
    scaleXYZ(&offset, &offset, 200);
    addVector(&current->center, &primaryCamera->eye, &offset);
    updateHazeParticles(current, &current->particles);
    drawStageHaze(data);
}

void drawStageHaze(void *data)
{
    StageHaze *current = (StageHaze *)data;
    if (!showGroundMarks())
        return;
    drawHazeParticles(current, &current->particles);
}

void updateHazeParticles(StageHaze *effect, HazeParticles *layer)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 32; ++i) {
        switch (layer->phase[i]) {
        case 0:
            copyVector(&layer->position[i], &effect->center);
            layer->position[i].x += (randomUnit() + -0.5f) * 384;
            layer->position[i].z += (randomUnit() + -0.5f) * 384;
            layer->position[i].y += (randomUnit() + -0.5f) * 384;
            layer->velocity[i].x = (randomUnit() + -0.5f) * 2;
            layer->velocity[i].y = (randomUnit() + -0.5f) * 1;
            layer->velocity[i].z = (randomUnit() + -0.5f) * 2;
            layer->velocity[i].w = 0;
            layer->tile[i] = (short)randomBelow(4);
            layer->size[i] = 150;
            layer->alpha[i] = 0;
            layer->timer[i] = (short)randomBelow(200);
            ++layer->phase[i];
            break;
        case 1:
            if (stageWind) {
                scaleXYZ(&drift, &stageWind->velocity, 1);
                addVector(&layer->position[i], &layer->position[i], &drift);
            }
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            if (distanceSquared(&layer->position[i], &effect->center) < 57600) {
                if (layer->alpha[i] < layer->timer[i] / 10) {
                    if (!(layer->timer[i] % 10))
                        ++layer->alpha[i];
                } else
                    layer->alpha[i] = (unsigned char)(layer->timer[i] / 10);
            } else {
                if (layer->alpha[i])
                    --layer->alpha[i];
                else
                    layer->phase[i] = 0;
            }
            if (layer->timer[i])
                --layer->timer[i];
            else
                layer->phase[i] = 0;
        }
    }
}

void drawHazeParticles(StageHaze *effect, HazeParticles *layer)
{
    renderHazeParticles(effect, layer);
}
