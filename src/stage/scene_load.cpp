#include "linkage.h"
#include "screen_capture.h"
#include "stage.h"
#include "stage_resources.h"

DATA_SECTION SceneLoader sceneLoaders[23] = {
    loadStartupResources, loadCommonResources, loadStage0Resources,
    loadStage1Resources, loadStage2Resources, loadStage3Resources,
    loadStage4Resources, loadStage5Resources, loadStage6Resources,
    loadStage7Resources, loadStage8Resources, loadStage9Resources,
    loadMultiResources, loadStage17Resources, loadStage18Resources,
    loadCoopResources, loadStage21Resources, loadStage26Resources,
    loadCharacterSelectResources, loadMissionPreviewResources, loadNpc14Resources,
    loadStage29Resources, loadStage30Resources
};

DATA_SECTION SceneRelease sceneReleases[23] = {
    releaseStartupResources, releaseCommonResources, releaseStage0Resources,
    releaseStage1Resources, releaseStage2Resources, releaseStage3Resources,
    releaseStage4Resources, releaseStage5Resources, releaseStage6Resources,
    releaseStage7Resources, releaseStage8Resources, releaseStage9Resources,
    releaseMultiResources, releaseStage17Resources, releaseStage18Resources,
    releaseCoopResources, releaseStage21Resources, releaseStage26Resources,
    releaseCharacterSelectResources, releaseMissionPreviewResources, releaseNpc14Resources,
    releaseStage29Resources, releaseStage30Resources
};

int stageResourceIndex()
{
    int index = -1;
    switch (currentStage) {
    default: index = 2; break;
    case 1:  index = 3; break;
    case 2:  index = 4; break;
    case 3:  index = 5; break;
    case 4:  index = 6; break;
    case 5:  index = 7; break;
    case 6:  index = 8; break;
    case 7:  index = 9; break;
    case 8:  index = 10; break;
    case 9:  index = 11; break;
    case 10: case 11: case 12: case 13: case 14: case 15:
        index = 12;
        break;
    case 16: index = 2; break;
    case 17: index = 13; break;
    case 18: index = 14; break;
    case 20: case 22: case 23: case 24: case 25:
        index = 15;
        break;
    case 21: index = 16; break;
    case 26: index = 17; break;
    case 28: index = 2; break;
    case 29: index = 21; break;
    case 30: index = 22;
    }
    return index;
}

StageLoad *startSceneLoad(unsigned short scene, signed char *ready)
{
    StageLoad *load = (StageLoad *)createTask(runSceneLoad, 4096, sizeof(StageLoad), "ScRead");
    load->modelPhase = 0;
    load->phase = 0;
    load->scene = scene;
    load->ready = ready;
    load->loaded = 0;
    load->unknown1080 = 0;
    return load;
}

void releaseScene(int index)
{
    SceneRelease fn;
    setCaptureSize(1280.0f, 480.0f);
    fn = sceneReleases[index];
    if (fn)
        fn();
}

void runSceneLoad(void *task)
{
    StageLoad *loader = (StageLoad *)task;
    SceneLoader fn = sceneLoaders[loader->scene];
    if (fn) {
        if (fn(loader))
            destroyTask(loader);
    }
}
