#include "camera_data.h"
#include "effect_render.h"
#include "draw_packets.h"
#include "legacy_files.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "player_camera.h"
#include "stage.h"
#include "stage30.h"

extern "C" float sinf(float radians);

struct HangingPlacement {
    int offset;
    Vec4 position;
    int option;
};

DATA_SECTION HangingPlacement stage30Decorations[22] = {
    {0, {6950, -2676, -6749.5f, 1}, -1},
    {0, {9250, -2676, -6749.5f, 1}, -1},
    {0, {9250, -2676, -9050.5f, 1}, -1},
    {0, {6950, -2676, -9050.5f, 1}, -1},
    {0, {6950, -2076, -6749.5f, 1}, -1},
    {0, {9250, -2076, -6749.5f, 1}, -1},
    {0, {9250, -2076, -9050.5f, 1}, -1},
    {0, {9056, -1886, -9516, 1}, -1},
    {0, {7145, -3243, -6945, 1}, -1},
    {0, {9055, -3243, -6945, 1}, -1},
    {0, {9055, -3243, -8855, 1}, -1},
    {0, {7145, -3243, -8855, 1}, -1},
    {0, {7145, -3243, -6945, 1}, -1},
    {0, {6950, -2076, -9050.5f, 1}, -1},
    {0, {3795, -2068, -905, 1}, -1},
    {0, {3795, -2088, -3295, 1}, -1},
    {0, {3795, -2098, -1860, 1}, -1},
    {0, {2105, -2068, -3295, 1}, -1},
    {0, {2427, -2088, -3295, 1}, -1},
    {0, {2115, -2088, -2340, 1}, -1},
    {0, {2950, -2078, -905, 1}, -1},
    {0, {2105, -2098, -905, 1}, -1}
};

void updateHangingProp(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    if (stageSignals & 1) {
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

#define HANGING_MESH(which)                                                            \
    initStageProp(&current->model, (const int *)(stageObjectData + stage30Decorations[i].offset), \
                  0, &stage30Scenery[which], 1)

void createHangingProps()
{
    StagePropTask *current;
    int i;
    for (i = 0; i < 22; ++i) {
        current = (StagePropTask *)createTask(updateHangingProp, 7000, sizeof(StagePropTask), "ANDO");
        if (current) {
            current->phase = 0;
            if (i == 21)
                current->wideSwing = 1;
            else
                current->wideSwing = 0;
            current->option = stage30Decorations[i].option;
            if (i < 14 && i != 7)
                HANGING_MESH(Bell);
            else if (i == 7)
                HANGING_MESH(PaperDoll);
            else if (i >= 14)
                HANGING_MESH(WindChime);
            copyVector(&current->model.position, &stage30Decorations[i].position);
            current->alternate = drawStageProp;
            current->group = 17;
        }
    }
}

void selectStage30View(signed char area)
{
    switch (area) {
    case 46:
    case 60:
        stageView = 1;
        cameraZone = 0;
        break;
    default:
        stageView = 0;
        cameraZone = 0;
    }
}
