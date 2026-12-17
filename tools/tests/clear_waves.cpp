#include "stage_lesson.h"
static StageLesson lesson;
#include "debug_text.h"
#include "match_banner.h"
#include "mission.h"
#include "vanish.h"
#include <cstring>

unsigned stageSignals, timeLimitFlags;
char debugText[256];
static unsigned short mode;
static int drawn, banners;
static int objectiveClock, icons;
static char minute[4], second[4];
static unsigned timerColor;

unsigned short getGameMode() { return mode; }
int setTextMode(unsigned short page)
{
    assert(!page);
    return 1;
}
int drawColoredText(int x, int y, const char *text, int size, unsigned color)
{
    if (objectiveClock) {
        assert((y == 15 || y == 120) && !size && color == (drawn ? timerColor : color));
        timerColor = color;
        return ++drawn;
    }
    assert((y == 15 || y == 120) && !size && std::strlen(text) < 4);
    if (drawn % 3 == 0) {
        assert(x == (y == 15 ? 500 : 276));
        timerColor = color;
        std::strcpy(minute, text);
    } else if (drawn % 3 == 1) {
        assert(x == (y == 15 ? 554 : 330) && color == timerColor);
        std::strcpy(second, text);
    } else {
        assert(x == (y == 15 ? 536 : 312) && color == timerColor && std::strcmp(text, ":") == 0);
    }
    return ++drawn;
}
MatchBanner *startTimeUp(int *done)
{
    assert(done == &event.messageDone);
    ++banners;
    return nullptr;
}

static void checkClearTimer()
{
    for (int rate : {50, 60}) {
        gameFlags = rate == 50 ? Timing50Hz : 0;
        gameSave.data.difficulty = rate == 50 ? 0 : 1;
        reset(clearStage7Layout1, 19);
        drawn = 0;
        tick();
        assert(event.phase == 1 && event.timeLeft == rate * 1200);
        drawStage7Timer(&event);
        enableClearEvent();
        tick();
        missionFlags = 1;
        tick();
        missionFlags = 0;
        mode = 5;
        tick();
        mode = 0;
        disableClearEvent();
        tick();
        assert(!drawn && event.timeLeft == rate * 1200);
        enableClearEvent();
        event.timeLeft = rate * 60;
        tick();
        assert(drawn == 3 && timerColor == 0x80808080);
        assert(!std::strcmp(minute, " 1") && !std::strcmp(second, "00"));
        tick();
        assert(drawn == 6 && timerColor == 0x80000080);
        assert(!std::strcmp(minute, " 0") && !std::strcmp(second, "59"));
        event.timeLeft = 1;
        tick();
        assert(!event.timeLeft && !controlLocks && !player.requests);
        tick();
        assert(controlLocks == 7 && !event.timeLeft && event.phase == 101);
        assert(player.requests == (rate == 50 ? 0x401 : 1));
        assert(!std::strcmp(second, "00"));
    }
    reset(clearStage7Layout1, 19);
    stageEventFlags = 0;
    eventRequests = 2;
    tick();
    target.stateFlags = TargetDefeated;
    tick();
    tick();
    assert(stageEventFlags == 2 && removed == 1);
    partner.lighting.modelId = 17;
    stageActors.actors[1] = &partner;
    missionFlags |= 2;
    tick();
    partner.health = 0;
    tick();
    tick();
    assert(stageEventFlags == 6 && removed == 2 && event.phase == 6);
    reset(clearStage26, 0);
    tick();
    assert(!banners);
    timeLimitFlags = 0x80;
    tick();
    tick();
    assert(banners == 1 && !player.requests);
    event.messageDone = 1;
    tick();
    assert(player.requests == 0x82);
}

static WaveLight waveLights[11];
static Actor wave[11];
static int created, spawned, spouts, destroyed;
static const int rolls[] = {0, 0, 4, 4, 4, 1, 1, 5, 3};
static const int points[] = {6120, 5600, 5700, 6020, 6020, 5300, 6120, 5600, 5300};
static const int types[] = {57, 57, 58, 57, 61, 57, 61, 58, 61};

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (callback == updateClearEvent) {
        assert(priority == 150 && size == sizeof(ClearEvent) && !std::strcmp(name, "CLREVT"));
        event = {};
        event.update = callback;
        return &event;
    }
    if (callback == updateStageLesson) {
        assert(priority == 151 && size == sizeof(StageLesson) && !std::strcmp(name, "lesson"));
        lesson = {};
        lesson.update = callback;
        return &lesson;
    }
    assert(callback == updateWaveLight && priority == 9100 && size == sizeof(WaveLight));
    assert(!std::strcmp(name, "ST05PE") && created < 11);
    WaveLight *light = &waveLights[created++];
    *light = {};
    light->update = callback;
    return light;
}

void destroyTask(Task *task)
{
    if (task == &lesson) {
        assert(task->update == updateStageLesson);
        task->update = nullptr;
        return;
    }
    assert(task->update == updateWaveLight);
    task->update = nullptr;
    ++destroyed;
}
int randomInt()
{
    assert(spawned < 9);
    return rolls[spawned];
}
int spawnEnemy(int character, unsigned short id, float heading, const Vec4 *point)
{
    assert(spawned < 9 && character == types[spawned] && id == 62 && heading == 0);
    assert(point->x == points[spawned] && point->w == 1);
    stageActors.actors[stageActors.count++] = &wave[2 + spawned++];
    return 1;
}
void createDarkSpout(Vec4 *point)
{
    assert(point == &wave[2 + spouts].position);
    ++spouts;
}

static void finishMember(int index)
{
    WaveLight &light = waveLights[index];
    wave[index].stateFlags = TargetDefeated;
    light.update(&light);
    assert(light.actor->lighting.lightScale.x == 128 && !light.update);
}

static void checkClearWaves()
{
    for (int rate : {50, 60}) {
        reset(clearStage5Layout0, 0);
        stageSignals = created = spawned = spouts = destroyed = restored = 0;
        gameFlags = rate == 50 ? Timing50Hz : 0;
        type.behaviors = actions;
        for (auto &member : wave)
            member = target;
        stageActors.count = 7;
        stageActors.actors[5] = &wave[0];
        stageActors.actors[6] = &wave[1];
        tick();
        assert(event.activeEnemies == 2 && created == 2 && event.lastSpawn == -1);
        for (int i = 0; i < 9; ++i) {
            if (i >= 2) {
                tick();
                assert(event.activeEnemies == 4 && spawned == i);
                finishMember(i - 2);
            }
            tick();
            tick();
            assert(spawned == i + 1 && event.spawnStep == 2);
            wave[i + 2].flags |= ActorReady;
            tick();
            tick();
            assert(created == i + 3 && spouts == i + 1 && event.waveIndex == i + 1);
            WaveLight &light = waveLights[i + 2];
            assert(light.actor == &wave[i + 2] && light.actor->enemyFlags == 7);
            for (int j = 0; j < rate; ++j)
                light.update(&light);
            Vec4 &scale = light.actor->lighting.lightScale;
            assert(scale.x == 0);
            light.update(&light);
            assert(scale.x == 128.0f / (rate == 50 ? 33 : 40));
            for (int j = 0; j < 41; ++j)
                light.update(&light);
            assert(scale.x == 128 && scale.y == 128 && scale.z == 128);
        }
        tick();
        tick();
        assert(event.phase == 2 && !restored && event.activeEnemies == 4);
        for (int i = 7; i < 11; ++i)
            finishMember(i);
        tick();
        assert(restored == 1 && destroyed == 11 && event.phase == 3 && !(missionFlags & 2));
    }
    stageSignals = 1;
    waveLights[0].update = updateWaveLight;
    waveLights[0].actor->stateFlags = 0;
    event.activeEnemies = 1;
    updateWaveLight(&waveLights[0]);
    assert(!event.activeEnemies && destroyed == 12);
}
