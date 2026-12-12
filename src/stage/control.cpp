#include "area_loading.h"
#include "bamboo.h"
#include "block_pool.h"
#include "camera_data.h"
#include "continue.h"
#include "doors.h"
#include "enemy.h"
#include "linkage.h"
#include "model_frame.h"
#include "player_camera.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_maps.h"

DATA_SECTION Vec4 stageFocus = {};
DATA_SECTION void (*updateStageArea)(Vec4 *) = 0;
DATA_SECTION int (*stageBoxQuery)(Vec4 *) = 0;
DATA_SECTION int (*stageZoneCheck)() = 0;
DATA_SECTION unsigned short stageViewMode = 0;
DATA_SECTION unsigned stage7AreaFlags = 0;
DATA_SECTION signed char stage5LastArea = 0;
DATA_SECTION signed char stage5EnteredArea = 0;
DATA_SECTION signed char stage7CurrentArea = 0;
DATA_SECTION int stageMeshReserve = 0;
DATA_SECTION short unusedStageIndex = 0;
DATA_SECTION int unusedStageOffset = 0;
DATA_SECTION signed char unusedAreaSlots[8] = {};
DATA_SECTION signed char unusedStageLayer = 0;
DATA_SECTION signed char unusedStageMode = 0;

struct Stage4Group {
    unsigned char mask;
    int first, second;
    StageDrawNode nodes[2];
};

DATA_SECTION int stage4GroupCount = 0;
Stage4Group stage4Groups[2];

void updateStage(Actor *actor)
{
    if (!stageActive)
        return;
    if (mission->player)
        copyVector(&stageFocus, &actor->stagePosition);
    else {
        Vec4 *eye = &cameras[2].eye;
        copyVector(&stageFocus, eye);
    }
    updateStageArea(&stageFocus);
}

int inStageBox()
{
    Vec4 position;
    if (stageBoxQuery)
        return stageBoxQuery(&position);
    return 0;
}

int queryStageBox(Vec4 *position)
{
    if (stageBoxQuery)
        return stageBoxQuery(position);
    return 0;
}

int checkStageZone()
{
    if (stageZoneCheck)
        return stageZoneCheck();
    return 0;
}

// Disabling updates, retiring the outstanding read and freeing the maps
// happen on separate ticks. The script owns its own pair of buffers.
int releaseStage()
{
    int i;
    if (stageIsActive() == 1) {
        setStageActive(0);
        return 0;
    }
    if (areaLoadActive == 1) {
        finishAreaLoad();
        return 0;
    }
    if (!stageScriptReleased())
        return 0;
    for (i = 0; i < 16; ++i) {
        if (areaMaps[i]) {
            resourcePool.release((void **)&areaMaps[i]);
            areaMaps[i] = 0;
        }
    }
    for (i = 7; i >= 0; --i) {
        areaMeshes[i].close();
        areaDrawMeshes[i] = 0;
    }
    stageLoadStep = 0;
    for (i = 7; i >= 0; --i) {
        if (heightMaps[i]) {
            resourcePool.release((void **)&heightMaps[i]);
            heightMaps[i] = 0;
        }
    }
    stage4GroupCount = 0;
    releaseCameraData();
    return 1;
}

void resetStageResources()
{
    int i;
    unusedStageIndex = 0;
    unusedStageOffset = 0;
    setStageActive(0);
    stageMeshReserve = 0;
    for (i = 0; i < 8; ++i)
        areaSlots[i].bindings = areaBindingBuffers[i];
    for (i = 0; i < 8; ++i) {
        unusedAreaSlots[i] = 0;
        heightMaps[i] = 0;
    }
    for (i = 0; i < 16; ++i)
        areaMaps[i] = 0;
    stage5LastArea = 0;
    stage5EnteredArea = 0;
    currentArea = 0;
    stage7AreaFlags = 0;
    stageEffectFlags = 0;
    bambooCount = 0;
    for (i = 0; i < 2; ++i) {
        stage4Groups[i].first = 0;
        stage4Groups[i].second = 0;
    }
    stage4GroupCount = 0;
    stageBoxQuery = 0;
    stageFallZone = 0;
    selectEnemyLayer = 0;
    findHeightMap = 0;
    drawStageModel = 0;
    stageActorResponse = 0;
    stageZoneCheck = 0;
    alternateLighting = 0;
    activeEnemyVolumes = 0;
    clearCameraData();
}

void initStage()
{
    stageViewMode = 0;
    stageView = 0;
    cameraZone = 0;
    unusedStageMode = 0;
    unusedStageLayer = 0;
    stage7CurrentArea = 0;
    initAreaLoading();
    resetStageResources();
    resetMissionScript();
}

void resetStage()
{
    initStage();
}
