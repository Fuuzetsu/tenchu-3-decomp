#include "legacy_files.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_scenery.h"

DATA_SECTION int stage3PropFiles[] = {263, 262, 260, 261};
DATA_SECTION SceneryPlacement stage3Props[] = {
    {685040, {17044, -288, -4478, 1}, 0x40},
    {683984, {15486, -1069, -4784, 1}, 8},
    {684336, {8459.505f, -1371.2346f, -4904.8994f, 1}, 0x1400000},
    {684688, {10104.101f, -1049.9408f, -4068.6006f, 1}, 0x1400000}
};

void updateSceneryFile(void *task)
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
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void createSceneryProp(const SceneryPlacement *placement, const char *path)
{
    StagePropTask *prop = (StagePropTask *)createTask(updateSceneryFile, 7000, sizeof(StagePropTask), "MITM");
    if (prop) {
        prop->phase = 0;
        prop->option = placement->option;
        initLegacyFile(&prop->model, (const int *)(stageObjectData + placement->offset), 0, path, 1);
        copyVector(&prop->model.position, &placement->position);
        prop->alternate = updateSceneryFile;
        prop->group = 17;
    }
}

void createStage3Props()
{
    for (int i = 0; i < 4; ++i)
        createSceneryProp(&stage3Props[i], legacyFiles[stage3PropFiles[i]]);
}
