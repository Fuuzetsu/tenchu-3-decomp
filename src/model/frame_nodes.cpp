#include "legacy_files.h"
#include "linkage.h"
#include "model.h"
#include "model_frame.h"
#include "skill_demo.h"

extern "C" void *memset(void *dest, int value, unsigned size);

DATA_SECTION DeferredStageDraws deferredStage = {};
DATA_SECTION int modelHighlight = 0;
DATA_SECTION int highlightLevel = 0;
DATA_SECTION ModelLighting *remoteEffectModels[32] = {};
DATA_SECTION int remoteEffectIds[32] = {};
DATA_SECTION int remoteEffectCount = 0;

void DeferredStageDraws::reset()
{
    memset(this, 0, sizeof(*this));
}

void DeferredStageDraws::enqueue(StageMesh *mesh, unsigned group, unsigned part)
{
    if (count == 10)
        return;
    meshes[count] = mesh;
    groups[count] = group;
    parts[count] = part;
    ++count;
}

void DeferredStageDraws::draw()
{
    for (unsigned i = 0; i < count; ++i)
        if (meshes[i] && meshes[i]->loaded)
            meshes[i]->drawDeferred(groups[i], parts[i]);
    for (unsigned j = 0; j < 10; ++j)
        meshes[j] = 0;
    count = 0;
}

// All six callers pass a third argument. This build ignores it.
void initStageDraw(StageDrawNode *node, StageMesh *mesh, int alternate)
{
    node->unknown710 = 0;
    node->unknown708 = 0;
    node->unknown70c = 0;
    node->sortKey = 0;
    node->drawType = 11;
    node->next = 0;
    node->previous = (ModelDrawNode *)-1;
    node->unknown700 = 0;
    node->unknown704 = 0;
    copyMatrix(&node->transform, &identity);
    setOrigin(&node->position);
    zeroVector(&node->angles);
    zeroVector(&node->offset);
    node->mesh = mesh;
}

void drawStageMesh(ModelDrawNode *node, int mode)
{
    if (!(demoFlags & 1)) {
        ((StageDrawNode *)node)->mesh->draw();
        drawStageCloth();
    }
}

void drawModelAxes(ModelLighting *model, int mode)
{
    Model *instance = model->instance;
    instance->drawJointAxes();
}

void setModelHighlight(int level, int red, int green, int blue, int alpha)
{
    modelHighlight = 1;
    highlightLevel = level;
}

void queueRemoteEffect(ModelLighting *model, int id)
{
    if (remoteEffectCount < 32) {
        remoteEffectModels[remoteEffectCount] = model;
        remoteEffectIds[remoteEffectCount] = id;
        ++remoteEffectCount;
    }
}
