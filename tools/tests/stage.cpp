#include "area_loading.h"
#include "audio.h"
#include "bamboo.h"
#include "block_pool.h"
#include "camera_control.h"
#include "camera_data.h"
#include "continue.h"
#include "doors.h"
#include "enemy.h"
#include "mission_event.h"
#include "model_frame.h"
#include "player_camera.h"
#include "resource.h"
#include "save.h"
#include "settings.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_maps.h"
#include "stage_transition.h"
#include <cassert>
#include <vector>

short currentStage;
signed char currentArea, areaLoadActive, stageEventIndex, resourceLoadStep;
unsigned stageSignals, stageEffectFlags, activeEnemyVolumes;
unsigned short stageEventFlags, stageView, cameraZone, voiceLanguage, textLanguage;
int stageLoadStep, bambooCount;
int (*selectEnemyLayer)(const Vec4 *, int);
int (*stageFallZone)(const Vec4 *, int);
unsigned (*stageActorResponse)(Actor *, Vec4 *, float *);
int (*drawStageModel)(ModelLighting *, int);
HeightMap *(*findHeightMap)(Vec4 *);
Camera cameras[4];
Mission *mission;
AreaSlot areaSlots[8];
AreaBinding areaBindingBuffers[8][32];
AreaMap *areaMaps[16];
HeightMap *heightMaps[8];
StageMesh areaMeshes[8], *areaDrawMeshes[8];
BlockPool resourcePool;
GameProgress progress;

static int stageId, views, maps, camerasRead, cleared, released, closed, killed;
static std::vector<void *> freed;
static Vec4 focus;
ApiVector3::ApiVector3() {}
StageMesh::StageMesh() {}
StageMesh::~StageMesh() {}
int StageMesh::close() { assert(this == &areaMeshes[7 - closed]); ++closed; return 1; }
void BlockPool::release(PoolAddress *handle) { freed.push_back(*handle); }
void destroyTask(Task *) { ++killed; }
void clearCameraData() { ++cleared; }
void releaseCameraData() { assert(closed == 8); ++released; }
void clearViewBoxes() { ++views; }
void initAreaLoading() { stageLoadStep = 0; }
void finishAreaLoad() { areaLoadActive = 0; }
int loadStageMaps() { ++resourceLoadStep; return ++maps == 2; }
int loadCameraData() { ++resourceLoadStep; return ++camerasRead == 3; }

static int startScene(int id)
{
    stageId = id;
    assert(resourceLoadStep == views - 1);
    ++resourceLoadStep;
    return ++stageLoadStep == 202;
}

#define SCENE(i) int initStage##i() { return startScene(i); }
SCENE(0) SCENE(1) SCENE(2) SCENE(3) SCENE(4) SCENE(5) SCENE(6) SCENE(7)
SCENE(8) SCENE(9) SCENE(10) SCENE(11) SCENE(12) SCENE(17) SCENE(18)
SCENE(26) SCENE(29) SCENE(30)
#undef SCENE

static void checkStartup()
{
    int shared[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,11,11,11,0,17,18,-1,10,11,12,11,11,11,26,-1,0,29,30};
    for (currentStage = 0; currentStage < 31; ++currentStage) {
        stageId = -1;
        stageLoadStep = stageView = cameraZone = stageViewMode = 3;
        stageEffectFlags = activeEnemyVolumes = 1;
        maps = views = camerasRead = cleared = 0;
        resetStage();
        assert(!stageLoadStep && !stageView && !cameraZone && !stageViewMode && !stageIsActive());
        assert(!stageEffectFlags && !activeEnemyVolumes && cleared == 1);
        for (int i = 0; i < 8; ++i)
            assert(areaSlots[i].bindings == areaBindingBuffers[i]);
        assert(!loadStage() && stageLoadStep == 1 && resourceLoadStep == 1);
        assert(!loadStage() && stageLoadStep == 2 && resourceLoadStep == 0);
        assert(!loadStage() && !loadStage() && !loadStage() && stageLoadStep == 3);
        if (shared[currentStage] >= 0)
            assert(!loadStage() && stageId == shared[currentStage]);
        assert(loadStage() && stageId == shared[currentStage] && views == (stageId < 0 ? 1 : 2));
    }
}

static void checkRelease()
{
    Mission state = {};
    mission = &state;
    Actor actor = {};
    actor.stagePosition.x = 77;
    cameras[2].eye.x = -9;
    updateStageArea = [](Vec4 *p) { assert(p == &stageFocus); focus = *p; };
    updateStage(0);
    assert(!focus.x);
    setStageActive(1);
    updateStage(0);
    assert(focus.x == -9);
    state.player = &actor;
    updateStage(&actor);
    assert(focus.x == 77);
    assert(!inStageBox() && !queryStageBox(&focus) && !checkStageZone());
    stageBoxQuery = [](Vec4 *p) { p->x = 2; return 9; };
    stageZoneCheck = [] { return 5; };
    assert(inStageBox() == 9 && queryStageBox(&focus) == 9 && focus.x == 2 && checkStageZone() == 5);

    unsigned char scene, captions;
    eventScene = &scene;
    for (currentStage = 0; currentStage < 31; ++currentStage) {
        bool free = (currentStage >= 10 && currentStage <= 15) ||
                    (currentStage >= 18 && currentStage <= 25) || currentStage == 27 || currentStage == 28;
        assert(stageScriptReleased() == free);
    }
    currentStage = 4;
    eventCaptions = &captions;
    AreaMap a, b;
    HeightMap h, j;
    areaMaps[15] = &a;
    areaMaps[2] = &b;
    heightMaps[0] = &h;
    heightMaps[7] = &j;
    areaDrawMeshes[5] = &areaMeshes[3];
    areaLoadActive = 1;
    assert(!releaseStage() && !stageIsActive() && areaLoadActive);
    assert(!releaseStage() && !areaLoadActive);
    assert(!releaseStage() && freed.empty() && !closed && !released);
    Task task;
    assert(!releaseEvent(&task));
    stageSignals = EndStage;
    assert(releaseEvent(&task) && killed == 1);
    assert(releaseStage() && released == 1 && !stageLoadStep);
    assert(freed == std::vector<void *>({&captions, &scene, &b, &a, &j, &h}));
    assert(!areaDrawMeshes[5] && !areaMaps[15] && !heightMaps[7]);
}

extern signed char queuedMusicAction, queuedTrack, queuedOneShot;
static int music, fades, closes, loops, singles, plays;
static bool accept;
int musicState() { return music; }
int fadeMusic(unsigned short n) { assert(n == 550); ++fades; return accept; }
int closeMusic() { ++closes; return accept; }
int loadLoopingMusic(unsigned short n) { assert(n == 31); ++loops; return accept; }
int loadMusic(unsigned short n) { assert(n == 5); ++singles; return accept; }
int playMusic(unsigned short n) { assert(n == eventTrack); ++plays; return accept; }

static void checkMusic()
{
    int tracks[] = {0,3,8,7,9,18,20,21,31,31,0};
    for (currentStage = 0; currentStage <= 10; ++currentStage) {
        initEventMusic();
        assert(defaultStageTrack == tracks[currentStage]);
    }
    currentStage = 8;
    initEventMusic();
    restoreStageMusic();
    music = MusicLoading;
    updateEventMusic();
    assert(eventMusicAction == 2 && !eventMusicStep && eventTrack == 31);
    music = MusicPlaying;
    updateEventMusic();
    updateEventMusic();
    assert(eventMusicStep == 1 && fades == 1);
    accept = true;
    updateEventMusic();
    updateEventMusic();
    assert(eventMusicStep == 2 && fades == 2);
    music = MusicIdle;
    updateEventMusic();
    accept = false;
    updateEventMusic();
    assert(eventMusicStep == 3 && loops == 1);
    accept = true;
    updateEventMusic();
    queuedMusicAction = 2;
    queuedTrack = 5;
    queuedOneShot = 1;
    updateEventMusic();
    assert(loops == 2 && plays == 1 && !queuedMusicAction);
    assert(eventMusicAction == 2 && !eventMusicStep && eventTrack == 5 && eventOneShot);
    updateEventMusic();
    updateEventMusic();
    updateEventMusic();
    assert(playingOneShot && singles == 1 && plays == 2 && !eventMusicAction);
    music = MusicPlaying;
    eventMusicAction = 1;
    eventMusicStep = 0;
    updateEventMusic();
    updateEventMusic();
    assert(closes == 1 && fades == 2);
    music = MusicIdle;
    updateEventMusic();
    assert(!eventMusicAction);
}

int main()
{
    progress.flags[0] = 1;
    progress.flags[2] = 2;
    progress.flags[4] = -1;
    textLanguage = Spanish;
    for (voiceLanguage = 0; voiceLanguage < 7; ++voiceLanguage) {
        for (EventImagePart &part : eventImageParts)
            part.active = part.color = 9;
        resetMissionScript();
        assert(eventRoute[0] == 1 && eventRoute[1] == 2 && eventRoute[2] == 255 && !eventRoute[3]);
        assert(eventVoice == (voiceLanguage == German || voiceLanguage == Spanish || voiceLanguage == 6 ?
                              English : voiceLanguage));
        assert(eventText == (voiceLanguage == 6 ? English : Spanish));
        for (const EventImagePart &part : eventImageParts)
            assert(!part.active && part.color == 9);
    }
    checkStartup();
    checkRelease();
    checkMusic();
}
