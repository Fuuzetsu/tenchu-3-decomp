#include "block_pool.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_scenery.h"
#include <cassert>
#include <initializer_list>

unsigned repeatButtons[2], stageSignals, missionFlags, activeAreaMask;
int stageActive;
signed char stage7CurrentArea;
static unsigned char objects[1500000];
unsigned char *stageObjectData = objects;
static ModelLighting *mesh[32];
static int files[32], loads, releases, draws, advanced, bounds, inArea;
static int rolls;
static constexpr float degree = 0.017453292f;

signed char areaIsActive(const Vec4 *, int *) { return inArea; }
float randomUnit() { ++rolls; return 0; }
void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    if (offset) {
        auto *p = (const unsigned char *)offset;
        assert(p >= objects && p < objects + sizeof(objects));
    }
    assert(!variant && mode == 1 && loads < 32);
    mesh[loads] = model;
    files[loads++] = file;
}
void releaseLegacyModel(ModelLighting *model)
{
    for (int i = 0; i < loads; ++i) {
        if (mesh[i] == model) {
            mesh[i] = nullptr;
            ++releases;
            return;
        }
    }
    assert(false);
}
void releaseActorModel(ModelLighting *) { ++releases; }
int advanceModelAnimation(ModelLighting *) { return ++advanced; }
void updateModelBounds(ModelLighting *) { ++bounds; }
int drawModel(ModelLighting *, int mode)
{
    ++draws;
    assert(mode == 2 && draws == bounds && draws == advanced);
    return 1;
}

static void begin()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    stageSignals = missionFlags = activeAreaMask = stage7CurrentArea = 0;
    loads = releases = draws = advanced = bounds = rolls = inArea = 0;
    stageActive = 1;
}

static void closeStage()
{
    stageSignals = EndStage;
    stageActive = 0;
    runTasks(0);
    assert(!releases);
    runTasks(0);
    assert(releases == loads && taskCount > 2);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static void lamps()
{
    for (int stage : {3, 6, 29}) {
        begin();
        if (stage == 3) createStage3Lamps();
        if (stage == 6) createStage6Lamps();
        if (stage == 29) createStage29Lamps();
        assert(loads == (stage == 3 ? 9 : stage == 6 ? 10 : 7));
        stageActive = 0;
        runTasks(0);
        assert(!draws && !rolls);
        stageActive = 1;
        if (stage != 29) {
            runTasks(0);
            assert(!draws && !rolls);
        }
        activeAreaMask = 0x20000;
        runTasks(0);
        assert(draws == loads && rolls == 2 * loads);
        assert(mesh[0]->rotation.y > 0);
        if (stage == 6)
            assert(mesh[0]->rotation.x > 0 && mesh[0]->rotation.y == mesh[9]->rotation.y);
        else
            assert(mesh[loads - 1]->rotation.y == 4 * mesh[0]->rotation.y);
        float previous = mesh[0]->rotation.y;
        runTasks(1);
        assert(draws == 2 * loads && mesh[0]->rotation.y == previous);
        runTasks(0);
        assert(draws == 3 * loads && rolls == 2 * loads && mesh[0]->rotation.y > previous);
        closeStage();
    }
}

static void gears()
{
    begin();
    createStage7Gears();
    assert(loads == 4 && taskCount == 4);
    runTasks(0);
    assert(!draws);
    for (int i = 0; i < 4; ++i) {
        assert(files[i] == 388 + i);
        assert(mesh[i]->rotation.x == (i & 1 ? -degree : degree));
    }
    runTasks(1);
    assert(draws == 4 && mesh[0]->rotation.x == degree);
    stage7CurrentArea = 18;
    runTasks(0);
    assert(draws == 8 && mesh[0]->rotation.x == 2 * degree);
    closeStage();

    begin();
    createStage7LargeGear();
    runTasks(0);
    assert(loads == 10 && !draws);
    for (int area : {1, 12}) {
        stage7CurrentArea = area;
        runTasks(0);
        runTasks(1);
        for (int i = 0; i < 10; ++i) {
            assert(files[i] == 375 + i);
            int axis = i < 6 ? 1 : 0;
            int sign = i == 1 || i == 4 || i == 5 || i == 6 || i == 8 ? -1 : 1;
            assert(mesh[i]->rotationAxis[axis] == sign * degree * (area == 1 ? 1 : 2));
            assert(!mesh[i]->rotationAxis[1 - axis]);
        }
    }
    assert(draws == 40);
    closeStage();
}

static void scenery()
{
    begin();
    createStage1Door();
    createStage2Doors();
    createStage2Props();
    createStage4Locks();
    createStage8Fence();
    createStage26Grass();
    CollisionGroup group = {};
    assert(handleProp9(&group) == 1 && (group.flags & GroupDisabled));
    group.index = 1;
    assert(handleProp9(&group) == 1);
    assert(loads == 19);
    for (int i = 0; i < 4; ++i)
        assert(files[i] == 206 + i && mesh[i]->position.x == 22200 && !mesh[i]->position.w);
    assert(files[4] == 221 && files[5] == 223 && files[8] == 325 && files[18] == 432);
    runTasks(0);
    assert(draws == 10);
    activeAreaMask = 0x280;
    inArea = 1;
    missionFlags = 2;
    runTasks(0);
    assert(draws == 10 + 19);
    missionFlags = 1;
    runTasks(0);
    assert(draws == 10 + 19 + 9);
    closeStage();

    begin();
    auto *mechanism = (StageMechanism *)createTask(releaseStageMechanism, 7000, sizeof(StageMechanism), "Prop");
    auto *actor = (Actor *)createTask(releaseSceneryActor, 9400, sizeof(Actor), "Boss");
    mesh[loads++] = &mechanism->model;
    runTasks(0);
    assert(mechanism->phase == 1 && actor->phase == 1 && releases == 2);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

int main()
{
    lamps();
    gears();
    scenery();
}
