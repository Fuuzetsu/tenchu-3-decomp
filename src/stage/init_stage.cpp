#include "area_loading.h"
#include "doors.h"
#include "enemy.h"
#include "light_patch.h"
#include "linkage.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_maps.h"
#include "stage_props.h"

DATA_SECTION unsigned short stage5AreaLayer = 0;
DATA_SECTION unsigned *stage5DrawTable = 0;
DATA_SECTION unsigned stage5DrawMasks[18] = {
    0xffffffff, 6, 6, 21, 21, 21, 5, 46, 42, 42, 25, 29, 21, 6, 6, 6, 5, 5
};
DATA_SECTION AreaBinding *stage9EventBindings = 0;

// Install the callbacks once. Loading can then yield across several
// ticks before the door and prop tasks are allowed to run.
int initStage0()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        if (!currentStage)
            stageBoxQuery = queryStage0Box;
        else
            stageBoxQuery = 0;
        stageFallZone = 0;
        selectEnemyLayer = 0;
        findHeightMap = stage0HeightMap;
        drawStageModel = animateStageModel;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        alternateHeightMap = heightMaps[3];
        if (!currentStage)
            updateStageArea = updateStage0Area;
        else
            updateStageArea = updateStage16Area;
        alternateLighting = stage0Lighting;
    }
    if (!loadInitialAreas())
        return 0;
    createDoors();
    initShardSlots();
    return 1;
}

int initStage1()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = queryStage1Box;
        stageFallZone = stage1FallZone;
        selectEnemyLayer = 0;
        drawStageModel = animateStageModel;
        findHeightMap = stage1HeightMap;
        updateStageArea = updateStage1Area;
        alternateLighting = stage1Lighting;
    }
    if (!loadInitialAreas())
        return 0;
    initShardSlots();
    return 1;
}

int initStage2()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = queryStage2Box;
        stageFallZone = stage2FallZone;
        selectEnemyLayer = stage2EnemyLayer;
        findHeightMap = firstHeightMap;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        alternateLighting = stage2Lighting;
        updateStageArea = updateStage2Area;
        drawStageModel = animateStageModel;
    }
    if (!loadInitialAreas())
        return 0;
    createDoors();
    return 1;
}

int initStage3()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = queryStage3Box;
        stageFallZone = 0;
        selectEnemyLayer = 0;
        findHeightMap = stage3HeightMap;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        alternateLighting = stage3Lighting;
        drawStageModel = animateStageModel;
        updateStageArea = updateStage3Area;
    }
    if (!loadInitialAreas())
        return 0;
    createDoors();
    return 1;
}

int initStage4()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = queryStage4Box;
        stageFallZone = stage4FallZone;
        updateStageArea = updateStage4Area;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        alternateLighting = stage4Lighting;
    }
    if (!loadInitialAreas())
        return 0;
    initShardSlots();
    createStage4Gate();
    return 1;
}

int initStage5()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        drawStageModel = animateStageModel;
        stageBoxQuery = 0;
        stageFallZone = 0;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        alternateLighting = stage5Lighting;
        switch (stageLayout) {
        case 0:
            stage5AreaLayer = 0;
            stage5DrawTable = stage5DrawMasks;
            break;
        case 1: case 2:
            stage5AreaLayer = 2;
            stage5DrawTable = stage5DrawMasks;
            break;
        }
        updateStageArea = updateStage5Area;
    }
    if (!loadInitialAreas())
        return 0;
    return 1;
}

int initStage6()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = queryStage6Box;
        stageFallZone = stage6FallZone;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        drawStageModel = animateStageModel;
        updateStageArea = updateStage6Area;
        alternateLighting = stage6Lighting;
    }
    if (!loadInitialAreas())
        return 0;
    return 1;
}

int initStage7()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = 0;
        stageFallZone = stage7FallZone;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        stageActorResponse = stage7ActorResponse;
        stageZoneCheck = checkStage7Zone;
        updateStageArea = updateStage7Area;
        alternateLighting = stage7Lighting;
    }
    if (!loadInitialAreas())
        return 0;
    return 1;
}

int initStage8()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = 0;
        stageFallZone = stage8FallZone;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        drawStageModel = animateStageModel;
        updateStageArea = updateStage8Area;
    }
    if (!loadInitialAreas())
        return 0;
    return 1;
}

int initStage9()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = 0;
        stageFallZone = stage9FallZone;
        selectEnemyLayer = stage9EnemyLayer;
        findHeightMap = stage9HeightMap;
        drawStageModel = animateStageModel;
        updateStageArea = updateStage9Area;
    }
    if (!loadInitialAreas())
        return 0;
    if (!stageLayout)
        stage9EventBindings = areaSlots[1].bindings;
    else
        stage9EventBindings = 0;
    return 1;
}

int initStage17()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = queryStage17Box;
        stageFallZone = 0;
        selectEnemyLayer = 0;
        findHeightMap = stage17HeightMap;
        alternateHeightMap = 0;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        drawStageModel = animateStageModel;
        alternateLighting = stage17Lighting;
        updateStageArea = updateStage17Area;
    }
    if (!loadInitialAreas())
        return 0;
    createDoors();
    return 1;
}

int initStage18()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = 0;
        stageFallZone = 0;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        updateStageArea = updateStage18Area;
    }
    if (!loadInitialAreas())
        return 0;
    return 1;
}

int initStage26()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = 0;
        stageFallZone = 0;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        alternateHeightMap = 0;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        updateStageArea = updateStage26Area;
        alternateLighting = stage26Lighting;
    }
    if (!loadInitialAreas())
        return 0;
    return 1;
}

int initStage29()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = queryStage29Box;
        stageFallZone = 0;
        selectEnemyLayer = 0;
        findHeightMap = firstHeightMap;
        alternateHeightMap = 0;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        alternateLighting = alwaysAlternateLighting;
        drawStageModel = animateStageModel;
        updateStageArea = updateStage29Area;
    }
    if (!loadInitialAreas())
        return 0;
    createDoors();
    initShardSlots();
    return 1;
}

int initStage30()
{
    switch (stageLoadStep) {
    case 200:
        setAreaMeshNames();
        stageBoxQuery = 0;
        stageFallZone = stage30FallZone;
        selectEnemyLayer = 0;
        findHeightMap = stage30HeightMap;
        alternateHeightMap = 0;
        stageActorResponse = 0;
        stageZoneCheck = 0;
        alternateLighting = alwaysAlternateLighting;
        drawStageModel = animateStageModel;
        updateStageArea = updateStage30Area;
    }
    if (!loadInitialAreas())
        return 0;
    createDoors();
    initShardSlots();
    createStage30Gate();
    return 1;
}
