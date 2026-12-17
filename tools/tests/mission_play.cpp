#include "mini_map.h"
#include "stage_animals.h"
#include "stage_lights.h"
#include "inventory.h"
#include "ambient_sound.h"
#include "audio.h"
#include "audio_path.h"
#include "blood_effects.h"
#include "body_list.h"
#include "clear_event.h"
#include "continue.h"
#include "controller.h"
#include "cut_actions.h"
#include "cut_circle.h"
#include "enemy.h"
#include "environment.h"
#include "fade.h"
#include "fire_breath.h"
#include "flying_effects.h"
#include "foliage.h"
#include "item_manager.h"
#include "joint_flames.h"
#include "lava.h"
#include "linkage.h"
#include "mission.h"
#include "puppet.h"
#include "results.h"
#include "save.h"
#include "screen_capture.h"
#include "seals.h"
#include "sky.h"
#include "stage_collision.h"
#include "stage_control.h"
#include "stage_items.h"
#include "stage_layers.h"
#include "stage_resources.h"
#include "stage_transition.h"
#include "stealth_gauge.h"
#include "view.h"
#include "weapon_effects.h"

#include <cassert>

short currentStage;
unsigned stageSignals, screenEffects, frameBlend;
int indicatorGrayscale, returningToLobby, sessionInterrupted, sessionExit;
MissionStats missionStats[2];
Camera cameras[4];
Loadout loadouts[2];
InventoryStorage inventoryStorage;
GameAudio *gameAudio;
ApiVector3::ApiVector3() {}
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}
TrackCache::TrackCache() {}
TrackCache::~TrackCache() {}
EffectSlot::EffectSlot() {}
GameAudio::GameAudio() : listener(0), distanceOnly(false) {}

static Actor actors[2];
static Mission flow;
static int activated, ready, intro, online, connected, host, music, closeReady, closeCalls;
static int timer, ambience, restored, faded, removed, released, sky, landscape, effects, loads;
static int *answer;

void updateTitle(void *) {}
void updateSessionMenu(void *) {}
void selectMissionItems(void *) {}
void loadMission(void *) {}
void exitMission(void *) {}
void finishMission(void *) {}
void runGameOver(void *) {}
void resetProcessEffects() {}
void finishFade(FadeMode mode) { assert(mode == FromBlack); }
void startFade(int frames, FadeMode mode)
{
    assert(frames == (mode == ToBlack ? 30 : 60));
    faded = frames;
}
int fadeComplete() { return ready; }
int activateActor(Actor *actor)
{
    if (!ready)
        return 0;
    assert(actor == &actors[activated++]);
    return 1;
}
int onlineSessionActive() { return online; }
int isSessionConnected() { return connected; }
int isSessionHost() { return host; }
int sessionExitRequested() { return sessionExit; }
int sessionWasInterrupted() { return sessionInterrupted; }
void setSessionInterruption(int value) { sessionInterrupted = value; }
int startStageIntro(int step) { intro = step; return ready; }
void setCaptureSize(float width, float height) { assert(width == 960 && height == 360); }
void giveStartingItems(int index) { assert(!index); effects |= 1; }
StageLights *startStageLights() { effects |= 2; return nullptr; }
void startStage4Waterfalls() { effects |= 4; }
void startFireBreathManager() { effects |= 8; }
Seals *startSeals() { effects |= 16; return nullptr; }
void startStage6Waterfalls() { effects |= 32; }
void startLavaEffects() { effects |= 64; }
Task *startGroundCircle() { effects |= 128; return 0; }
void startCutSphere() { effects |= 256; }
void createFireflies() { effects |= 512; }
void createMosquitoes() { effects |= 1024; }
void startStage30Effects() { effects |= 2048; }
void setStageActive(int value) { assert(value); }
void setEnvironment(int stage) { assert(stage == currentStage); }
void startAmbientSounds() { ++ambience; }
void stopAmbientSounds() { --ambience; }
ItemManager *startItemManager() { return 0; }
void initEnemies(int stage) { assert(stage == currentStage); }
void startStageAnimals(int stage) { assert(stage == currentStage); }
void createBloodMarks() {}
BurningManager *createBurningManager() { return 0; }
PuppetManager *initPuppets() { return 0; }
WorldItem *startStageItems() { return 0; }
StealthGauge *createStealthGauge(short player) { assert(!player); return 0; }
Task *startWindowLights() { return 0; }
Wind *startStageWind(int stage) { assert(stage == currentStage); return 0; }
MiniMap *startMiniMaps() { return 0; }
void startFootprints() {}
void resetStageLayers() {}
void startSky() { ++sky; }
void startLandscape() { ++landscape; }
void startMissionTimer(unsigned short a, unsigned short b) { assert(!a && !b); ++timer; }
void stopMissionTimer() { --timer; }
ContinuePrompt *startContinue(int *result) { answer = result; return 0; }
void restorePlayer(Actor *player) { assert(player == actors && !player->requests); ++restored; }
int musicState() { return music; }
int closeMusic() { ++closeCalls; return closeReady; }
void stopFootprints() {}
void removePlayer(Actor *player) { assert(player == &actors[removed++]); }
void stopEnemies(int value) { assert(!value); }
void stopWeaponEffects() {}
void setClearEventFinished(int value) { assert(value); }
void releaseCameraControllers() {}
void stopSky() { --sky; }
int releaseStage() { return ++released == 2; }
void setFog(float a, float b, int, int, int, int, float) { assert(a == 7000 && b == 10000); }
void stopBodyContacts() {}
void releaseCollision() {}
int checkEffectVolumes(unsigned short a, unsigned short b, unsigned short c) { assert(!a && !b && !c); return 0; }
int stageResourceIndex() { return 4; }
void releaseScene(int index) { assert(index == 4 || index == 1); }
void setupLoadout(int player, int reset) { assert(!player && reset); ++loads; }

static void tick() { flow.update(&flow); }

static void enter(int stage, bool split = false)
{
    flow = {};
    flow.update = runMission;
    flow.player = &actors[0];
    flow.secondPlayer = split ? &actors[1] : 0;
    flow.nextMode = 3;
    actors[0].requests = 0;
    actors[0].lighting.renderFlags = 0;
    currentStage = stage;
    activated = ready = intro = closeCalls = closeReady = timer = ambience = restored = 0;
    faded = removed = released = sky = landscape = effects = loads = titleReturn = 0;
    sessionExit = sessionInterrupted = returningToLobby = 0;
    stageSignals = 0;
    gameFlags = split ? SplitScreen : 0;
    gameSave.data.difficulty = 0;
    music = MusicIdle;
    answer = nullptr;
    setGameMode(0);
    tick();
    assert(!activated && !flow.phase && gameMode == 2);
    ready = 1;
    tick();
    assert(flow.phase == 3 && activated == 1 + split && intro == 1);
    assert(flow.retries == (stage != 16 && stage != 26));
    tick();
    assert(flow.phase == 4 && intro == 2 && sky == 1 && landscape == (stage < 29));
    ready = 0;
    tick();
    assert(flow.phase == 4 && !timer);
    frameTimers[MissionFrames] = 120;
    timerFlags = 3;
    ready = 1;
    tick();
    assert(gameMode == InMission && flow.phase == 5 && timer == 1 && ambience == 1);
    assert(!frameTimers[MissionFrames] && timerFlags == 2);
}

static void checkStart()
{
    const int stageEffects[] = {
        2,0,0,0,4,24,32,192,8,264,0,24,512,0,0,0,2,1,0,0,0,0,0,0,0,0,1024,0,2,0,2048
    };
    for (int stage = 0; stage <= 30; ++stage) {
        enter(stage);
        assert(effects == stageEffects[stage]);
    }
}

static void checkContinue()
{
    enter(2);
    actors[0].requests = 1;
    tick();
    assert(gameMode == InCutscene && flow.phase == 6 && answer && !*answer);
    tick();
    assert(flow.phase == 6 && !faded);
    *answer = 1;
    tick();
    assert(flow.phase == 7 && (stageSignals & 16) && faded == 30);
    assert(actors[0].lighting.renderFlags & 0x400);
    ready = 0;
    tick();
    assert(!restored);
    ready = 1;
    tick();
    assert(flow.phase == 5 && !stageSignals && gameMode == InMission && restored == 1);
    assert(missionStats[0].continuesUsed == 1 && faded == 60 && timer && ambience);
    actors[0].requests = 1;
    tick();
    *answer = 2;
    tick();
    assert(flow.phase == 5 && (stageSignals & 32));
    tick();
    assert(flow.update == runGameOver && stageSignals == 8 && !timer && !ambience);
    enter(28);
    gameSave.data.difficulty = 1;
    actors[0].requests = 1;
    tick();
    assert(!answer && flow.skipIntro && flow.update == runGameOver);
}

static void leave(unsigned request)
{
    actors[0].requests = request;
    tick();
    assert(flow.phase == 10 && !timer && !ambience);
    tick();
    if (music == MusicPlaying || music == MusicStopped) {
        assert(flow.phase == 11 && !closeCalls);
        tick();
        assert(flow.phase == 11 && closeCalls == 1);
        closeReady = 1;
        tick();
    }
    if (music == MusicFading) {
        assert(flow.phase == 50);
        tick();
        assert(flow.phase == 50);
        music = MusicIdle;
    } else {
        assert(flow.phase == 100);
    }
    tick();
    assert(flow.phase == 101 && !flow.player && !sky && removed == activated);
    tick();
    assert(flow.phase == 102 && cameras[2].nearMargin == -1);
    tick();
}

static void checkFinish()
{
    enter(3);
    music = MusicPlaying;
    leave(2);
    assert(flow.phase == 1000 && flow.resultFlags == 2 && stageSignals == 5);
    screenEffects = 15;
    tick();
    assert(flow.update == finishMission && screenEffects == 8);
    enter(16);
    gameSave.data.difficulty = 2;
    music = MusicFading;
    leave(1);
    tick();
    assert(flow.update == exitMission && stageSignals == 9);
    enter(4);
    leave(65);
    assert(flow.resultFlags == 65 && stageSignals == 13);
    enter(4);
    changeGameMode(12);
    leave(2);
    assert(flow.phase == 103 && (stageSignals & 2));
    tick(); tick(); tick(); tick();
    assert(flow.update == updateTitle && !gameMode && flow.skipIntro);
}

static void checkRestart()
{
    enter(2);
    loadouts[0].size = 1;
    loadouts[1].size = 5;
    inventoryStorage.backup[0].size = 3;
    inventoryStorage.backup[1].size = 4;
    music = MusicStopped;
    leave(257);
    assert(flow.phase == 103);
    tick(); tick(); tick();
    assert(flow.phase == 107);
    tick();
    assert(flow.update == loadMission && !flow.retries && gameMode == 2 && !loads);
    assert(loadouts[0].size == 3 && loadouts[1].size == 5);

    enter(17);
    leave(257);
    tick(); tick(); tick(); tick();
    assert(flow.update == loadMission && loads == 1);
    enter(2);
    progress.unlocks = 7;
    retryProgress.unlocks = 3;
    leave(513);
    tick(); tick(); tick(); tick();
    assert(flow.update == selectMissionItems && gameMode == ItemScreen && progress.unlocks == 3);
    enter(28);
    leave(513);
    tick(); tick(); tick(); tick();
    assert(flow.update == updateTitle && titleReturn && flow.skipIntro && !gameMode);
}

static void checkSession(int active, int link, int localHost, int lobby)
{
    online = active;
    connected = link;
    host = localHost;
    enter(12, true);
    assert(gameAudio->distanceOnly == !(active && link));
    assert(gameAudio->listenerMode() == (active && link ? !localHost : 2));
    sessionExit = 1;
    sessionInterrupted = lobby;
    tick();
    assert(flow.phase == 10000);
    music = MusicFading;
    tick();
    assert(flow.phase == 10050 && closeCalls == 1);
    music = MusicIdle;
    tick();
    assert(flow.phase == 10100 && !removed);
    tick();
    assert(!timer && removed == 2 && !flow.player && !flow.secondPlayer);
    assert(!gameAudio->distanceOnly && !gameAudio->listenerMode());
    for (int i = 0; i < 6; ++i)
        tick();
    assert(returningToLobby == lobby && !sessionInterrupted);
    if (lobby)
        assert(flow.update == updateSessionMenu && flow.phase == 11);
    else
        assert(flow.update == updateTitle && !flow.retries);
}

int main()
{
    GameAudio audio;
    gameAudio = &audio;
    checkStart();
    checkContinue();
    checkFinish();
    checkRestart();
    checkSession(0, 0, 0, 0);
    checkSession(1, 0, 0, 1);
    checkSession(1, 1, 0, 1);
    checkSession(1, 1, 1, 0);
}
