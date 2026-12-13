#include "model_draw.h"
#include "screen.h"
#include "stage.h"
#include "stage_scenery.h"

void releaseScenery(void *task)
{
    SceneryTask *prop = (SceneryTask *)task;
    switch (prop->phase) {
    case 0:
        releaseActorModel(&prop->model);
        ++prop->phase;
        break;
    default:
        destroyTask(prop);
    }
}

#define CHECK_RELEASE(callback) \
    if (stageSignals & EndStage) { \
        prop->phase = 0; \
        prop->update = callback; \
        prop->alternate = 0; \
        return; \
    }

void updateStage4Tree(void *task)
{
    SceneryTask *prop = (SceneryTask *)task;
    CHECK_RELEASE(releaseScenery)
    advanceModelAnimation(&prop->model);
    drawActorModel(&prop->model, 2);
}

void updateStage5Tree(void *task)
{
    SceneryTask *prop = (SceneryTask *)task;
    CHECK_RELEASE(releaseScenery)
    if (!(activeAreaMask & 16))
        return;
    advanceModelAnimation(&prop->model);
    drawActorModel(&prop->model, 2);
}

void drawScenery(void *task)
{
    SceneryTask *prop = (SceneryTask *)task;
    drawActorModel(&prop->model, 2);
}

int sceneryEventIndex()
{
    return stageEventIndex;
}

void updateStage16Girl(void *task)
{
    SceneryTask *prop = (SceneryTask *)task;
    CHECK_RELEASE(releaseScenery)
    if (!stageActive)
        return;
    if (!(missionFlags & 1) && sceneryEventIndex() < 3) {
        if (!(gameFlags & GamePaused))
            advanceModelAnimation(&prop->model);
        drawActorModel(&prop->model, 2);
    }
}

void updateStage16BellTower(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    CHECK_RELEASE(releaseStageProp)
    if (!stageActive)
        return;
    if (!(missionFlags & 1) && sceneryEventIndex() < 1) {
        advanceModelAnimation(&prop->model);
        updateModelBounds(&prop->model);
        drawModel(&prop->model, 2);
    }
}

void drawStage16BellTower(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    if (!(missionFlags & 1) && sceneryEventIndex() < 1)
        drawModel(&prop->model, 2);
}

void updateSceneryProp(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    CHECK_RELEASE(releaseStageProp)
    if (!stageActive)
        return;
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}

void drawSceneryProp(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    drawModel(&prop->model, 2);
}

void updateStage5Bird(void *task)
{
    StagePropTask *prop = (StagePropTask *)task;
    CHECK_RELEASE(releaseStageProp)
    if (!stageActive)
        return;
    if (prop->phase <= 0) {
        prop->phase = (unsigned short)(randomBelow(40) + 40);
        prop->swing = randomUnit() * 0.34906587f;
    }
    {
        float delta = prop->swing - prop->secondaryAngle;
        if (delta > 0.0034906587f)
            prop->secondaryAngle += 0.0034906587f;
        else if (delta < -0.0034906587f)
            prop->secondaryAngle -= 0.0034906587f;
        else {
            prop->secondaryAngle = prop->swing;
            --prop->phase;
        }
    }
    prop->model.rotation.y = wrapAngle(prop->model.rotation.y + prop->secondaryAngle);
    advanceModelAnimation(&prop->model);
    updateModelBounds(&prop->model);
    drawModel(&prop->model, 2);
}
#undef CHECK_RELEASE
