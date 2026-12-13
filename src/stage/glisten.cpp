#include "crystal.h"
#include "stage.h"
#include "terrain.h"
#include "view.h"

Glisten *startGlisten()
{
    Glisten *current = (Glisten *)createTask(updateGlisten, 23000, sizeof(Glisten), "Glisten");
    if (current) {
        current->alternate = drawGlisten;
        current->group = 17;
        current->delay = 0;
        current->phase = 0;
    }
    startCrystals();
    return current;
}

void updateGlisten(void *data)
{
    Glisten *current = (Glisten *)data;
    Vec4 drift;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        if (current->delay) {
            --current->delay;
        } else {
            subtractVector(&drift, &primaryCamera->target, &primaryCamera->eye);
            normalizedVector(&drift, &drift);
            scaleXYZ(&drift, &drift, 400);
            addVector(&current->center, &primaryCamera->eye, &drift);
            drift.x = (randomUnit() + -0.5f) * 800;
            drift.y = -100;
            drift.z = (randomUnit() + -0.5f) * 800;
            drift.w = 0;
            addVector(&current->position, &current->center, &drift);
            current->position.y = terrainMaterialHeight(&current->position, &current->material);
            current->position.y -= 10;
#define GLISTEN_DELAY
#define PULSE(field) current->field
#include "crystal_start.inl"
        }
        break;
#include "crystal_pulse.inl"
    }
    drawGlisten(data);
}

void drawGlisten(void *data)
{
    Glisten *current = (Glisten *)data;
    if (stageMaterial(current->material) != 2)
        return;
    renderGlisten(current);
}
