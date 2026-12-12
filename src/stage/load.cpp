#include "area_loading.h"
#include "camera_control.h"
#include "camera_data.h"
#include "resource.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_maps.h"

int loadStage()
{
    int ready = 0;
    switch (stageLoadStep) {
    case 0:
        resetMissionScript();
        resourceLoadStep = 0;
        ++stageLoadStep;
    case 1:
        if (!loadStageMaps())
            break;
        resourceLoadStep = 0;
        ++stageLoadStep;
        break;
    case 2:
        if (!loadCameraData())
            break;
        ++stageLoadStep;
        break;
    case 3:
        stageLoadStep = 200;
    default:
        if (!loadStageScene())
            return 0;
        ready = 1;
    }
    return ready;
}

int loadStageScene()
{
    switch (stageLoadStep) {
    case 200:
        resourceLoadStep = 0;
    }

    clearViewBoxes();
    switch (currentStage) {
    case 0: case 16: case 28: return initStage0();
    case 1: return initStage1();
    case 2: return initStage2();
    case 3: return initStage3();
    case 4: return initStage4();
    case 5: return initStage5();
    case 6: return initStage6();
    case 7: return initStage7();
    case 8: return initStage8();
    case 9: return initStage9();
    case 10: case 20: return initStage10();
    case 11: case 21: return initStage11();
    case 12: case 22: return initStage12();
    case 13: case 14: case 15:
    case 23: case 24: case 25: return initStage11();
    case 17: return initStage17();
    case 18: return initStage18();
    case 26: return initStage26();
    case 29: return initStage29();
    case 30: return initStage30();
    }
    return 1;
}
