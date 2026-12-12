#pragma once

#include "task.h"

struct StageLoad : Task {
    signed char *ready;
    unsigned char *buffer;
    unsigned unknown28;
    unsigned short scene, unknown2e;
    unsigned short phase, modelPhase, request;
    signed char loaded;
    unsigned char unknown37[0x1080 - 0x37];
    unsigned unknown1080;
    unsigned char unknown1084[0x80];
};

struct ModelRequest {
    unsigned short slot, flags;
};

enum ModelLoadFlags {
    OmitMesh = 1, OmitMotion = 2, LoadLegacy = 4,
    ExtraMesh = 8, ExtraMeshAndMotion = 16,
    RequestEnd = 0xffff
};

struct ModelLocation {
    int meshOffset, meshBytes;
    int alternateOffset, alternateBytes;
    int motionOffset, motionBytes;
};

extern ModelLocation modelLocations[107], extraModelLocations[104];
extern const char *itemFiles[71], *equipmentFiles[36];
extern int loadingRequests, itemFileIndex, equipmentFileIndex;
extern struct Model *loadingModel;

extern int playerModels[3];
extern ModelRequest *stageModels[31][3];
extern unsigned short stageLayout, secondLayout;
int loadModelParts(StageLoad *load, int meshOffset, int meshBytes, int replacement, int motionBytes, int slot);
int loadModelAs(StageLoad *load, int source, int slot, int flags);
int loadSelectedModel(StageLoad *load, int source, int slot, int flags);
int loadModelSlot(StageLoad *load, int slot, int flags);
int loadModelRequests(StageLoad *load, const ModelRequest *list);
int releaseModelRequests(const ModelRequest *list);
int releaseUnusedModels(const ModelRequest *list);
void mergeModelRequests(ModelRequest *dest, const ModelRequest *left, const ModelRequest *right);

extern ModelRequest *pairModels[6], *coopModels[6], mergedModels[24];
extern ModelRequest stage9Base[], stage9OtherBase[], stage9Extra[], stage9OtherExtra[];
extern ModelRequest trainingModels0[], trainingModels1[];
ModelRequest *selectedModels(unsigned short character);

typedef int (*SceneLoader)(StageLoad *);
typedef int (*SceneRelease)();
extern SceneLoader sceneLoaders[23];
extern SceneRelease sceneReleases[23];

int stageResourceIndex();
StageLoad *startSceneLoad(unsigned short scene, signed char *ready);
void runSceneLoad(void *task);
void releaseScene(int index);

int loadStartupResources(StageLoad *load);
int releaseStartupResources();
int loadCommonResources(StageLoad *load);
int releaseCommonResources();
int loadStage0Resources(StageLoad *load);
int releaseStage0Resources();
int loadStage1Resources(StageLoad *load);
int releaseStage1Resources();
int loadStage2Resources(StageLoad *load);
int releaseStage2Resources();
int loadStage3Resources(StageLoad *load);
int releaseStage3Resources();
int loadStage4Resources(StageLoad *load);
int releaseStage4Resources();
int loadStage5Resources(StageLoad *load);
int releaseStage5Resources();
int loadStage6Resources(StageLoad *load);
int releaseStage6Resources();
int loadStage7Resources(StageLoad *load);
int releaseStage7Resources();
int loadStage8Resources(StageLoad *load);
int releaseStage8Resources();
int loadStage9Resources(StageLoad *load);
int releaseStage9Resources();
int loadMultiResources(StageLoad *load);
int releaseMultiResources();
int loadStage17Resources(StageLoad *load);
int releaseStage17Resources();
int loadStage18Resources(StageLoad *load);
int releaseStage18Resources();
int loadCoopResources(StageLoad *load);
int releaseCoopResources();
int loadStage21Resources(StageLoad *load);
int releaseStage21Resources();
int loadStage26Resources(StageLoad *load);
int releaseStage26Resources();
int loadCharacterSelectResources(StageLoad *load);
int releaseCharacterSelectResources();
int loadMissionPreviewResources(StageLoad *load);
int releaseMissionPreviewResources();
int loadNpc14Resources(StageLoad *load);
int releaseNpc14Resources();
int loadStage29Resources(StageLoad *load);
int releaseStage29Resources();
int loadStage30Resources(StageLoad *load);
int releaseStage30Resources();

void startStage9Swap(signed char *ready);
void updateStage9Swap(void *task);
void startStage21Pair(int pair, signed char *ready);
void updateStage21Pair(void *task);
extern short stage21Pairs[6][2];

extern short missionNumber;
extern unsigned short commonResourcesReady;
extern unsigned char pauseMessage[256];
extern unsigned pauseOffsets[3][9][7], extraPauseOffsets[3][2][7];
