#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_scenery.h"

extern "C" float cosf(float radians);
extern "C" float sinf(float radians);

DATA_SECTION int stage3LampFiles[] = {255, 255, 256, 256, 256, 256, 257, 258, 259};
DATA_SECTION SceneryPlacement stage3Lamps[] = {
    {484464, {16750.396f, -743, -2598.8003f, 1}, -1},
    {484464, {17162.1f, -743, -2598.8003f, 1}, -1},
    {615616, {16848.434f, -1257.142f, -2573.8196f, 1}, -1},
    {615616, {16849.303f, -756, -3548.5999f, 1}, -1},
    {615616, {16849.303f, -882, -3237.2998f, 1}, -1},
    {615616, {16849.303f, -1178, -2857.2996f, 1}, -1},
    {451520, {17004.074f, -1233, -3715.3184f, 1}, -1},
    {648560, {16099, -1582, -5272, 1}, -1},
    {787840, {7608.0986f, -1271.7991f, -1832.8998f, 1}, -1}
};

DATA_SECTION int stage6LampFiles[] = {361, 361, 362, 362, 362, 362, 362, 362, 362, 362};
DATA_SECTION PropPlacement stage6Lamps[] = {
    {2496, {2293, -6530, -876, 1}},
    {2496, {2293, -6530, -3087, 1}},
    {0, {2910, -5979, -1670, 1}},
    {0, {1922, -5979, -2950, 1}},
    {0, {1924, -5979, -1467, 1}},
    {0, {1922, -5292, -3341, 1}},
    {0, {2910, -5292, -3293, 1}},
    {0, {2607, -5292, -1142, 1}},
    {0, {2910, -5623, -2243, 1}},
    {0, {2607, -5623, -3293, 1}}
};

DATA_SECTION int stage29LampFiles[] = {465, 465, 465, 465, 465, 465, 465};
DATA_SECTION SceneryPlacement stage29Lamps[] = {
    {0, {3199, -1704, -4646, 1}, -1},
    {0, {3199, -1704, -3596, 1}, -1},
    {0, {2499, -1704, -3596, 1}, -1},
    {0, {1299, -1704, -3896, 1}, -1},
    {0, {1299, -1704, -6396, 1}, -1},
    {0, {1899, -1704, -6396, 1}, -1},
    {0, {2499, -1704, -6396, 1}, -1}
};

void updateStage3Lamp(void *task)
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
    if (!(activeAreaMask & prop->option))
        return;
    switch (prop->phase) {
    case 0:
        prop->swing = randomUnit() * 2.0f * 3.1415927f;
        prop->secondaryAngle = randomUnit() * 2.0f * 3.1415927f;
        ++prop->phase;
    case 1:
        prop->swing = wrapAngle(prop->swing + 0.0087266462f);
        prop->secondaryAngle = wrapAngle(prop->secondaryAngle + 0.017453292f);
    }
    if (!prop->wideSwing)
        prop->model.rotation.y = sinf(absoluteValue(prop->swing)) * 45.0f * 0.017453292f;
    else
        prop->model.rotation.y = sinf(absoluteValue(prop->swing)) * 180.0f * 0.017453292f;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void createStage3Lamps()
{
    StagePropTask *current;
    int i;
    for (i = 0; i < 9; ++i) {
        current = (StagePropTask *)createTask(updateStage3Lamp, 7000, sizeof(StagePropTask), "ANDO");
        if (current) {
            current->phase = 0;
            if (i == 8)
                current->wideSwing = 1;
            else
                current->wideSwing = 0;
            current->option = stage3Lamps[i].option;
            initLegacyItem(&current->model, (const int *)(stageObjectData + stage3Lamps[i].offset),
                           0, stage3LampFiles[i], 1);
            copyVector(&current->model.position, &stage3Lamps[i].position);
            current->alternate = drawStageProp;
            current->group = 17;
        }
    }
}

void updateStage6Lamp(void *task)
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
    if (!(activeAreaMask & 0x20000))
        return;
    switch (prop->phase) {
    case 0:
        prop->swing = randomUnit() * 2.0f * 3.1415927f;
        prop->secondaryAngle = randomUnit() * 2.0f * 3.1415927f;
        ++prop->phase;
    case 1:
        prop->swing = wrapAngle(prop->swing + 0.0087266462f);
        prop->secondaryAngle = wrapAngle(prop->secondaryAngle + 0.017453292f);
    }
    prop->model.rotation.x = cosf(prop->secondaryAngle) * 4.0f * 0.017453292f;
    prop->model.rotation.y = sinf(absoluteValue(prop->swing)) * 45.0f * 0.017453292f;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void createStage6Lamps()
{
    StagePropTask *current;
    int i;
    for (i = 0; i < 10; ++i) {
        current = (StagePropTask *)createTask(updateStage6Lamp, 7000, sizeof(StagePropTask), "ANDO");
        if (current) {
            current->phase = 0;
            initLegacyItem(&current->model, (const int *)(stageObjectData + stage6Lamps[i].offset),
                           0, stage6LampFiles[i], 1);
            copyVector(&current->model.position, &stage6Lamps[i].position);
            current->alternate = drawStageProp;
            current->group = 17;
        }
    }
}

void updateStage29Lamp(void *task)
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
    switch (prop->phase) {
    case 0:
        prop->swing = randomUnit() * 2.0f * 3.1415927f;
        prop->secondaryAngle = randomUnit() * 2.0f * 3.1415927f;
        ++prop->phase;
    case 1:
        prop->swing = wrapAngle(prop->swing + 0.0087266462f);
        prop->secondaryAngle = wrapAngle(prop->secondaryAngle + 0.017453292f);
    }
    if (!prop->wideSwing)
        prop->model.rotation.y = sinf(absoluteValue(prop->swing)) * 45.0f * 0.017453292f;
    else
        prop->model.rotation.y = sinf(absoluteValue(prop->swing)) * 180.0f * 0.017453292f;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void createStage29Lamps()
{
    StagePropTask *current;
    int i;
    for (i = 0; i < 7; ++i) {
        current = (StagePropTask *)createTask(updateStage29Lamp, 7000, sizeof(StagePropTask), "ANDO");
        if (current) {
            current->phase = 0;
            if (i == 6)
                current->wideSwing = 1;
            else
                current->wideSwing = 0;
            current->option = stage29Lamps[i].option;
            initLegacyItem(&current->model, (const int *)(stageObjectData + stage29Lamps[i].offset),
                           0, stage29LampFiles[i], 1);
            copyVector(&current->model.position, &stage29Lamps[i].position);
            current->alternate = drawStageProp;
            current->group = 17;
        }
    }
}
