#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_scenery.h"

DATA_SECTION int stage1DoorFiles[] = {206, 207, 208, 209};
DATA_SECTION PropPlacement stage1DoorPositions[] = {
    {271936, {22200, -600, -9900, 1}},
    {288240, {22200, -600, -9900, 1}},
    {304544, {22200, -600, -9900, 1}},
    {320848, {22200, -600, -9900, 1}}
};

DATA_SECTION int stage2DoorFiles[] = {221, 223};
DATA_SECTION PropPlacement stage2DoorPositions[] = {
    {29248, {595.3478f, -256.88193f, -6407.269f, 1}},
    {43952, {818.1068f, -257.76556f, -5744.5825f, 1}}
};

// The tables have three entries, but the task loop stops after two.
DATA_SECTION int stage2PropFiles[] = {236, 237, 233};
DATA_SECTION PropPlacement stage2PropPositions[] = {
    {270560, {4403.4863f, -230.98482f, -588.5046f, 1}},
    {265760, {4403.4863f, -231.11125f, -730.99384f, 1}},
    {110304, {2538.9983f, -776.5622f, -1740.804f, 1}}
};

DATA_SECTION PropPlacement stage4LockPosition[] = {
    {189392, {7367.896f, -4975.022f, -11711.73f, 1}}
};

DATA_SECTION Vec4 stage8FencePositions[] = {
    {4816, -3220.3f, -13523, 1},
    {5897, -3166.2f, -12758, 1},
    {5410, -3154.8f, -13624, 1}
};

DATA_SECTION int stage26GrassFiles[] = {455, 456, 457, 458, 459, 460};
DATA_SECTION PropPlacement stage26Grass[] = {
    {24848, {8081, -56, -9695, 1}},
    {18592, {8124, -121, -9405, 1}},
    {12512, {7919, -94, -9327, 1}},
    {31104, {7905, -89, -8836, 1}},
    {6256, {7925, -77, -8418, 1}},
    {0, {8031, -124, -8181, 1}}
};

void releaseStageMechanism(void *task)
{
    StageMechanism *prop = (StageMechanism *)task;
    switch (prop->phase) {
    case 0:
        releaseLegacyModel(&prop->model);
        ++prop->phase;
        break;
    default:
        destroyTask(prop);
    }
}

void releasePropGroup(void *task)
{
    StagePropGroup *prop = (StagePropGroup *)task;
    switch (prop->phase) {
    case 0:
        for (prop->index = 0; prop->index < prop->count; ++prop->index)
            releaseLegacyModel(&prop->models[prop->index]);
        ++prop->phase;
        break;
    default:
        destroyTask(prop);
    }
}

void releaseSceneryActor(void *task)
{
    Actor *actor = (Actor *)task;
    switch (actor->phase) {
    case 0:
        releaseActorModel(&actor->lighting);
        ++actor->phase;
        break;
    default:
        destroyTask(actor);
    }
}

void updateStage1Door(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    if (stageSignals & EndStage) {
        prop->phase = 0;
        prop->update = releaseStageProp;
        prop->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void createStage1Door()
{
    StagePropTask *current;
    int i;
    for (i = 0; i < 4; ++i) {
        current = (StagePropTask *)createTask(updateStage1Door, 7000, sizeof(StagePropTask), "DOOR");
        initLegacyItem(&current->model, (const int *)(stageObjectData + stage1DoorPositions[i].offset),
                       0, stage1DoorFiles[i], 1);
        current->model.position.x = stage1DoorPositions[i].position.x;
        current->model.position.y = stage1DoorPositions[i].position.y;
        current->model.position.z = stage1DoorPositions[i].position.z;
        current->phase = 0;
        current->alternate = updateStage1Door;
        current->group = 17;
    }
}

void updateStage2Door(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    if (stageSignals & EndStage) {
        prop->phase = 0;
        prop->update = releaseStageProp;
        prop->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (!areaIsActive(&prop->model.position, 0))
        return;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void createStage2Doors()
{
    StagePropTask *door;
    door = (StagePropTask *)createTask(updateStage2Door, 7000, sizeof(StagePropTask), "FDR0");
    initLegacyItem(&door->model, (const int *)(stageObjectData + stage2DoorPositions[0].offset),
                   0, stage2DoorFiles[0], 1);
    copyVector(&door->model.position, &stage2DoorPositions[0].position);
    door->alternate = updateStage2Door;
    door->group = 17;

    door = (StagePropTask *)createTask(updateStage2Door, 7000, sizeof(StagePropTask), "FDR1");
    initLegacyItem(&door->model, (const int *)(stageObjectData + stage2DoorPositions[1].offset),
                   0, stage2DoorFiles[1], 1);
    copyVector(&door->model.position, &stage2DoorPositions[1].position);
    door->alternate = updateStage2Door;
    door->group = 17;
}

void updateStage2Prop(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    if (stageSignals & EndStage) {
        prop->phase = 0;
        prop->update = releaseStageProp;
        prop->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    if (!areaIsActive(&prop->model.position, 0))
        return;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void createStage2Props()
{
    StagePropTask *current;
    int i;
    for (i = 0; i < 2; ++i) {
        current = (StagePropTask *)createTask(updateStage2Prop, 7000, sizeof(StagePropTask), "POBJ");
        if (current) {
            current->phase = 0;
            initLegacyItem(&current->model, (const int *)(stageObjectData + stage2PropPositions[i].offset),
                           0, stage2PropFiles[i], 1);
            copyVector(&current->model.position, &stage2PropPositions[i].position);
            current->alternate = updateStage2Prop;
            current->group = 17;
        }
    }
}

void createStage4Locks()
{
    StagePropTask *lock = (StagePropTask *)createTask(updateSceneryFile, 7000, sizeof(StagePropTask), "LOCK");
    if (lock) {
        lock->phase = 0;
        lock->option = 0x200;
        initLegacyItem(&lock->model, (const int *)(stageObjectData + stage4LockPosition[0].offset), 0, 325, 1);
        copyVector(&lock->model.position, &stage4LockPosition[0].position);
        lock->alternate = updateSceneryFile;
        lock->group = 17;
    }
}

void updateStage8Fence(void *task)
{
    StagePropGroup *fence = (StagePropGroup *)task;
    if (stageSignals & EndStage) {
        fence->phase = 0;
        fence->update = releasePropGroup;
        fence->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    if (!(activeAreaMask & 0x80))
        return;
    for (fence->index = 0; fence->index < 3; ++fence->index) {
        advanceModelAnimation(&fence->models[fence->index]);
        updateModelBounds(&fence->models[fence->index]);
        drawModel(&fence->models[fence->index], 2);
    }
}

void createStage8Fence()
{
    StagePropGroup *current;
    int i;
    current = (StagePropGroup *)createTask(updateStage8Fence, 7000, sizeof(StagePropGroup), "FENS");
    for (i = 0; i < 3; ++i) {
        initLegacyItem(&current->models[i], 0, 0, 425 + i, 1);
        copyVector(&current->models[i].position, &stage8FencePositions[i]);
    }
    current->alternate = updateStage8Fence;
    current->group = 17;
    current->phase = 0;
    current->count = 3;
}

void updateStage9Door(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    if (stageSignals & EndStage) {
        prop->phase = 0;
        prop->update = releaseStageProp;
        return;
    }
    if (!stageActive)
        return;
    if (!(missionFlags & 2))
        return;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

int handleProp9(CollisionGroup *geometry)
{
    StagePropTask *door;
    switch (geometry->index) {
    case 0:
        geometry->flags |= GroupDisabled;
        break;
    case 1:
        door = (StagePropTask *)createTask(updateStage9Door, 7000, sizeof(StagePropTask), "BDOR");
        if (door) {
            door->phase = 0;
            initLegacyItem(&door->model, (const int *)(stageObjectData + 0x12a20), 0, 432, 1);
            door->model.position.x = 1500;
            door->model.position.y = -1300;
            door->model.position.z = -2450;
            door->model.position.w = 1;
            door->alternate = updateStage9Door;
            door->group = 17;
        }
        break;
    }
    return 1;
}

void createStage26Grass()
{
    StagePropTask *current;
    int i;
    for (i = 0; i < 6; ++i) {
        current = (StagePropTask *)createTask(updateSceneryProp, 7000, sizeof(StagePropTask), "GRASS");
        initLegacyItem(&current->model, (const int *)(stageObjectData + stage26Grass[i].offset),
                       0, stage26GrassFiles[i], 1);
        copyVector(&current->model.position, &stage26Grass[i].position);
        current->alternate = updateSceneryProp;
        current->group = 17;
    }
}
