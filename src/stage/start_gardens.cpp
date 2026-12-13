#include "area_lights.h"
#include "area_loading.h"
#include "cut_effects.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "mission_event.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_scenery.h"
#include "stage_transition.h"

extern Vec4 stage4Ambient3, stage4Ambient8, stage5Ambient3, stage5Ambient8;
extern LightPreset stage5Group1[4];

struct TreePlacement {
    int model;
    Vec4 position;
    float heading;
};

DATA_SECTION TreePlacement stage4Trees[] = {
    {96, {2100, -6000, -16720, 1}, 0},
    {97, {2700, -6000, -16735, 1}, 0}
};

DATA_SECTION TreePlacement stage5Trees[] = {
    {98, {6408, -1200, -2538, 1}, 0},
    {98, {6439, -1200, -3638, 1}, 1.5707964f},
    {99, {5493, -1200, -6219, 1}, 0}
};

Task *createRain(int amount, ModelLighting *tree);
void createFireflies();
void createBats();
void createStage4Locks();
void createStage4Splash();
void createStage4Bodies();
void createStage5Npc();

int startStage4()
{
    int i;
    SceneryTask *tree;
    switch (stageLoadStep) {
    case 0:
        setAmbientColor(3, &stage4Ambient3);
        clearFlameLights();
        reserveFlameContacts(18);
        setupFlames(0, 16, 0, 1, 0x105);
        setupFlames(1, 2, 0, 1, 0x115);
        startFlameContacts();
        break;
    case 1:
        setupCandles(32, 5);
        break;
    case 2:
        createFireflies();
        createBats();
        createStage4Locks();
        break;
    case 3:
        for (i = 0; i < 2; ++i) {
            tree = (SceneryTask *)createTask(updateStage4Tree, 7000, sizeof(SceneryTask), "TREE");
            if (tree) {
                tree->alternate = drawScenery;
                tree->group = 17;
                loadActorModel(&tree->model, stage4Trees[i].model, 0);
                tree->model.flags |= 2;
                copyVector(&tree->model.position, &stage4Trees[i].position);
                tree->model.rotation.y = stage4Trees[i].heading;
                if (stage4Trees[i].model == 96)
                    initModelAnimation(&tree->model, 96, 2);
                else
                    initModelAnimation(&tree->model, 96, 3);
                setModelLights(&tree->model, 0, 1, 2, 3, 0);
                setAmbientColor(8, &stage4Ambient8);
                tree->model.ambientIndex = 8;
                tree->phase = 0;
                createRain(30, &tree->model);
            }
        }
        break;
    case 4:
        startStage4Cuts();
        startEvents();
        stage4GroupCount = 1;
        break;
    case 5:
        createStage4Splash();
        if (!stageLayout)
            createStage4Bodies();
        return 1;
    }
    ++stageLoadStep;
    return 0;
}

int startStage5()
{
    int current = 32;
    StagePropTask *fixture;
    int k;
    LargeSceneryTask *tree;
    switch (stageLoadStep) {
    case 0:
        setAmbientColor(3, &stage5Ambient3);
        for (k = 0; k < 3; ++k) {
            tree = (LargeSceneryTask *)createTask(updateStage5Tree, 7000, sizeof(LargeSceneryTask), "TREE");
            if (tree) {
                tree->alternate = drawScenery;
                tree->group = 17;
                loadActorModel(&tree->model, stage5Trees[k].model, 0);
                tree->model.flags |= 2;
                copyVector(&tree->model.position, &stage5Trees[k].position);
                tree->model.rotation.y = stage5Trees[k].heading;
                initModelAnimation(&tree->model, 98, 2);
                setModelLights(&tree->model, 32, 35, 33, 34, 0);
                setAmbientColor(8, &stage5Ambient8);
                tree->model.ambientIndex = 8;
                tree->phase = 0;
            }
        }
        break;
    case 1:
        placeStage5Flames();
        startStage5Cuts();
        loadAreaLights(stage5Group1, &current, 4);
        break;
    case 2:
        clearFlameLights();
        reserveFlameContacts(6);
        setupFlames(1, 6, 0, 1, 0x101);
        startFlameContacts();
        setupCandles(32, 5);
        break;
    case 3:
        if (stageLayout == 2) {
            createStage5Npc();
        } else if (!stageLayout) {
            fixture = (StagePropTask *)createTask(updateStage5Bird, 7000, sizeof(StagePropTask), "BIRD");
            if (fixture) {
                fixture->phase = 0;
                initLegacyItem(&fixture->model, (const int *)(stageObjectData + 0x3a90), 0, 354, 1);
                fixture->model.position.x = 2600.0f;
                fixture->model.position.y = -2603.0f;
                fixture->model.position.z = -3338.0f;
                fixture->swing = (randomUnit() - 0.5f) * 0.34906587f;
                fixture->secondaryAngle = fixture->swing;
                fixture->alternate = drawSceneryProp;
                fixture->group = 17;
            }
            fixture = (StagePropTask *)createTask(updateSceneryProp, 7000, sizeof(StagePropTask), "BELL");
            if (fixture) {
                fixture->phase = 0;
                fixture->swing = 0.0f;
                initLegacyItem(&fixture->model, (const int *)(stageObjectData + 0x2100), 0, 355, 1);
                fixture->model.position.x = 2015.0f;
                fixture->model.position.y = -2053.5974f;
                fixture->model.position.z = -2916.052f;
                fixture->alternate = drawSceneryProp;
                fixture->group = 17;
            }
        }
        break;
    case 4:
        startEvents();
        break;
    case 5:
        if (stageLayout == 1)
            stageEventFlags |= 0x1f00;
        return 1;
    }
    ++stageLoadStep;
    return 0;
}
