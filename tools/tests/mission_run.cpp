#include "audio.h"
#include "body_list.h"
#include "clear_event.h"
#include "debug_text.h"
#include "enemy.h"
#include "environment.h"
#include "fade.h"
#include "game_over.h"
#include "mission.h"
#include "save_task.h"
#include "sky.h"
#include "stage_collision.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "view.h"
#include "weapon_effects.h"
#include <cassert>
#include <cstring>

extern Vec4 footprints[64];
extern int footprintFrames[64], footprintCount, newestFootprint;
unsigned stageSignals, screenEffects;
short currentStage;
unsigned short stageLayout;
Camera cameras[4];
Task *activeSaveTask;
int titleReturn;
static Mission flow;
static Task manager;
static MissionTimer clockTask;
unsigned heldButtons[2];
short rightStickMoved[2], stickSpeed[2];
char debugText[256];
static unsigned clockColor;
static Actor actors[2];
static int music, track, fades, removed, stopped, closed, enemies, titles, released;
static signed char *loaded;

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (!std::strcmp(name, "TIman")) {
        assert(size == sizeof(clockTask) && priority == 32000);
        clockTask.update = callback;
        return &clockTask;
    }
    assert(size == sizeof(Task) && priority == 0 && !std::strcmp(name, "FotMAN"));
    manager.update = callback;
    return &manager;
}
void destroyTask(Task *task) { assert(task == &manager || task == &clockTask); ++stopped; }
void selectMissionItems(void *) {}
void returnToTitle(void *data) { assert(data == &flow); ++titles; }
void changeMissionProcess(void *data, TaskCallback fn)
{
    assert(data == &flow);
    flow.update = fn;
    flow.phase = 0;
}
void removePlayer(Actor *actor) { assert(actor == &actors[removed++]); }
void stopEnemies(int unused) { assert(!unused); ++enemies; }
void stopWeaponEffects() {}
void setClearEventFinished(int value) { assert(value); }
void stopSky() {}
void releaseCameraControllers() {}
int releaseStage() { return ++released == 2; }
void stopBodyContacts() {}
void releaseCollision() {}
void releaseMissionScene(int stage) { assert(stage == currentStage); }
void releaseScene(int scene) { assert(scene == 1 || scene == 20); ++closed; }
void prepareMissionMenu() {}
StageLoad *startSceneLoad(unsigned short scene, signed char *ready)
{
    assert(scene == 20 && !*ready);
    loaded = ready;
    return 0;
}
Task *startGameOver(int *out) { assert((unsigned *)out == &flow.menuChoice && !*out); return 0; }
int musicState() { return music; }
int loadMusic(unsigned short id) { track = id; music = MusicPlaying; return 1; }
int fadeMusic(unsigned short duration) { assert(duration == 850); music = MusicFading; return 1; }
int closeMusic() { music = MusicIdle; return 1; }
void startFade(int duration, FadeMode mode) { assert(duration == 90 && mode == ToBlack); ++fades; }
void finishFade(FadeMode mode) { assert(mode == FromBlack); }
void beginSave(signed char prompt) { assert(prompt); activeSaveTask = &flow; }
void setFog(float start, float end, int, int, int, int, float) { assert(start == 4000 && end == 5000); }

int drawColoredText(int x, int y, const char *text, int size, unsigned color)
{
    assert(x == 304 && y == 8 && text == debugText && !size);
    clockColor = color;
    return 0;
}

static void checkTimer()
{
    setGameMode(InMission);
    frameTimers[MissionFrames] = 10;
    startMissionTimer(0, 0);
    ++frameTimers[MissionFrames];
    clockTask.update(&clockTask);
    assert(!timeLimitFlags && clockTask.update && !clockColor);
    stopMissionTimer();

    frameTimers[MissionFrames] = 90;
    startMissionTimer(0, 60);
    clockTask.update(&clockTask);
    assert(!clockColor && clockTask.start == 90);
    --frameTimers[MissionFrames];
    clockTask.update(&clockTask);
    assert(clockColor == 0x40808080 && !std::strcmp(debugText, "59"));
    startMissionTimer(0, 9);
    clockTask.update(&clockTask);
    assert(clockColor == 0x40000080 && !std::strcmp(debugText, "09"));
    ++frameTimers[MissionFrames];
    clockTask.update(&clockTask);
    assert(!clockTask.update && timeLimitFlags == 0x80 && gameMode == InMission);

    startMissionTimer(15, 0);
    assert(!timeLimitFlags && clockTask.idleFrames == 900);
    heldButtons[1] = 1;
    ++frameTimers[MissionFrames];
    clockTask.update(&clockTask);
    heldButtons[1] = 0;
    assert(clockTask.lastInput == 91);
    clockTask.update(&clockTask);
    assert(clockTask.update && gameMode == InMission);
    ++frameTimers[MissionFrames];
    clockTask.update(&clockTask);
    assert(!clockTask.update && gameMode == 12);
    startMissionTimer(0, 0);
    clockTask.update(&clockTask);
    assert(!clockTask.update);
    stopMissionTimer();
    setGameMode(0);
}

static void checkFootprints()
{
    startFootprints();
    for (const auto &point : footprints)
        assert(point.y == 10000);
    frameTimers[SessionFrames] = 600;
    newestFootprint = 1;
    footprintCount = 3;
    footprintFrames[63] = 299;
    footprintFrames[0] = 300;
    footprints[63].y = footprints[0].y = footprints[1].y = 1;
    manager.update(&manager);
    assert(footprintCount == 2 && footprints[63].y == 10000 && footprints[0].y == 1);
    assert(footprintFrames[1] == 600);
    ++frameTimers[SessionFrames];
    manager.update(&manager);
    assert(footprintCount == 1 && footprints[0].y == 10000 && footprints[1].y == 1);
    stopFootprints();
}

static void fail(int hero, int difficulty, bool split)
{
    resetSaveData();
    startFootprints();
    flow = {};
    flow.player = &actors[0];
    flow.secondPlayer = split ? &actors[1] : 0;
    flow.retries = 1;
    currentStage = 2;
    stageLayout = hero;
    gameSave.data.difficulty = difficulty;
    gameFlags = split ? SplitScreen : 0;
    screenEffects = BlendModeMask;
    stageSignals = 0;
    fades = removed = stopped = closed = enemies = titles = released = titleReturn = 0;
    music = hero == Tesshu ? MusicIdle : MusicPlaying;
    runGameOver(&flow);
    assert(flow.phase == 2);
    runGameOver(&flow);
    assert(flow.phase == 3 && cameras[2].farMargin == 1);
    for (int i = 0; i < 90; ++i)
        runGameOver(&flow);
    assert(!flow.frames && !fades);
    runGameOver(&flow);
    assert(flow.phase == 20 && fades == 1);
    for (int i = 0; i < 90; ++i)
        runGameOver(&flow);
    assert(!removed && !released);
    runGameOver(&flow);
    assert(flow.phase == 23 && removed == 1 + split && enemies == 1 && released == 1);
    assert(!flow.player && !flow.secondPlayer && (stageSignals & 1));
    runGameOver(&flow);
    runGameOver(&flow);
    assert(flow.phase == 30 && stopped == 1 && closed == 1 && !cameras[2].farMargin);
    runGameOver(&flow);
    assert(gameMode == 6 && track == (hero == Rikimaru ? 5 : hero == Ayame ? 30 : 29));
    runGameOver(&flow);
    assert(!(gameFlags & SplitScreen) && loaded == &flow.sceneReady);
    runGameOver(&flow);
    assert(flow.phase == 32);
    *loaded = 1;
    runGameOver(&flow);
    runGameOver(&flow);
    assert(flow.phase == 34 && !flow.menuChoice);
}

static void choose(unsigned result)
{
    flow.menuChoice = result;
    retryProgress.inventory[0].items[1].count = 37;
    progress.inventory[0].items[1].count = 0;
    for (int i = 0; i < 4; ++i)
        runGameOver(&flow);
    assert(closed == 2 && music == MusicIdle);
    assert(progress.inventory[0].items[1].count == (gameSave.data.difficulty <= 1 ? 37 : 0));
    assert(flow.phase == (result == 1 ? 100 : 200));
    runGameOver(&flow);
}

int main()
{
    checkTimer();
    checkFootprints();
    fail(Rikimaru, 0, false);
    choose(2);
    assert(flow.update == selectMissionItems && gameMode == ItemScreen);
    fail(Ayame, 1, true);
    gameSave.data.settings[1] = 1;
    choose(1);
    assert(flow.phase == 101 && activeSaveTask && !titles);
    runGameOver(&flow);
    assert(!titles);
    activeSaveTask = 0;
    runGameOver(&flow);
    assert(titles == 1);
    fail(Tesshu, 2, false);
    currentStage = 28;
    choose(1);
    assert(titles == 1 && titleReturn == 1 && !activeSaveTask);
}
