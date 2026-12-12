#include "stage_props.h"
#include "stage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "linkage.h"

DATA_SECTION int propFiles0[] = {107, 108, 109, 110, 111};
DATA_SECTION int propFiles4[] = {112, 113, 114, 115};
DATA_SECTION int propFiles29[] = {117, 118, 116};
DATA_SECTION int propFiles30[] = {120, 121, 119};
DATA_SECTION int propOffsets0[] = {0x4ac0, 0x8520, 0x1be30, 0x27400, 0x24bc0};
DATA_SECTION int propOffsets3[2] = {};
DATA_SECTION int propOffsets4[] = {0, 0x136f0, 0x184a0, 0x15c60};
DATA_SECTION int *propOffsets[31] = {
    propOffsets0, 0, 0, propOffsets3, propOffsets4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    propOffsets0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, propOffsets0, 0, 0
};

#define PROP_RESOURCE(p) ((const int *)(stageObjectData + propOffsets[currentStage][(p)->geometry->index]))

void initBreakable(void *task)
{
    BreakableProp *prop = (BreakableProp *)task;
    switch (currentStage) {
    case 0:
    case 16:
    case 28:
        initLegacyItem(&prop->model, PROP_RESOURCE(prop), 0, propFiles0[prop->geometry->index], 1);
        break;
    case 4:
        initLegacyItem(&prop->model, PROP_RESOURCE(prop), 0, propFiles4[prop->geometry->index], 1);
        break;
    case 29:
        initLegacyItem(&prop->model, 0, 0, propFiles29[prop->geometry->index], 1);
        break;
    case 30:
        initLegacyItem(&prop->model, 0, 0, propFiles30[prop->geometry->index], 1);
    }
    prop->model.position.x = prop->geometry->origin.x;
    prop->model.position.y = prop->geometry->origin.y;
    prop->model.position.z = prop->geometry->origin.z;
    prop->model.position.w = 1.0f;
    prop->model.rotation.y = prop->geometry->origin.w;
    prop->alternate = drawBreakable;
    prop->update = updateBreakable;
    prop->group = 16;
}

void drawBreakable(void *task)
{
    BreakableProp *prop = (BreakableProp *)task;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 0);
}

void releaseBreakable(void *task)
{
    BreakableProp *prop = (BreakableProp *)task;
    releaseLegacyModel(&prop->model);
    destroyTask(prop);
}
