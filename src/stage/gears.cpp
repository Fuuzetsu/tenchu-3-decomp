#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_scenery.h"

DATA_SECTION int gearFiles[] = {388, 389, 390, 391};
DATA_SECTION PropPlacement gearPositions[] = {
    {207392, {1685, -3250, -85, 1}},
    {607536, {1685, -3250, -285, 1}},
    {456560, {2410, -3675, -520, 1}},
    {302976, {2410, -3675, -170, 1}}
};

DATA_SECTION int largeGearFiles[] = {375, 376, 377, 378, 379, 380, 381, 382, 383, 384};
DATA_SECTION GearPlacement largeGears[] = {
    {1006832, {2920, -1000, -7715, 1}, 1, 0, 0, 0x1002},
    {1058368, {3530, -1130, -7585, 1}, 1, 1, 0, 0x1002},
    {1136016, {3530, -1140, -7325, 1}, 1, 0, 0, 0x1002},
    {1211648, {2540, -1140, -7235, 1}, 1, 0, 0, 0x1002},
    {1287328, {2330, -1150, -7535, 1}, 1, 1, 0, 0x1002},
    {956512, {2920, -1520, -7715, 1}, 1, 1, 0, 0x1002},
    {760928, {3060, -640, -8125, 1}, 0, 1, 0, 0x1002},
    {808512, {3060, -850, -7965, 1}, 0, 0, 0, 0x1002},
    {858576, {2710, -610, -7905, 1}, 0, 1, 0, 0x1002},
    {906240, {2710, -830, -7905, 1}, 0, 0, 0, 0x1002}
};

void drawGearPair(void *task)
{
    StagePropGroup *pair = (StagePropGroup *)task;
    if (!stageActive)
        return;
    for (pair->index = 0; pair->index < pair->count; ++pair->index) {
        advanceModelAnimation(&pair->models[pair->index]);
        updateModelBounds(&pair->models[pair->index]);
        drawModel(&pair->models[pair->index], 2);
    }
}

void updateGearPair(void *task)
{
    StagePropGroup *pair = (StagePropGroup *)task;
    if (stageSignals & EndStage) {
        pair->phase = 0;
        pair->update = releasePropGroup;
        pair->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    // Both sets use the same opposing rotation in the shipped code.
    if (pair->set) {
        pair->models[0].rotation.x = wrapAngle(pair->models[0].rotation.x + 0.017453292f);
        pair->models[1].rotation.x = wrapAngle(pair->models[1].rotation.x + -0.017453292f);
    } else {
        pair->models[0].rotation.x = wrapAngle(pair->models[0].rotation.x + 0.017453292f);
        pair->models[1].rotation.x = wrapAngle(pair->models[1].rotation.x + -0.017453292f);
    }
    if ((1 << stage7CurrentArea) & 0x40000) {
        for (pair->index = 0; pair->index < pair->count; ++pair->index) {
            advanceModelAnimation(&pair->models[pair->index]);
            updateModelBounds(&pair->models[pair->index]);
            drawModel(&pair->models[pair->index], 2);
        }
    }
}

void createStage7Gears()
{
    StagePropGroup *pair;
    pair = (StagePropGroup *)createTask(updateGearPair, 7000, sizeof(StagePropGroup), "GEAR");
    initLegacyItem(&pair->models[0], (const int *)(stageObjectData + gearPositions[0].offset), 0, gearFiles[0], 1);
    copyVector(&pair->models[0].position, &gearPositions[0].position);
    initLegacyItem(&pair->models[1], (const int *)(stageObjectData + gearPositions[1].offset), 0, gearFiles[1], 1);
    copyVector(&pair->models[1].position, &gearPositions[1].position);
    pair->count = 2;
    pair->set = 0;
    pair->alternate = drawGearPair;
    pair->group = 17;

    pair = (StagePropGroup *)createTask(updateGearPair, 7000, sizeof(StagePropGroup), "GEAR");
    initLegacyItem(&pair->models[0], (const int *)(stageObjectData + gearPositions[2].offset), 0, gearFiles[2], 1);
    copyVector(&pair->models[0].position, &gearPositions[2].position);
    initLegacyItem(&pair->models[1], (const int *)(stageObjectData + gearPositions[3].offset), 0, gearFiles[3], 1);
    copyVector(&pair->models[1].position, &gearPositions[3].position);
    pair->count = 2;
    pair->set = 1;
    pair->alternate = drawGearPair;
    pair->group = 17;
}

void drawLargeGear(void *task)
{
    LargeGear *gear = (LargeGear *)task;
    if (!stageActive)
        return;
    if (!((1 << stage7CurrentArea) & gear->areas))
        return;
    advanceModelAnimation(&gear->model);
    updateModelBounds(&gear->model);
    drawModel(&gear->model, 2);
}

void releaseLargeGear(void *task)
{
    LargeGear *gear = (LargeGear *)task;
    switch (gear->phase) {
    case 0:
        releaseLegacyModel(&gear->model);
        ++gear->phase;
        break;
    case 1:
        destroyTask(gear);
        break;
    }
}

void updateLargeGear(void *task)
{
    LargeGear *gear = (LargeGear *)task;
    if (stageSignals & EndStage) {
        gear->phase = 0;
        gear->update = releaseLargeGear;
        gear->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (!((1 << stage7CurrentArea) & gear->areas))
        return;
    if (!gear->reverse)
        gear->model.rotationAxis[gear->axis] = wrapAngle(gear->model.rotationAxis[gear->axis] + 0.017453292f);
    else
        gear->model.rotationAxis[gear->axis] = wrapAngle(gear->model.rotationAxis[gear->axis] + -0.017453292f);
    advanceModelAnimation(&gear->model);
    updateModelBounds(&gear->model);
    drawModel(&gear->model, 2);
}

void createStage7LargeGear()
{
    LargeGear *current;
    int i;
    for (i = 0; i < 10; ++i) {
        current = (LargeGear *)createTask(updateLargeGear, 7000, sizeof(LargeGear), "BGEAR");
        initLegacyItem(&current->model, (const int *)(stageObjectData + largeGears[i].offset),
                       0, largeGearFiles[i], 1);
        current->alternate = drawLargeGear;
        current->axis = largeGears[i].axis;
        current->reverse = largeGears[i].reverse;
        current->areas = largeGears[i].areas;
        copyVector(&current->model.position, &largeGears[i].position);
        current->group = 17;
    }
}
