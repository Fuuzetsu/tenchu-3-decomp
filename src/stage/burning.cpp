#include "joint_flames.h"
#include "linkage.h"
#include "ofuda.h"
#include "send_effect.h"

DATA_SECTION BurningManager *burningManager = 0;

BurningManager *createBurningManager()
{
    BurningManager *manager = (BurningManager *)createTask(updateBurningManager, 0, sizeof(BurningManager), "Bmana");
    int slot;
    if (manager) {
        manager->group = 17;
        for (slot = 0; slot < 10; ++slot) {
            manager->fires[slot] = 0;
            manager->active[slot] = 0;
        }
    }
    burningManager = manager;
    return burningManager;
}

void updateBurningManager(void *task)
{
    BurningManager *manager = (BurningManager *)task;
    int slot;
    if (stageSignals & EndStage) {
        burningManager = 0;
        destroyTask((Task *)task);
        return;
    }
    for (slot = 0; slot < 10; ++slot) {
        if (manager->active[slot] && manager->fires[slot]->life <= 1)
            manager->active[slot] = 0;
    }
}

Task *startBurning(ModelLighting *model)
{
    int i;
    RECORD_MODEL_EFFECT(2, model);
    for (i = 0; i < 10; ++i) {
        if (burningManager->active[i] && model == burningManager->fires[i]->model) {
            burningManager->fires[i]->life = 120;
            return burningManager->fires[i];
        }
    }
    for (i = 0; i < 10; ++i) {
        if (!burningManager->active[i]) {
            burningManager->fires[i] = createBurning(model);
            burningManager->active[i] = 1;
            return burningManager->fires[i];
        }
    }
    return 0;
}

#define SINGLE_ANCHOR(model) \
    ((model)->modelId == 41 || (model)->modelId == 55 || (model)->modelId == 56 || (model)->modelId == 57)

JointFlames *createBurning(ModelLighting *model)
{
    JointFlames *fire = (JointFlames *)createTask(updateBurning, 23000, sizeof(JointFlames), "Burning");
    if (fire) {
        fire->alternate = drawBurning;
        fire->group = 17;
        fire->model = model;
        if (SINGLE_ANCHOR(fire->model))
            fire->jointCount = 1;
        else
            fire->jointCount = 11;
        fire->life = 120;
        fire->phase = 0;
        fire->model->lightScale.x = 32;
        fire->model->lightScale.y = 32;
        fire->model->lightScale.z = 32;
        fire->model->lightScale.w = 128;
    }
    return fire;
}

Task *createKWarp(ModelLighting *model)
{
    JointFlames *warp;
    Vec4 position;
    RECORD_MODEL_EFFECT(89, model);
    warp = (JointFlames *)createTask(updateKWarp, 23000, sizeof(JointFlames), "KWarp");
    if (warp) {
        warp->alternate = drawKWarp;
        warp->group = 17;
        warp->model = model;
        if (SINGLE_ANCHOR(warp->model))
            warp->jointCount = 1;
        else
            warp->jointCount = 11;
        warp->life = 20;
        warp->phase = 0;
        jointPosition(&position, warp->model, 9);
        createOfudaEnd(&position, 0);
    }
    return warp;
}
