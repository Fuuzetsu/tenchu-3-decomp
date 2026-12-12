#include "area_loading.h"
#include "audio.h"
#include "block_pool.h"
#include "clear_event.h"
#include "mission_event.h"
#include "resource.h"
#include "save.h"
#include "screen.h"
#include "settings.h"
#include "stage.h"
#include "stage_props.h"
#include "stage_transition.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>

short currentStage;
signed char currentArea, areaLoadActive;
unsigned short stageLayout, stageEventFlags, voiceLanguage, textLanguage;
GameProgress progress;
BlockPool resourcePool;
Actor *playerActors[2];
static Actor player;
static Mission state;

static EventManager manager;
static bool active, disc, busy, complete;
static unsigned sceneAllocation, captions[8], fades, duration;
static unsigned char scene[32];
static int route;
static signed char *pending;

int carriedCount(int, Loadout *) { return 0; }
int musicState() { return MusicIdle; }
int fadeMusic(unsigned short) { return 1; }
int closeMusic() { return 1; }
int loadLoopingMusic(unsigned short) { return 1; }
int loadMusic(unsigned short) { return 1; }
int playMusic(unsigned short) { return 1; }
void startFade(int frames, FadeMode mode) { assert(mode == ToBlack || mode == FromBlack); ++fades; duration = frames; }
int fadeComplete() { return complete; }
void resetDoorLocks() {}
void prepareResource(int mode) { assert(mode == 0); }

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(!active && callback == loadEvent && priority == 60);
    assert(size == sizeof(manager) && !strcmp(name, "EMng"));
    active = true;
    manager = {};
    manager.update = callback;
    return &manager;
}

void destroyTask(Task *task)
{
    assert(active && task == &manager && !pending && !eventScene && !eventCaptions);
    active = false;
}

void BlockPool::allocate(PoolAddress *handle, unsigned size)
{
    assert(!eventScene && !sceneAllocation);
    assert(size || (currentStage >= 29 && (eventVoice == French || eventVoice == Italian)));
    sceneAllocation = size;
    *handle = scene;
}

void BlockPool::release(PoolAddress *handle)
{
    assert(!pending);
    if (*handle == scene) {
        assert(!eventCaptions);
        sceneAllocation = 0;
    } else {
        assert(*handle == captions);
    }
}

static int acceptRead(const char *path, int offset, int size, signed char *ready)
{
    assert(!pending && ready == &eventReady && !*ready);
    busy = !busy;
    if (busy)
        return 0;
    pending = ready;
    if (disc)
        printf("%d %d %d %d %d %d %d %d %s\n", currentStage, stageLayout, stageEventIndex,
               route, voiceLanguage, textLanguage, offset, size, path);
    return 1;
}

int allocateResource(const char *path, void **target, int offset, int size, signed char *ready, int unused)
{
    assert(!*target && offset >= 0 && size > 0 && !unused && !stageEventIndex);
    if (!acceptRead(path, offset, size, ready))
        return 0;
    captions[1] = currentEvents->count;
    *target = captions;
    return 1;
}

int readResourceFile(const char *path, void *target, int size, signed char *ready)
{
    assert(target == scene && unsigned(size) <= sceneAllocation);
    assert(unsigned(size) == currentEvents->files[stageEventIndex]->bytes[eventVoice]);
    if (!acceptRead(path, 0, size, ready))
        return 0;
    scene[28] = 3 + stageEventIndex;
    return 1;
}

static void finishRead(int phase)
{
    manager.update(&manager);
    assert(manager.phase == phase && !pending && busy);
    manager.update(&manager);
    assert(manager.phase == phase + 1 && pending && !busy);
    manager.update(&manager);
    assert(manager.phase == phase + 1 && pending && active);
    *pending = 1;
    pending = 0;
}

static void runRoute(bool cancel)
{
    progress.flags[stageLayout * 2] = route;
    startEvents();
    if (!active)
        return;
    unsigned largest = 0;
    for (int i = 0; i < currentEvents->count; ++i)
        largest = std::max(largest, currentEvents->files[i]->bytes[eventVoice]);

    for (stageEventIndex = 0; stageEventIndex < currentEvents->count; ++stageEventIndex) {
        manager.update = loadEvent;
        manager.phase = 0;
        areaLoadActive = 1;
        manager.update(&manager);
        assert(manager.phase == 1 && sceneAllocation == largest && stageEventCount == currentEvents->count);
        assert(bool(manager.trigger) == (currentStage != 28));
        if (cancel)
            stageSignals = EndStage;
        manager.update(&manager);
        assert(manager.phase == 1);
        areaLoadActive = 0;
        manager.update(&manager);
        if (manager.phase == 3) {
            assert(!stageEventIndex);
            finishRead(3);
            // The poll that sees captions ready also submits the first scene request.
        }
        assert(manager.phase == 4 || manager.phase == 5);
        finishRead(5);
        manager.update(&manager);
        assert(active != cancel && sceneFlags == 3 + stageEventIndex);
        if (cancel)
            break;
        assert(manager.update == checkEvent && manager.loads == stageEventIndex + 1);
        if (eventCaptions)
            assert(captionCount == currentEvents->count);
    }
    if (!cancel) {
        stageSignals = EndStage;
        manager.update(&manager);
    }
    assert(!active && !eventScene && !eventCaptions && !sceneAllocation);
    stageSignals = 0;
}

static void allRoutes()
{
    assert(rikimaruEvents[16].count == 4 && ayameEvents[16].count == 5 && tesshuEvents[16].count == 5);
    assert(rikimaruEvents[16].files == ayameEvents[16].files && ayameEvents[16].files == tesshuEvents[16].files);
    for (currentStage = 0; currentStage < 31; ++currentStage) {
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            if (currentStage == 16 && stageLayout != 0)
                continue; // Declared count exceeds the shared four-clip list.
            for (route = 0; route <= (currentStage == 8 || currentStage == 9); ++route) {
                for (textLanguage = 0; textLanguage <= 6; ++textLanguage) {
                    voiceLanguage = textLanguage < 6 ? textLanguage : English;
                    runRoute(false);
                }
            }
        }
    }
}

static void checkTriggerTiming()
{
    for (int slow = 0; slow < 2; ++slow) {
        gameFlags = slow ? Timing50Hz : 0;
        stageEventIndex = 2;
        eventDelay = -1;
        assert(!ayameEvent0());
        assert(eventDelay == (slow ? 250 : 300));
        while (eventDelay > 0)
            assert(!ayameEvent0());
        assert(ayameEvent0() == FadeToEvent && eventDelay == -1);
        stageEventIndex = 3;
        currentArea = 0;
        stageEventFlags = 0;
        assert(!rikimaruEvent3() && eventDelay == 480);
        for (int i = 0; i < 480; ++i)
            assert(!rikimaruEvent3());
        assert(rikimaruEvent3() == FadeToEvent && eventDelay == -1);
    }

    stageEventIndex = 0;
    currentArea = 54;
    player.lighting.rotation.y = 1.0f;
    player.position = {12100, -200, -6700, 1};
    assert(!tesshuEvent0());
    player.position.y += 1;
    assert(tesshuEvent0() == FadeToEvent);
    currentArea = 45;
    player.position.y = -4598;
    assert(rikimaruEvent6() == FadeToEvent);
    player.position.y -= 0.001f;
    assert(!rikimaruEvent6());
    stageEventIndex = 2;
    stageEventFlags = 0x102;
    assert(tesshuEvent0() == FadeToEvent && stageEventFlags == 0x100);
    assert(tesshuEvent0() == ImmediateEvent && !stageEventFlags);

    Actor victim = {}, attacker = {};
    stageActors.actors[13] = &victim;
    assert(!stage2DefeatPending());
    victim.flags = ActorActive;
    assert(stage2DefeatPending());
    victim.lastAttacker = &attacker;
    assert(!stage2DefeatPending());
    attacker.lighting.modelId = 71;
    assert(stage2DefeatPending());
    attacker.lighting.modelId = 0;
    attacker.category = 4;
    assert(stage2DefeatPending());
    victim.health = 1.0f;
    assert(!stage2DefeatPending());
    stageActors.actors[13] = 0;

    currentArea = 42;
    gameFlags = 0;
    timerFlags = missionFlags = 0;
    assert(!rikimaruEvent5() && (missionFlags & ReplaceStageAreas));
    assert(duration == 30 && timerFlags == 1 && controlLocks == 9);
    assert(!rikimaruEvent5() && fades == 1);
}

static void checkStart()
{
    for (int scenario = 0; scenario < 3; ++scenario) {
        stageSignals = controlLocks = timerFlags = fades = 0;
        gameMode = InMission;
        gameFlags = Timing50Hz;
        currentStage = 0;
        stageLayout = 0;
        startEvents();
        manager.trigger = rikimaruEvent0;
        currentArea = scenario == 0 ? 35 : 45;
        stageEventIndex = scenario == 0 ? 1 : 0;
        manager.update = checkEvent;
        eventBlockers = scenario == 2;
        player.health = 0.0f;
        if (!eventBlockers)
            assert(!canStartEvent());
        player.health = 10.0f;
        manager.update(&manager);
        if (scenario == 0) {
            assert(fades == 1 && duration == 25 && controlLocks == 9 && timerFlags == 1);
            manager.update(&manager);
            assert(manager.update == waitForEventFade && gameMode == InMission);
            complete = true;
            manager.update(&manager);
        } else if (scenario == 1) {
            assert(!fades && timerFlags == 1 && !controlLocks);
        } else {
            assert(eventRequests == 1 && !timerFlags && !fades && gameMode == InMission);
            eventBlockers = 0;
            currentArea = 0;
            manager.update(&manager);
            assert(!eventRequests);
        }
        assert(manager.update == beginEvent && gameMode == InCutscene && previousEventMode == InMission);
        active = false;
    }
}

void checkSceneFiles();
void checkPlayback();

int main(int argc, char **argv)
{
    mission = &state;
    mission->player = playerActors[0] = &player;
    player.health = 10;
    if (argc == 2 && !strcmp(argv[1], "cuts")) {
        checkSceneFiles();
        return 0;
    }
    disc = argc == 2 && !strcmp(argv[1], "disc");
    allRoutes();
    disc = false;
    route = currentStage = stageLayout = 0;
    textLanguage = voiceLanguage = English;
    runRoute(true);
    checkTriggerTiming();
    checkStart();
    checkPlayback();
}
