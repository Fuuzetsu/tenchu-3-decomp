#include "stage_props.h"
#include "model_draw.h"
#include "model_motion.h"

void drawStageProp(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void releaseStageProp(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    switch (prop->phase) {
    case 0:
        releaseLegacyModel(&prop->model);
        ++prop->phase;
        break;
    default:
        destroyTask(prop);
    }
}
