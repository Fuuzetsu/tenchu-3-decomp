// Run the stage loaders with real layer selection, actor fall checks,
// task dispatch and prop teardown. Stop at mesh, door and draw calls.
#include "area_loading.h"
#include "block_pool.h"
#include "doors.h"
#include "enemy.h"
#include "game_state.h"
#include "light_patch.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_maps.h"
#include "stage_props.h"
#include <cassert>

short currentStage;
signed char stageEventIndex;
unsigned short stageLayout;
unsigned stageSignals, repeatButtons[2];
AreaSlot areaSlots[8];
HeightMap *heightMaps[8];
HeightMap *(*findHeightMap)(Vec4 *);
int (*drawStageModel)(ModelLighting *, int);
int stageLoadStep;
static int names, doors, shards, draws, released, created;

void setAreaMeshNames() { ++names; }
int loadInitialAreas() { return ++stageLoadStep == 202; }
void createDoors() { ++doors; }
void initShardSlots() { ++shards; }
int animateStageModel(ModelLighting *, int) { assert(false); return 0; }

#define AREA(n) void updateStage##n##Area(Vec4 *) { assert(false); }
AREA(0) AREA(1) AREA(2) AREA(3) AREA(4) AREA(5) AREA(6) AREA(7) AREA(8)
AREA(9) AREA(16) AREA(17) AREA(18) AREA(26) AREA(29) AREA(30)
#undef AREA
#define BOX(n) int queryStage##n##Box(Vec4 *) { return n; }
BOX(0) BOX(1) BOX(2) BOX(3) BOX(4) BOX(6) BOX(17) BOX(29)
#undef BOX
#define LIGHT(n) int stage##n##Lighting(Actor *) { return n; }
LIGHT(0) LIGHT(1) LIGHT(2) LIGHT(3) LIGHT(4) LIGHT(5) LIGHT(6) LIGHT(7) LIGHT(17) LIGHT(26)
#undef LIGHT
int alwaysAlternateLighting(Actor *) { return 1; }
unsigned stage7ActorResponse(Actor *, Vec4 *, float *) { return 7; }
int checkStage7Zone() { return 7; }

void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    assert(!offset && !variant && mode == 1);
    assert(file == (currentStage == 4 ? 333 : 483) + created++);
    model->modelId = file;
}
void releaseLegacyModel(ModelLighting *) { ++released; }
int advanceModelAnimation(ModelLighting *) { return 1; }
void updateModelBounds(ModelLighting *) {}
int drawModel(ModelLighting *, int mode) { assert(mode == 2); ++draws; return 1; }

static void gates()
{
    assert(created == 2 && taskCount == 4);
    auto *second = (StagePropTask *)taskHead->next;
    auto *first = (StagePropTask *)second->next;
    assert(first->group == 17 && first->alternate == second->update);
    assert(second->group == 2 && !second->alternate);
    stageEventIndex = 1;
    setStageActive(0);
    runTasks(0);
    setStageActive(1);
    missionFlags = 1;
    runTasks(0);
    assert(!draws);
    missionFlags = 0;
    runTasks(1);
    assert(draws == 1 && !first->phase);
    stageEventIndex = 2;
    runTasks(0);
    assert(draws == 3);
    if (currentStage == 4) {
        assert(first->phase == 1 && second->phase == 1 && first->model.rotation.y < -1.7f);
        runTasks(0);
        assert(draws == 4);
    } else {
        assert(!first->phase && !second->phase);
        assert(first->model.position.z == -1995 && second->model.position.z == -2205);
        runTasks(0);
        assert(draws == 5);
    }
    stageSignals = EndStage;
    for (int tick = 0; tick < 4; ++tick)
        runTasks(0);
    assert(taskCount == 2 && released == 2);
    stageSignals = 0;
}

struct Cell {
    AreaMap header;
    signed char area;
};

static void limits()
{
    static const struct {
        int stage, map, area, height;
    } cases[] = {
        {1,0,34,-400}, {1,0,40,-1600}, {1,0,43,-400},
        {2,2,25,-450}, {2,2,6,-450}, {2,2,109,-450}, {2,2,10,-450}, {2,2,26,-120}, {2,2,11,-120},
        {4,0,25,-4500}, {4,0,26,-4500}, {4,0,27,-5000}, {4,0,28,-5000}, {4,0,8,-3100},
        {4,0,29,-3100}, {4,0,30,-2900}, {4,0,5,-4600}, {4,0,31,-4600}, {4,0,32,-4900}, {4,0,33,-4400},
        {6,1,25,-1000}, {6,1,26,-900}, {6,1,27,-1000}, {6,1,28,-1500},
        {6,1,29,-2200}, {6,1,30,-2000}, {6,1,31,-2000}, {6,1,32,-2000},
        {7,0,80,-330}, {7,0,81,-330}, {7,0,82,-330}, {7,1,83,-1490},
        {7,1,84,-1370}, {7,2,87,-4200}, {7,2,90,-3400},
        {8,0,25,-2800}, {9,0,25,-100}, {9,0,26,-1900}, {9,0,20,-3000},
        {9,0,21,-3000}, {9,0,27,-3000}, {30,0,0,-600}
    };
    bool mapped = false;
    for (auto &test : cases) {
        if (test.stage != currentStage)
            continue;
        mapped = true;
        Cell cell = {{16, 16, -16, 16, 1, 0, 0, 0, {sizeof(AreaMap)}}, (signed char)test.area};
        areaMaps[test.map] = &cell.header;
        Vec4 position = {1, float(test.height), -1, 1};
        assert(!inFallZone(&position, 2));
        position.y += 0.25f;
        assert(inFallZone(&position, 2));
        if (currentStage == 2)
            assert(!inFallZone(&position, 1));
        areaMaps[test.map] = nullptr;
        if (currentStage != 30)
            assert(!inFallZone(&position, 2));
    }
    assert(!!stageFallZone == mapped);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    static AreaBinding binding;
    areaSlots[1].bindings = &binding;
    static const struct {
        short stage;
        int (*load)();
        void (*update)(Vec4 *);
        int doors, shards;
    } scenes[] = {
#define SCENE(n, d, s) {n, initStage##n, updateStage##n##Area, d, s}
        SCENE(0,1,1), SCENE(1,0,1), SCENE(2,1,0), SCENE(3,1,0), SCENE(4,0,1),
        SCENE(5,0,0), SCENE(6,0,0), SCENE(7,0,0), SCENE(8,0,0), SCENE(9,0,0),
        {16, initStage0, updateStage16Area, 1, 1}, SCENE(17,1,0), SCENE(18,0,0),
        SCENE(26,0,0), {28, initStage0, updateStage16Area, 1, 1}, SCENE(29,1,1), SCENE(30,1,1)
#undef SCENE
    };
    for (auto &scene : scenes) {
        currentStage = scene.stage;
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            names = doors = shards = created = released = draws = 0;
            stageLoadStep = 200;
            stageActorResponse = stage7ActorResponse;
            stageZoneCheck = checkStage7Zone;
            updateStageArea = nullptr;
            assert(!scene.load() && !doors && !shards && !created);
            assert(updateStageArea == scene.update && findHeightMap && names == 1);
            assert(scene.load() && names == 1 && doors == scene.doors && shards == scene.shards);
            bool retain = scene.stage == 1 || scene.stage == 6 || scene.stage == 7 ||
                          scene.stage == 8 || scene.stage == 9;
            assert(!!stageActorResponse == retain && !!stageZoneCheck == retain);
            if (scene.stage == 5)
                assert(stage5AreaLayer == (stageLayout ? 2 : 0) && stage5DrawTable == stage5DrawMasks);
            if (scene.stage == 9)
                assert(stage9EventBindings == (stageLayout ? nullptr : &binding));
            limits();
            if ((scene.stage == 4 && stageLayout == 1) || scene.stage == 30)
                gates();
            else
                assert(!created && taskCount == 2);
        }
    }
}
