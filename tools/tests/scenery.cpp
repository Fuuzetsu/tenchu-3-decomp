// Use the real stage dispatcher, scheduler and effect lists. Capture
// model loading, light assignments, frame submissions and background hooks.
#include "area_lights.h"
#include "area_loading.h"
#include "body_list.h"
#include "effect_queue.h"
#include "legacy_files.h"
#include "mission_event.h"
#include "model_motion.h"
#include "model_rain.h"
#include "screen.h"
#include "stage.h"
#include "stage_splash.h"
#include "stage_control.h"
#include "stage_scenery.h"
#include "stage_transition.h"
#include <cassert>
#include <initializer_list>

extern int events;
extern unsigned stageBlockCount;
extern void *stageBlocks[16];
unsigned short stageEventFlags;
static int rain, ambience, screens, files, boss, largeGear;
static int background, closed, submitted, models, draws, advanced;
static unsigned char objects[0x110000];

void createStage0Boss() { ++boss; }
void createStage1Door() {}
void startStageAmbience() { ++ambience; }
void createStage3Lamps() {}
void createStage3Npc() {}
void createSlidingScreen(const Vec4 *point, int offset)
{
    assert(point->y == -490 && offset > 320000);
    ++screens;
}
void createTransom(const Vec4 *point) { assert(point->x == 15256 && screens == 7); }
void createStage4Locks() {}
void createStage4Bodies() {}
void createStage5Npc() {}
void createStage6Lamps() {}
void createStage6Fire() {}
void createStage7Actors() {}
void createStage7Traps() {}
void createStage7Gears() {}
void createStage7LargeGear() { ++largeGear; }

static void checkTreeRain()
{
    for (auto task = taskHead; task; task = task->next) {
        if (task->update != updateModelRain)
            continue;
        auto effect = static_cast<ModelRain *>(task);
        assert(effect->count == 27 && effect->drops);
        auto model = effect->source;
        assert(model->modelId == 97 - rain && model->ambientIndex == 8);
        assert(model->nearest[3] == 3 && model->flags & 2);
        ++rain;
    }
}

int prepareBackgroundBlock(void *block) { assert(block); return 0; }
void initBackgroundEntry(void *work, void *block) { assert(work && block); ++background; }
void submitBackgroundEntry(void *work, int mode) { assert(work && !mode); ++submitted; }
void closeBackgroundEntry(void *work) { assert(work); ++closed; }

void setModelLights(ModelLighting *model, int a, int b, int c, int d, int ambient)
{
    assert(!ambient);
    if (currentStage == 4)
        assert(!a && b == 1 && c == 2 && d == 3);
    else
        assert(currentStage == 5 && a == 32 && b == 35 && c == 33 && d == 34);
    model->nearest[3] = d;
}

int loadActorModel(ModelLighting *model, int id, int option)
{
    assert(!option);
    *model = {};
    model->modelId = id;
    ++models;
    return 1;
}
void releaseActorModel(ModelLighting *) { --models; }
void initModelAnimation(ModelLighting *model, int bank, int offset)
{
    assert((bank == 96 && offset == model->modelId - 94) ||
           (bank == 98 && offset == 2) || (bank == 69 && offset == 5));
}
int advanceModelAnimation(ModelLighting *) { ++advanced; return 1; }
int drawActorModel(ModelLighting *, int mode) { assert(mode == 2); ++draws; return 1; }

ModelLighting *testLegacyModel;
int testLegacyFile = 67;
int legacyDraws, legacyReleases;

void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    if (model == testLegacyModel)
        assert(!offset && !variant && !mode && file == testLegacyFile);
    else
        assert(offset && !variant && mode == 1);
    *model = {};
    model->modelId = file;
}
void initLegacyFile(ModelLighting *model, const int *offset, unsigned variant, const char *path, signed char mode)
{
    assert(offset && !variant && mode == 1 && path && *path);
    *model = {};
    ++files;
}
void releaseLegacyModel(ModelLighting *model)
{
    if (testLegacyModel && model == testLegacyModel)
        ++legacyReleases;
}
void updateModelBounds(ModelLighting *) {}
int drawModel(ModelLighting *model, int mode)
{
    assert(mode == 2);
    if (testLegacyModel && model == testLegacyModel)
        ++legacyDraws;
    ++draws;
    return 1;
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void birdTurn()
{
    StagePropTask bird = {};
    bird.phase = 9;
    bird.swing = 0.005f;
    stageActive = 1;
    updateStage5Bird(&bird);
    assert(bird.phase == 9 && bird.secondaryAngle > 0 && bird.secondaryAngle < bird.swing);
    updateStage5Bird(&bird);
    assert(bird.phase == 8 && bird.secondaryAngle == bird.swing);
    bird.swing = -0.001f;
    updateStage5Bird(&bird);
    assert(bird.phase == 8 && bird.secondaryAngle > bird.swing);
    updateStage5Bird(&bird);
    assert(bird.phase == 7 && bird.secondaryAngle == bird.swing);
}

void checkScenery()
{
    stageObjectData = objects;
    stageBlocks[0] = objects;
    stageBlocks[1] = objects + 16;
    birdTurn();
    for (int slot : {0, 1, 3, 4, 5, 6, 7, 16, 28}) {
        currentStage = slot;
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            int ticks = slot == 1 ? 4 : slot == 3 || slot == 6 || slot == 7 ? 1 : 6;
            stageLoadStep = stageEventFlags = stageEventIndex = missionFlags = 0;
            events = rain = ambience = screens = files = boss = largeGear = 0;
            background = closed = submitted = draws = advanced = 0;
            stageBlockCount = slot == 6 ? 2 : slot == 4 || slot == 5 ? 0 : 1;
            activeAreaMask = ~0u;
            for (int i = 0; i < ticks; ++i) {
                assert(stageLoadStep == i);
                assert(startStageScene(slot) == (i == ticks - 1));
            }
            assert(events == 1 && stageBlockCount == (unsigned)background);
            stageActive = 1;
            int splash = 0;
            for (auto *job = taskHead; job; job = job->next)
                if (job->update == updateStage0Splash || job->update == updateStage1Splash ||
                    job->update == updateStage3Splash || job->update == updateStage4Splash)
                    ++splash;
            switch (slot) {
            case 0: case 16: case 28:
                assert(ambience == (slot != 0 || stageLayout != 0));
                assert(splash == (slot != 16) && boss == (stageLayout == 2));
                if (slot == 16) {
                    tick();
                    assert(advanced == 3 && draws == 3);
                    stageEventIndex = 1;
                    tick();
                    assert(advanced == 4 && draws == 4);
                    stageEventIndex = 3;
                    tick();
                    assert(draws == 4);
                }
                break;
            case 1:
                assert(splash == 1 && flameContacts.capacity == 10);
                break;
            case 3:
                assert(screens == 7 && files == (stageLayout == 2 ? 4 : 0));
                activeAreaMask = 0;
                tick();
                assert(!draws);
                tick();
                assert(draws == 2);
                missionFlags = 1;
                stageEventIndex = 1;
                tick();
                assert(draws == 2);
                break;
            case 4:
                checkTreeRain();
                assert(rain == 2 && stage4GroupCount == 1 && splash == 1);
                tick(1);
                assert(!advanced && draws == 2);
                tick();
                assert(advanced == 2 && draws == 4);
                break;
            case 5:
                assert(stageEventFlags == (stageLayout == 1 ? 0x1f00 : 0));
                activeAreaMask = 0;
                tick();
                assert(draws == (stageLayout ? 0 : 2));
                activeAreaMask = 16;
                draws = 0;
                tick();
                assert(draws == (stageLayout ? 3 : 5));
                break;
            case 6:
                assert(files == (stageLayout == 2) && !!(missionFlags & 2) == !!stageLayout);
                activeAreaMask = 0x100;
                tick();
                assert(submitted == 1);
                activeAreaMask = 0x20100;
                tick(1);
                assert(submitted == 3);
                break;
            case 7:
                assert(largeGear == (stageLayout == 1));
                break;
            }
            stageSignals = EndStage;
            for (int i = 0; i < 4; ++i)
                tick();
            assert(taskCount == 2 && !actorBodyCount && !models && closed == background);
            stageSignals = 0;
        }
    }
    stageBlockCount = 0;
}
