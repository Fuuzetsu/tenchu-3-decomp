#include "cut_lights.h"
#include "mission_event.h"
#include "tracked_effects.h"

struct CutFuse : Task {
    ModelLighting *model;
    short joint;
    Vec4 offset, position;
    short time;
    Fuse *fuse;
    short cut;
};

void updateCutFuse(void *data)
{
    CutFuse *effect = (CutFuse *)data;
    if ((stageSignals & EndStage) || !effect->time || effect->cut != eventCut ||
        !(missionFlags & SceneRunning) || (effect->model->renderFlags & 0x400)) {
        effect->fuse->life = 0;
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&effect->position, effect->model, effect->joint);
    addVector(&effect->position, &effect->position, &effect->offset);
}

Task *createCutFuse(ModelLighting *model, short joint, const Vec4 *offset)
{
    CutFuse *effect = (CutFuse *)createTask(updateCutFuse, 0, sizeof(CutFuse), "CutFz");
    if (effect) {
        effect->group = 17;
        effect->model = model;
        effect->joint = joint;
        copyVector(&effect->offset, offset);
        jointPosition(&effect->position, effect->model, effect->joint);
        addVector(&effect->position, &effect->position, &effect->offset);
        effect->time = 400;
        effect->cut = eventCut;
        effect->fuse = (Fuse *)createFuse(model, &effect->position);
    }
    return effect;
}
