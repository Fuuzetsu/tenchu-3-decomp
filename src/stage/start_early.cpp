#include "area_loading.h"
#include "cut_effects.h"
#include "mission_event.h"
#include "player_camera.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_lights.h"
#include "stage_scenery.h"

extern Vec4 stage0Ambient3, stage1Ambient3;
void createStage0Splash();
void createStage1Splash();
void createStage0Boss();
void createStage1Door();

// Slots 0, 16 and 28 share the six startup ticks. Only slot 16
// places the girl and the two pieces of the bell tower.
int startStage0()
{
    LargeSceneryTask *actor;
    StagePropTask *bell;
    switch (stageLoadStep) {
    case 0:
        setAmbientColor(3, &stage0Ambient3);
        clearFlameLights();
        reserveFlameContacts(16);
        setupFlames(1, 16, 0, 1, 0x101);
        startFlameContacts();
        break;
    case 1:
        setupCandles(8, 0x15);
        break;
    case 2:
        if (currentStage == 16) {
            actor = (LargeSceneryTask *)createTask(updateStage16Girl, 7000, sizeof(LargeSceneryTask), "Girl");
            if (actor) {
                loadActorModel(&actor->model, 69, 0);
                initModelAnimation(&actor->model, 69, 5);
                actor->model.position.x = 12249.965f;
                actor->model.position.y = -162.13661f;
                actor->model.position.z = -6955.0166f;
                actor->model.rotation.y = 3.1415927f;
                actor->model.viewDetail[0] = 0x83;
                actor->alternate = updateStage16Girl;
                actor->group = 17;
            }
            bell = (StagePropTask *)createTask(updateStage16BellTower, 7000, sizeof(StagePropTask), "Tower");
            if (bell) {
                bell->phase = 0;
                bell->model.position.x = 12200.0f;
                bell->model.position.y = -159.0f;
                bell->model.position.z = -5050.0f;
                bell->alternate = drawStage16BellTower;
                bell->group = 17;
            }
            bell = (StagePropTask *)createTask(updateStage16BellTower, 7000, sizeof(StagePropTask), "Kane");
            if (bell) {
                bell->phase = 0;
                bell->model.position.x = 12237.0f;
                bell->model.position.y = -794.0f;
                bell->model.position.z = -5143.0f;
                bell->alternate = drawStage16BellTower;
                bell->group = 17;
            }
            startStage16Cuts();
        } else if (currentStage == 28) {
            createStage0Splash();
        } else {
            createStage0Splash();
            startStage0Cuts();
        }
        break;
    case 3:
        createBackgroundTask(stage0Background);
        break;
    case 4:
        stageView = 0;
        if (stageLayout == 2)
            createStage0Boss();
        if (!currentStage && !stageLayout)
            break;
        startStageAmbience();
        break;
    case 5:
        startEvents();
        return 1;
    }
    ++stageLoadStep;
    return 0;
}

int startStage1()
{
    switch (stageLoadStep) {
    case 0:
        stageView = 0;
        setAmbientColor(3, &stage1Ambient3);
        clearFlameLights();
        reserveFlameContacts(10);
        setupFlames(0, 7, 0, 1, 0x101);
        setupFlames(1, 3, 0, 1, 0x115);
        startFlameContacts();
        setupCandles(24, 0x15);
        break;
    case 1:
        createStage1Door();
        startStage1Cuts();
        createStage1Splash();
        break;
    case 2:
        createBackgroundTask(stage1Background);
        break;
    case 3:
        startEvents();
        return 1;
    }
    ++stageLoadStep;
    return 0;
}
