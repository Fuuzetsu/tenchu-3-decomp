// Single-cell maps isolate the area callback from the geometry of the
// disc maps. Keep the transition, camera selection and light tables live.
#include "area_lights.h"
#include "camera_control.h"
#include "camera_data.h"
#include "continue.h"
#include "controller.h"
#include "environment.h"
#include "fixed_flames.h"
#include "mission_event.h"
#include "player_camera.h"
#include "resource.h"
#include "results.h"
#include "stage_maps.h"
#include "stage0_regions.h"
#include "stage_rain.h"
#include "save.h"
#include "screen.h"
#include "stage_callbacks.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "stage_transition.h"
#include "test_vectors.h"
#include <cassert>
#include <cmath>
#include <initializer_list>

static Mission session;
static Actor player;
Actor *playerActors[2] = {&player};
CameraController *cameraControllers[2];
StageActors stageActors;
GameProgress progress;
MissionStats missionStats[2];
short currentStage;
signed char stageSlotIndex;
unsigned short controllerFlags;
unsigned short stageView, stageLayout, cameraZone, areaDrawModes[8];
unsigned char hideOverlay, areaLoadStep;
signed char currentArea;
AreaGeometry *pendingGeometry;
StageMesh::StageMesh() {}
StageMesh::~StageMesh() {}
StageMesh areaMeshes[8], *areaDrawMeshes[8];
StageDrawNode areaDrawNodes[8];
AreaLights areaLights;
struct MapCell {
    AreaMap map;
    signed char area;
};
static MapCell cells[8];
static int order[8], mode[8], draws, fades, frames, resets, sky, environment, setups;
static int lightGroups, lightUpdates, loads;
static const AreaLightGroup *groups[16];
static FadeMode fade;
static bool finished, ready;
static Vec4 focus;

int submitModelNode(ModelDrawNode *node, int value)
{
    int i = 0;
    while (i < 8 && node != &areaDrawNodes[i])
        ++i;
    assert(i < 8 && mode[i] == -1);
    mode[i] = value;
    order[draws++] = i;
    return 1;
}

void setEnvironment(int id) { environment = id; ++setups; }
void selectSky(int index) { sky = index; }
void startFade(int count, FadeMode value) { ++fades; frames = count; fade = value; }
int fadeComplete() { return finished; }
short actorPauses() { return 0; }
static short suspended;
short gameplaySuspended() { return suspended; }
int carriedCount(int, Loadout *) { assert(false); return 0; }
int waitForAreaLoads() { return 1; }
int loadAreaGeometry()
{
    ++loads;
    if (!currentStage && ready)
        loadedAreas[0] = AreaReady | pendingGeometry->mesh;
    return ready;
}

void resetCameraController(CameraController *, const Vec4 *p, float angle, int mode)
{
    assert(p == &player.stagePosition && angle == player.lighting.rotation.y && !mode);
    ++resets;
}

int buildViewBoxes(float distance, int count)
{
    assert(distance == 5000 && count == 5);
    return 0;
}

void selectAreaLights(AreaLights *list, const Vec4 *point, const AreaLightGroup *group)
{
    assert(list == &areaLights && point == &focus && lightGroups < 16);
    groups[lightGroups++] = group;
}

void applyAreaLights() { ++lightUpdates; }

static void tick(void (*callback)(Vec4 *))
{
    for (int &value : mode)
        value = -1;
    lightGroups = draws = lightUpdates = 0;
    callback(&focus);
}

static void setup(short stage, int layout)
{
    currentStage = stage;
    stageLayout = layout;
    stageEventIndex = 0;
    eventRoute[0] = stageSwapCount = eventState = controllerFlags = 0;
    missionFlags = timerFlags = gameFlags = stageEventFlags = 0;
    stageActors.playerLockFlags = controlLocks = 0;
    stage7AreaFlags = stageEffectFlags = 0;
    areaFadeFrames = areaChangeIndex = 0;
    sky = environment = setups = fades = resets = loads = 0;
    finished = ready = false;
    player = {};
    player.health = 100;
    focus = {10, 0, -10, 1};
    for (int i = 0; i < 8; ++i) {
        cells[i] = {{20000, 20000, -20000, 20000, 1, 0, 0, 0, {sizeof(AreaMap)}}, 0};
        areaMaps[i] = &cells[i].map;
    }
    for (int i = 0; i < 8; ++i) {
        areaDrawMeshes[i] = &areaMeshes[i];
        areaDrawModes[i] = i % 4;
        loadedAreas[i] = AreaReady | i;
    }
}

static void tower()
{
    for (int stage : {16, 28}) {
        setup(stage, 0);
        for (int area : {54, 69, 55}) {
            cells[0].area = area;
            player.position = {12004, -426, -7212, 1};
            cameraZone = 0;
            tick(updateStage16Area);
            assert(draws == 2 && !mode[0] && mode[1] == 0x7001);
            assert(stageView == (area != 55) && stageViewMode == stageView);
            assert(cameraZone == stageView * 4 && currentArea == area);
            assert(lightGroups == 1 && groups[0] == &stage16LightGroup && lightUpdates == 1);
            player.position = {12600, -425, -6430, 1};
            tick(updateStage16Area);
            assert(stageView == (area != 55));
            player.position.x += 1;
            tick(updateStage16Area);
            assert(!stageView && !stageViewMode);
        }
    }
    setup(18, 0);
    areaMeshes[0].drawn = 1;
    areaDrawMeshes[0] = 0;
    tick(updateStage18Area);
    assert(draws == 1 && !mode[0] && !stageViewMode && !areaMeshes[0].drawn);
}

static void rooms()
{
    setup(17, 0);
    const int masks[] = {255, 181, 181, 61, 110, 17};
    for (int i = 0; i < 6; ++i) {
        cells[1].area = i;
        tick(updateStage17Area);
        for (int k = 0; k < 8; ++k)
            assert(mode[k] == ((masks[i] & (1 << k)) ? (k % 4 == 2 ? 0x7000 : 0) : -1));
        assert(stageView == (i >= 2) && lightUpdates == 1);
        assert(lightGroups == (i == 5 ? 1 : 3));
        assert(groups[0] == &stage17LightGroups[i == 5 ? 3 : 0]);
        assert(fixedFlameCounts[0] == (i == 5 ? 16 : 0));
        assert(fixedFlameCounts[1] == (i == 5 ? 0 : 4));
        assert(fixedFlameCounts[2] == (i == 5 ? 4 : 0));
    }
    loadedAreas[4] = 4;
    areaDrawMeshes[0] = 0;
    cells[0].area = 25;
    player.rotation.y = 1;
    tick(updateStage17Area);
    assert(!draws && !missionFlags);
    player.rotation.y = 0;
    tick(updateStage17Area);
    assert(missionFlags == ReplaceStageAreas && areaFadeFrames == 30);
    for (int i = 30; i; --i) {
        tick(updateStage17Area);
        assert(areaFadeFrames == i - 1 && !loads);
    }
    tick(updateStage17Area);
    assert(loads == 1 && !resets && pendingGeometry == stage17AreaChanges[0].areas);
    ready = true;
    tick(updateStage17Area);
    assert(resets == 1 && player.stagePosition.x == 12105 && fade == FromBlack);
    finished = true;
    cells[0].area = 0;
    tick(updateStage17Area);
    assert(!missionFlags && !controlLocks && !timerFlags);
}

static void stage26()
{
    for (int layout = 0; layout < 3; ++layout) {
        for (int event = 0; event < 2; ++event) {
            setup(26, layout);
            missionFlags = 1;
            stageEventIndex = event;
            eventCut = 8;
            hideOverlay = 0;
            tick(updateStage26Area);
            assert(hideOverlay && setups == 1 && missionFlags == 0x201);
            if (layout || event)
                assert(draws == 2 && !mode[1] && !mode[3] && sky == 1 && environment == 152);
            else
                assert(draws == 1 && !mode[2] && !sky && environment == 150);
            eventCut = 9;
            tick(updateStage26Area);
            assert(setups == 1 && draws == (layout ? 2 : 1));
        }
    }

    for (int pal : {0, 1}) {
        setup(26, 1);
        gameFlags = pal ? Timing50Hz : 0;
        progress.flags[3] = 0x40;
        frameTimers[MissionFrames] = 987 + pal;
        flames[1].count = 10;
        cells[0].area = 1;
        player.position = {8399, -300, -10750, 1};
        player.playerIndex = pal;
        tick(updateStage26Area);
        assert(!stageEventFlags && !fades && environment == 151 && !flames[1].count);
        player.position.x = 8400;
        tick(updateStage26Area);
        assert(stageEventFlags == 0x400 && fades == 1 && fade == ToBlack && frames == (pal ? 25 : 30));
        assert(controlLocks == 9 && stageActors.playerLockFlags == 1);
        ++frameTimers[MissionFrames];
        tick(updateStage26Area);
        assert(missionStats[pal].time == 987u + pal && !player.requests && progress.flags[3] == 0x40);
        finished = true;
        tick(updateStage26Area);
        assert(stageEventFlags == 0xc00 && progress.flags[3] == 0x42 && player.requests == 2);
        player.requests = 0;
        tick(updateStage26Area);
        assert(!player.requests && draws == 1 && !mode[0] && fades == 1);
    }
}

static void bonusRegions()
{
    setup(29, 0);
    struct Sample { float x, y, z; int area; };
    const Sample points[] = {
        {3000, -1499, -6200, 46}, {3000, -1500, -6200, 48}, {1950, -500, -5000, 47},
        {1420, -1000, -5700, 49}, {8000, -400, -2550, 15}, {3800, -700, -5150, 16},
        {8640, -1500, -1100, 17}, {2190, -1200, -4100, 18}, {6100, 0, -3000, 48},
        {4500, 0, -3000, 0}, {1200, -1000, -4500, 0}, {0, -1001, 0, 48},
        {2100, 0, -4600, 48}, {6000, 0, -10, 48}, {6001, 0, -10, 48}
    };
    // The smaller region 61 is enclosed by region 47.
    for (const auto &p : points) {
        focus = {p.x, p.y, p.z, 1};
        tick(updateStage29Area);
        assert(currentArea == p.area && stageView == (p.area != 0) && !cameraZone);
        assert(activeAreaMask == (p.x <= 6000) && lightUpdates == 1 && lightGroups == 1);
        assert(groups[0] == &stage29LightGroups[activeAreaMask]);
        assert(fixedFlameCounts[0] == (activeAreaMask ? 0 : 17));
        assert(fixedFlameCounts[1] == (activeAreaMask ? 7 : 0));
        assert(!missionFlags && draws == 1 && !mode[0]);
    }
    focus = {2100, 0, -4600, 1};
    for (int layout = 0; layout < 3; ++layout) {
        stageLayout = layout;
        for (int event = 0; event < 2; ++event) {
            stageEventIndex = event;
            tick(updateStage29Area);
            assert(currentArea == ((layout == 1 || (!layout && event)) ? 60 : 48));
        }
    }

    setup(30, 0);
    focus = {2401, -1899, -1361, 1};
    tick(updateStage30Area);
    assert(currentArea == 46 && stageView && !cameraZone);
    assert(lightGroups == 3 && groups[2] == &stage30LightGroups[2] && lightUpdates == 1);
    assert(fixedFlameCounts[0] == 13 && fixedFlameCounts[1] == 15 && fixedFlameCounts[2] == 1);
    focus.y = -1900;
    tick(updateStage30Area);
    assert(!currentArea && !stageView);
    missionFlags = 1;
    for (auto update : {updateStage29Area, updateStage30Area}) {
        currentArea = 4;
        tick(update);
        assert(!lightGroups && !lightUpdates && draws == 1 && !mode[0] && currentArea == 4);
    }
}

static void bonusTransitions()
{
    const Vec4 entrances[] = {
        {7900, -600, -2500, 1}, {3800, -600, -5050, 1},
        {8650, -1100, -1100, 1}, {2250, -1100, -4300, 1},
        {6150, -1200, -3000, 1}, {6000, -1200, -3000, 1}
    };
    const int arrivalX[] = {3798, 7951, 2259, 8680, 5631, 6373};
    const int arrivalZ[] = {-5138, -2495, -4180, -986, -3062, -3090};
    for (int pal : {0, 1}) {
        for (int i = 0; i < 6; ++i) {
            setup(29, 0);
            focus = entrances[i];
            gameFlags = pal ? Timing50Hz : 0;
            stageEventFlags = 7;
            missionFlags = 2;
            tick(updateStage29Area);
            assert(!fades && currentArea == 40 + i);
            missionFlags = 0;
            player.stateFlags = 4;
            tick(updateStage29Area);
            assert(!fades);
            player.stateFlags = 0;
            tick(updateStage29Area);
            assert(fades == 1 && fade == ToBlack && frames == (pal ? 25 : 30));
            assert(stageEventFlags == (7 | (16 << i)) && areaChangeIndex == 1 - i % 2);
            assert(controlLocks == 9 && timerFlags == 1 && (gameFlags & 0x1000000));
            for (int j = frames; j; --j) {
                tick(updateStage29Area);
                assert(draws == 1 && areaFadeFrames == j - 1 && !loads && fades == 1);
            }
            tick(updateStage29Area);
            assert(loads == 1 && !draws && (missionFlags & ReplacingStageData));
            assert(pendingGeometry == stage29AreaChanges[1 - i % 2].areas);
            ready = true;
            tick(updateStage29Area);
            assert(loads == 2 && !draws && !resets && (missionFlags & ReplaceStageHeights));
            tick(updateStage29Area);
            assert(fades == 2 && fade == FromBlack && frames == (pal ? 25 : 29));
            assert(!draws && resets == 1 && stageEventFlags == 7 && missionFlags == 0x9000);
            assert(player.cameraMode == RebaseCamera && player.stagePosition.w == 1);
            for (Vec4 p : {player.position, player.stagePosition, player.previousPosition, player.lighting.position})
                assert(p.x == arrivalX[i] && p.z == arrivalZ[i]);
            assert(std::abs(player.lighting.rotation.y) <= 3.141593f);
            focus = player.position;
            tick(updateStage29Area);
            assert(controlLocks && timerFlags && !(gameFlags & 0x1000000));
            finished = true;
            tick(updateStage29Area);
            assert(!controlLocks && !timerFlags && !missionFlags && draws == 1);
        }
    }
}

static int transition, requested;
void checkAreaTransition(signed char area) { transition = area; }
void requestArea(signed char area) { requested = area; }

extern StageBox stage1Boxes[], stage2Boxes[], stage3Boxes[];
extern StageBox stage4Boxes[], stage6Boxes[], stage17Boxes[], stage29Boxes[];

struct BoxTable {
    int stage;
    int (*query)(Vec4 *);
    StageBox *boxes;
    const char *alignment;
    std::initializer_list<int> skips;
};

static void boxQueries()
{
    const BoxTable tables[] = {
        {0, queryStage0Box, stage0Regions.map.boxes, "4535", {14, 36, 37, 40, 41}},
        {1, queryStage1Box, stage1Boxes, "54232542", {14, 26, 33, 34, 100, 101, 102, 104}},
        {2, queryStage2Box, stage2Boxes, "55", {3, 5, 14}},
        {3, queryStage3Box, stage3Boxes, "4554233242545433", {12, 14, 38, 39, 42, 43, 46, 47, 105, 111}},
        {4, queryStage4Box, stage4Boxes, "332523", {5, 7, 14, 104}},
        {6, queryStage6Box, stage6Boxes, "454223", {6, 7, 9, 12, 14, 101, 102, 106}},
        {17, queryStage17Box, stage17Boxes, "234245", {14}},
        {29, queryStage29Box, stage29Boxes, "3455", {40, 41, 42, 43}}
    };
    int boxes = 0;
    for (const auto &t : tables) {
        setup(t.stage, 0);
        stageBoxQuery = t.query;
        for (int value : t.skips) {
            cells[0].area = cells[1].area = currentArea = value;
            assert(inStageBox() == 1);
        }
        for (int i = 0; t.alignment[i]; ++i) {
            ++boxes;
            const auto &box = t.boxes[i];
            int align = t.alignment[i] - '0';
            player.position = {box.minX, box.minY, box.minZ, 1};
            currentArea = i + 15;
            int layer = player.position.x < 10500 ? 0 : 1;
            cells[layer].area = currentArea;
            cells[1 - layer].area = 0;
            Vec4 position = {-1, -2, -3, 1};
            assert(queryStageBox(&position) == align);
            assert(position.y == -2 && position.w == 1);
            if (align <= 3)
                assert(position.x == -1 && position.z == (box.minZ + box.maxZ) * 0.5f);
            else
                assert(position.x == (box.minX + box.maxX) * 0.5f && position.z == -3);
            player.position = {box.maxX, box.maxY, box.maxZ, 1};
            assert(inStageBox() == align);
            player.position.y += 1;
            assert(inStageBox() == 1);
            player.position.y -= 1;
            stageLayout = 2;
            bool disabled = (t.stage == 3 && i >= 6 && i <= 9) || (t.stage == 6 && i == 3);
            assert(inStageBox() == (disabled ? 0 : align));
            stageLayout = 0;
            missionFlags = 2;
            assert(inStageBox() == ((t.stage == 0 || t.stage == 29) ? 0 : align));
            missionFlags = 0;
        }
        cells[0].area = cells[1].area = currentArea = 0;
        assert(inStageBox() == 0);
        if (t.stage == 1) {
            player.position = {7420, -500, -21400, 1};
            currentArea = 27;
            assert(inStageBox() == 5);
        }
        if (t.stage == 3) {
            cells[0].area = 12;
            player.position.x = 10499;
            assert(inStageBox() == 1);
            player.position.x = 10500;
            assert(!inStageBox());
        }
    }
    assert(boxes == 52);
}

extern unsigned stageEventMask;
extern unsigned stage5AreaMasks[18];

static void gardens()
{
    setup(4, 0);
    cells[0].area = 101;
    const int masks[] = {15, 4, 5, 7, 3, 6, 5, 1, 12, 14, 11, 7, 5, 13, 6, 12};
    for (int i = 0; i < 16; ++i) {
        cells[1].area = i;
        tick(updateStage4Area);
        assert(transition == 101 && requested == 100 && currentArea == 101);
        assert(lightUpdates == 1 && lightGroups == stage4LightSets[i].count);
        const int passes[] = {0, 0x7000, 0x7000, 0x7001};
        for (int k = 0; k < 8; ++k)
            assert(mode[k] == ((masks[i] & (1 << k)) ? passes[k] : -1));
    }
    missionFlags = 3;
    tick(updateStage4Area);
    assert(!lightGroups && !lightUpdates && draws == 2 && !mode[2] && mode[7] == 0x7001);
    loadedAreas[2] = 2;
    areaDrawMeshes[7] = 0;
    tick(updateStage4Area);
    assert(!draws);
    for (int layout = 0; layout < 3; ++layout) {
        setup(5, layout);
        stage5DrawTable = stage5DrawMasks;
        stage5AreaLayer = layout ? 2 : 0;
        stage5LastArea = 0;
        cells[0].area = 4;
        cells[2].area = 6;
        cells[4].area = 100;
        cells[5].area = 101;
        activeAreaMask = 0x20000;
        for (int i = 0; i < 18; ++i) {
            unsigned previous = activeAreaMask;
            cells[1].area = i;
            stageEventIndex = 1;
            tick(updateStage5Area);
            assert(currentArea == (layout ? 6 : 4) && stage5LastArea == currentArea);
            assert(stage5EnteredArea == (i ? 0 : currentArea));
            assert(transition == (layout ? 101 : 100) && requested == currentArea - 1);
            assert(stageEventMask == 2 && activeAreaMask == stage5AreaMasks[i]);
            assert(fixedFlameCounts[1] == ((previous & 0x20000) ? 82 : 0));
            assert(fixedFlameCounts[0] == ((previous & 0x10) ? 86 : 0));
            assert(lightUpdates == 1 && lightGroups == stage5LightSets[i].count);
            unsigned visible = layout == 1 && (i == 4 || i == 5) ? 0x11 : stage5DrawMasks[i];
            for (int k = 0; k < 6; ++k)
                assert(mode[k] == ((visible & (1 << k)) ? (k < 4 ? 0 : 0x7001) : -1));
        }
        missionFlags = 2;
        tick(updateStage5Area);
        assert(draws == 2 && !mode[0] && mode[4] == 0x7001 && activeAreaMask == 0x30);
        missionFlags = 1;
        stageEventIndex = 2;
        tick(updateStage5Area);
        assert(!lightUpdates && !lightGroups && stageEventMask == 4);
        if (!layout)
            assert(draws == 1 && !mode[1]);
    }
    missionFlags = ReplaceStageAreas;
    areaFadeFrames = 1;
    setPlayerControlLock(1);
    tick(updateStage5Area);
    assert(draws && !areaFadeFrames && !loads);
    tick(updateStage5Area);
    assert(!draws && loads == 1 && pendingGeometry == stage5AreaChanges[0].areas && controlLocks);
    ready = true;
    tick(updateStage5Area);
    assert(!draws && !controlLocks && stageEventFlags == 0x40 && missionFlags == 0x9000);
    finished = true;
    tick(updateStage5Area);
    assert(!missionFlags);
}

static signed char *swapDone;
static int bossEffects;

void createStage9BossEffect() { ++bossEffects; }

void startStage9Swap(signed char *ready)
{
    assert(!*ready && !swapDone);
    swapDone = ready;
}

static void expectSlots(int mask)
{
    for (int i = 0; i < 8; ++i)
        assert(mode[i] == (mask & (1 << i) ? 0 : -1));
}

static void lateRooms()
{
    setup(8, 0);
    const int masks8[] = {15, 3, 4, 11, 14, 7, 5, 2, 7, 13, 7, 6};
    for (int i = 0; i < 12; ++i) {
        cells[1].area = i;
        stageEventIndex = i & 1;
        tick(updateStage8Area);
        expectSlots(masks8[i] | (stageEventIndex ? 16 : 0));
        assert(lightUpdates == 1 && lightGroups == stage8LightSets[i].count && stageView);
    }
    missionFlags = 1;
    tick(updateStage8Area);
    expectSlots(15);
    assert(!lightUpdates);

    setup(9, 1);
    const int masks9[] = {255, 25, 11, 81, 46, 102, 112, 37, 5, 1};
    for (int layer = 0; layer < 2; ++layer) {
        player.areaLayer = layer;
        for (int i = 0; i < 10; ++i) {
            cells[2 - layer].area = 0;
            cells[1 + layer].area = i;
            tick(updateStage9Area);
            expectSlots(masks9[i]);
            assert(lightUpdates == 1 && lightGroups == stage9LightSets[i].count && stageView);
            assert(areaLights.count == (i == 9));
            if (i == 9) {
                auto p = areaLights.entries[0].preset;
                assert(p->blue == 1 && p->x == 1500 && p->z == -940 && p->radius == 100);
            }
        }
    }
    cells[0].area = 6;
    cells[2].area = 5;
    for (int layout = 0; layout < 3; ++layout) {
        stageLayout = layout;
        for (int state = 0; state < 3; ++state) {
            eventState = state;
            tick(updateStage9Area);
            assert(currentArea == (layout == 1 && state == 2 ? 6 : 0));
            assert(transition == currentArea && requested == currentArea - 1);
        }
    }
    missionFlags = 2;
    tick(updateStage9Area);
    expectSlots(1);
}

static void lateEntrances()
{
    for (int stage : {8, 9}) {
        setup(stage, 0);
        auto update = stage == 8 ? updateStage8Area : updateStage9Area;
        player.stagePosition.w = 7;
        cells[0].area = 40;
        tick(update);
        assert(!fades && !missionFlags && requested == 39);
        requested = -2;
        player.rotation.y = stage == 8 ? -1.5f : 3.0f;
        tick(update);
        assert(requested == -2 && areaFadeFrames == 30 && controlLocks);
        assert(stageEventFlags == (stage == 8 ? 1 : 16));
        cells[0].area = 1;
        for (int i = 0; i < 30; ++i)
            tick(update);
        ready = true;
        tick(update);
        assert(!draws && loads == 1 && controllerFlags == 1 && stageEventFlags == 0x200);
        assert(player.cameraMode == RebaseCamera && fades == 1);
        if (stage == 8) {
            assert(!controlLocks && !resets && player.position.w == 7);
            assert(player.position.x == 4627 && player.position.y == -2605.5f && player.position.z == -10004);
        } else {
            assert(controlLocks && resets == 1 && bossEffects == 1 && sky == 3);
            assert(player.position.x == 1510 && player.position.w == 1);
            cells[0].area = 40;
        }
        finished = true;
        tick(update);
        assert(!controlLocks && !missionFlags && fades == 1);
    }
}

static void swapScenes()
{
    const int masks[] = {1, 1, 9, 2, 2};
    for (int layout = 0; layout < 3; ++layout) {
        setup(9, layout);
        missionFlags = 1;
        for (int event = 0; event < 5; ++event) {
            stageEventIndex = event;
            tick(updateStage9Area);
            expectSlots(!layout ? 9 : layout == 1 ? masks[event] : 255);
            assert(!lightUpdates);
        }
    }
    for (int layout : {0, 1}) {
        setup(9, layout);
        stageEventIndex = 2;
        stageEventFlags = layout ? 2 : 8;
        eventRoute[0] = 1;
        updateStageArea = updateStage9Area;
        areaFadeFrames = 1;
        gameFlags = GamePaused;
        tick(updateStageArea);
        assert(areaFadeFrames == 1 && !getStageSwapCount() && controlLocks);
        gameFlags = 0;
        tick(updateStageArea);
        assert(!areaFadeFrames && !getStageSwapCount());
        tick(updateStageArea);
        assert(updateStageArea == updateStage9SwapArea && !stageSlotIndex && getStageSwapCount() == 1);
        assert(!draws && fades == 1 && !frames && fade == ToBlack);
        Actor actors[8] = {};
        ActorType types[8] = {};
        const int ids[] = {23, 55, 56, 64, 71, 72, 23, 23};
        const int slots[] = {0, 1, 2, 3, 4, 5, 30, 31};
        for (int k = 0; k < 8; ++k) {
            types[k].character = ids[k];
            actors[k].type = &types[k];
            stageActors.actors[slots[k]] = &actors[k];
        }
        swapDone = 0;
        tick(updateStageArea);
        assert(stageSlotIndex == 1 && controllerFlags == 1 && gameFlags == 0x1800000);
        for (int k = 0; k < 8; ++k) {
            assert(actors[k].removeRequested == (k < 4 || k == layout + 4 || k == 6));
            stageActors.actors[slots[k]] = 0;
        }
        for (int i = 2; i <= 6; ++i) {
            tick(updateStageArea);
            assert(stageSlotIndex == i && !swapDone && !draws);
        }
        tick(updateStageArea);
        assert(stageSlotIndex == 7 && swapDone && !*swapDone);
        tick(updateStageArea);
        assert(stageSlotIndex == 7 && !(stageEventFlags & 0x100));
        *swapDone = 1;
        gameFlags |= GamePaused;
        tick(updateStageArea);
        assert(stageSlotIndex == 7 && !draws);
        gameFlags &= ~GamePaused;
        tick(updateStageArea);
        assert(stageSlotIndex == 8 && !draws && !gameFlags && (stageEventFlags & 0x100));
        tick(updateStageArea);
        expectSlots(9);
        gameFlags |= GamePaused;
        tick(updateStageArea);
        expectSlots(9);
    }
    setup(9, 0);
    stageEventIndex = 4;
    tick(updateStage9Area);
    assert(!getStageSwapCount());
    eventState = 2;
    tick(updateStage9Area);
    assert(getStageSwapCount() == 1 && !controlLocks);
}

static void stage6Heights()
{
    setup(6, 0);
    struct Band { int area, top, bottom, inside, outside; };
    const Band bands[] = {
        {11, -3318, -3889, 7, 11}, {12, -2700, -3200, 9, 12},
        {13, -3899, -4500, 4, 13}, {40, -5500, -5600, 40, 0}
    };
    for (auto b : bands) {
        cells[0].area = b.area;
        for (int y : {b.top + 1, b.top, b.bottom, b.bottom - 1}) {
            player.position.y = (float)y;
            tick(updateStage6Area);
            assert(currentArea == ((y > b.top || y < b.bottom) ? b.outside : b.inside));
            assert(transition == currentArea && requested == currentArea - 1);
        }
    }
    const int masks[] = {255, 65, 134, 134, 139, 10, 10, 38, 38, 6, 133,
                         133, 20, 113, 34, 193, 129, 1, 97, 99, 193};
    for (int i = 0; i < 21; ++i) {
        cells[2].area = i;
        tick(updateStage6Area);
        assert(lightUpdates == 1 && lightGroups == stage6LightSets[i].count);
        for (int k = 0; k < 8; ++k)
            assert(mode[k] == ((masks[i] & (1 << k)) ? (k % 4 == 3 ? 0x7001 : 0) : -1));
        assert(fixedFlameCounts[0] == (i == 17 ? 25 : 0));
    }
    cells[2].area = 9;
    focus = {6000, -3700, -1800, 1};
    tick(updateStage6Area);
    assert(activeAreaMask == 0x110600);
    for (int layout = 0; layout < 3; ++layout) {
        stageLayout = layout;
        missionFlags = 1;
        for (int event : {0, 1}) {
            stageEventIndex = event;
            tick(updateStage6Area);
            bool extra = (layout == 1 && !event) || (layout == 2 && event);
            assert(!mode[0] && mode[6] == (extra ? 0x7001 : -1) && !lightUpdates);
        }
    }
    const float angles[] = {1.5f, 3, -1.5f, 0};
    const int x[] = {4615, 1268, 4923, 1083};
    for (int i = 0; i < 4; ++i) {
        setup(6, 0);
        cells[0].area = 40 + i;
        player.position.y = -5500;
        player.stagePosition.w = 3;
        player.rotation.y = angles[i];
        missionFlags = 2;
        tick(updateStage6Area);
        assert(!fades && !controlLocks);
        // Only the exact value 2 is excluded.
        missionFlags = 6;
        tick(updateStage6Area);
        assert(areaChangeIndex == i && stageEventFlags == (4 << i) && areaFadeFrames == 30);
        assert(fades == 1 && fade == ToBlack && controlLocks);
        cells[0].area = 0;
        for (int n = 0; n < 30; ++n)
            tick(updateStage6Area);
        ready = true;
        for (int k = 0; k < (i < 2 ? 1 : 4); ++k) {
            tick(updateStage6Area);
            assert(pendingGeometry == &stage6AreaChanges[i].areas[k] && !draws);
        }
        assert(fades == 2 && fade == FromBlack && frames == 30 && !stageEventFlags);
        assert(player.position.x == x[i] && player.position.w == 3 && !resets && !controlLocks);
    }
}

static void stage7Heights()
{
    setup(7, 0);
    const int masks[] = {127, 25, 23, 46, 45, 9, 7, 13, 11, 7, 12, 9,
                         25, 13, 1, 6, 13, 11, 6, 11, 7, 27};
    for (int i = 0; i < 22; ++i) {
        cells[4].area = i;
        player.areaLayer = 4;
        tick(updateStage7Area);
        assert(stage7CurrentArea == i && lightGroups == stage7LightSets[i].count);
        assert(fixedFlameCounts[4] == ((activeAreaMask & 0x50400) ? 7 : 0));
        int n = 0;
        for (int k : {4, 5, 0, 1, 2, 3, 6}) {
            if (masks[i] & (1 << k)) {
                assert(order[n++] == k && mode[k] == (k == 6 ? 0x7001 : k >= 4 ? 1 : 0));
            }
        }
        assert(n == draws);
    }
    player.areaLayer = 4;
    cells[4].area = 4;
    cells[5].area = 7;
    cells[6].area = 16;
    cells[7].area = 13;
    for (int i = 0; i < 4; ++i)
        cells[i].area = 30 + i;
    for (int i = 0; i < 3; ++i) {
        const int y[] = {-1240, -2940, -5500};
        focus.y = (float)y[i];
        tick(updateStage7Area);
        assert(player.areaLayer == i + 5 && currentArea == 31 + i);
        assert(stage7CurrentArea == cells[4 + i].area);
    }
    transition = requested = -1;
    cells[3].area = 100;
    tick(updateStage7Area);
    assert(transition == -1 && requested == 75);
    cells[3].area = 25;
    tick(updateStage7Area);
    assert(transition == 25 && requested == 75);
    struct Trigger { int area, height, flag; };
    const Trigger triggers[] = {
        {70, -650, 0x400}, {74, -1600, 0x4000}, {75, -3750, 0x8000},
        {86, -3750, 0x8000}, {76, -3750, 0x10000}, {85, -3750, 0x10000}
    };
    for (auto t : triggers) {
        cells[3].area = t.area;
        player.position.y = (float)t.height;
        tick(updateStage7Area);
        assert(stageEffectFlags == (unsigned)t.flag);
        tick(updateStage7Area);
        assert(!stageEffectFlags);
        player.position.y += 0.25f;
        tick(updateStage7Area);
        assert(!stageEffectFlags && !(stage7AreaFlags & t.flag));
        player.position.y -= 0.25f;
        tick(updateStage7Area);
        assert(stageEffectFlags == (unsigned)t.flag);
        cells[3].area = 0;
        tick(updateStage7Area);
    }
    for (int area : {71, 72, 73, 77}) {
        cells[3].area = area;
        tick(updateStage7Area);
        assert(stageEffectFlags & (1u << (area - 60)));
    }
}

static void stage7Events()
{
    for (int layout = 0; layout < 3; ++layout) {
        setup(7, layout);
        missionFlags = 1;
        for (int event = 0; event < 5; ++event) {
            stageEventIndex = event;
            tick(updateStage7Area);
            if (layout == 1 && (event == 2 || event == 3)) {
                assert(draws == 2 && !mode[3] && mode[6] == 0x7001);
                assert(activeAreaMask == 0x1000 && fixedFlameCounts[2] == 22);
            } else {
                expectSlots(layout ? 15 : 9);
                assert(!activeAreaMask && !fixedFlameCounts[2]);
            }
        }
    }
    setup(7, 1);
    cells[4].area = 3;
    missionFlags = 2;
    stageEventIndex = 1;
    tick(updateStage7Area);
    assert(activeAreaMask == 0x800);
    stageEventIndex = 3;
    tick(updateStage7Area);
    assert(activeAreaMask == 0x1000 && draws == 2 && !mode[3] && mode[6] == 0x7001);
    missionFlags = 0;
    tick(updateStage7Area);
    assert(activeAreaMask == 0x1c && mode[6] == 0x7001 && draws == 5);
    for (int i = 0; i < 2; ++i) {
        setup(7, 1);
        player.stagePosition.w = 2;
        missionFlags = ReplaceStageAreas;
        areaChangeIndex = i;
        stageEventFlags = 4;
        setPlayerControlLock(1);
        ready = true;
        tick(updateStage7Area);
        assert(!draws && loads == 1 && pendingGeometry == stage7AreaChanges[i].areas);
        assert(!stageEventFlags && !controlLocks && !fades && !resets);
        assert(player.position.x == (i ? 3011 : 2300) && player.position.w == 2);
    }
}

static int sample, picks, bambooTicks, stormLight, flash;
int randomBelow(int limit)
{
    assert(limit == 2);
    ++picks;
    return sample;
}
void updateBamboo() { ++bambooTicks; }
int loadLight(int index, const LightPreset *source)
{
    assert(index == 1 && source->radius == 30000 && source->x == 20397);
    ++stormLight;
    return index + 1;
}
int thunderFlashActive() { return flash; }

static void earlyRooms()
{
    setup(1, 0);
    const int masks[] = {1, 5, 7, 13, 6, 62, 46, 139, 204, 49, 50, 17, 3, 6, 3, 3, 5, 14, 131, 1, 2, 1, 1};
    cells[0].area = 27;
    for (int room = 0; room < 23; ++room) {
        cells[2].area = room;
        tick(updateStage1Area);
        assert(bambooTicks == room + 1 && currentArea == 27 && requested == 2);
        assert(lightUpdates == 1 && lightGroups == 2);
        for (int k = 0; k < 8; ++k) {
            const int passes[] = {0, 0x7000, 0x7000, 0x7001};
            assert(mode[k] == ((masks[room] & (1 << k)) ? passes[k % 4] : -1));
        }
    }
    cells[2].area = 5;
    player.position = {6100, -1770, -17600, 1};
    tick(updateStage1Area);
    assert(draws == 4 && mode[4] == -1);
    ++player.position.y;
    tick(updateStage1Area);
    assert(draws == 5 && !mode[4]);
    missionFlags = 2;
    tick(updateStage1Area);
    assert(activeAreaMask == ~0u && lightGroups == 1 && groups[0] == &stage1LightGroups[2]);
    expectSlots(1);
    missionFlags = 1;
    tick(updateStage1Area);
    expectSlots(7);
    assert(!lightUpdates && bambooTicks == 26);

    setup(2, 0);
    const int draw[] = {255, 195, 199, 78, 44, 195, 195, 181, 12, 185, 185, 78,
                        13, 169, 70, 70, 180, 28, 11, 233, 12, 1, 1, 1};
    cells[0].area = 3;
    cells[2].area = 4;
    for (int layer : {0, 1}) {
        player.areaLayer = layer;
        for (int room = 0; room < 24; ++room) {
            cells[layer ? 1 : 3].area = room;
            tick(updateStage2Area);
            assert(stageView == layer && currentArea == (layer ? 3 : 4));
            assert(requested == currentArea - 1 && lightGroups == stage2LightSets[room].count);
            assert(fixedFlameCounts[0] == ((activeAreaMask & 0x40200) ? 0 : 17));
            assert(fixedFlameCounts[1] == ((activeAreaMask & 0x40200) ? 6 : 0));
            assert(!fixedFlameCounts[2]);
            for (int k = 0; k < 8; ++k) {
                const int passes[] = {0, 0x7000, 0, 0x7001};
                assert(mode[k] == ((draw[room] & (1 << k)) ? passes[k % 4] : -1));
            }
        }
    }
    missionFlags = 1;
    tick(updateStage2Area);
    expectSlots(0xc3);
    stageEventIndex = 1;
    tick(updateStage2Area);
    expectSlots(0x4e);
}

static void earlyTransitions()
{
    for (int choice : {0, 1}) {
        for (int stage : {1, 2}) {
            setup(stage, stage == 1 ? 0 : 1);
            gameFlags = Timing50Hz;
            auto update = stage == 1 ? updateStage1Area : updateStage2Area;
            player.areaLayer = 1;
            cells[0].area = 41;
            cells[1].area = 12;
            player.rotation.y = -1.5f;
            player.stagePosition.w = 9;
            tick(update);
            assert(frames == (stage == 1 ? 30 : 25) && controlLocks && fade == ToBlack);
            for (int j = frames; j; --j)
                tick(update);
            Actor enemies[3] = {};
            for (int i = 0; i < 3; ++i) {
                enemies[i].alertState = i == 1 ? 4 : 8;
                stageActors.nearbyEnemies[0][i] = &enemies[i];
            }
            if (choice)
                stageActors.nearbyEnemies[0][0] = 0;
            sample = choice;
            picks = stormLight = 0;
            ready = true;
            for (int j = 0; j < (stage == 1 ? 1 : 3); ++j)
                tick(update);
            assert(!controlLocks && controllerFlags == 1 && !draws);
            assert(picks == (choice ? 1 : 2) && !enemies[1].position.x);
            assert(enemies[0].position.x == (choice ? 0 : stage == 1 ? 22823 : 5606));
            auto &last = enemies[2];
            if (stage == 1) {
                assert(last.position.x == (choice ? 21705 : 22128));
                assert(stageEventFlags == 0x20 && player.position.x == 23726 && player.position.w == 9);
            } else {
                assert(last.position.x == (choice ? 5453 : 5987));
                assert(last.lighting.rotation.y == (choice ? 0.605341f : 1.271608f));
                assert(stormLight == 1 && sky == 1 && stageEventFlags == 0x100);
                assert(updateStageArea == updateStage2Storm);
                flash = choice;
                tick(updateStageArea);
                assert(draws == 2 && order[0] == choice + 1 && !order[1]);
                assert(lightGroups == 1 && groups[0] == &stage2LightGroups[11]);
                assert(fixedFlameCounts[2] == 8 && !fixedFlameCounts[0] && !fixedFlameCounts[1]);
                missionFlags = 1;
                tick(updateStageArea);
                assert(!lightUpdates && activeAreaMask == 0x1000);
            }
            assert(last.previousPosition.x == last.position.x && last.lighting.position.x == last.position.x);
            assert(last.position.w == 1 && last.stagePosition.w == 1);
            for (auto &a : stageActors.nearbyEnemies[0])
                a = 0;
        }
    }
    for (int index : {1, 2}) {
        setup(2, 0);
        cells[2].area = 41;
        player.rotation.y = -1.5f;
        tick(updateStage2Area);
        assert(!fades);
        stageEventIndex = 2;
        tick(updateStage2Area);
        assert(fades == 1 && areaFadeFrames == 30);
        areaFadeFrames = 0;
        areaChangeIndex = index;
        ready = true;
        for (int i = 0; i < 4; ++i)
            tick(updateStage2Area);
        assert(loads == 4 && resets == 1 && frames == 30 && fade == FromBlack);
        assert(stageEventFlags == 16 && player.position.x == (index == 1 ? 1435 : 3477));
    }
}

static signed char *heightDone;
static HeightMap alternate;
HeightMap *heightMaps[8];

int readResource(const char *path, void *buffer, int offset, int size, signed char *done)
{
    assert(!heightDone && !alternateHeightMap && path == heightMapPaths[0] && buffer == &alternate);
    auto h = stage0HeightChanges[areaChangeIndex].replacements;
    assert(offset == h->offset && size == h->bytes);
    heightDone = done;
    return 1;
}

static void firstStageLights()
{
    setup(0, 0);
    for (int mesh : {0, 1, 2, 4}) {
        loadedAreas[0] = AreaReady | mesh;
        tick(updateStage0Area);
        assert(activeAreaMask == (1u << mesh) && draws == (mesh == 2 ? 3 : 2));
        assert(mode[0] == 0 && mode[1] == 0x7001 && lightUpdates == 1);
        if (mesh <= 1) {
            assert(areaLights.count == 19 && !lightGroups);
            auto first = areaLights.entries[0].preset;
            assert(first->x == (mesh ? 7218 : 1709));
            for (int i = 0; i < 19; ++i) {
                auto p = areaLights.entries[i].preset;
                assert(p == &first[i] && p->enabled);
                if (mesh && i >= 4)
                    assert(p == &stage16LightGroup.presets[i - 4]);
            }
        } else {
            assert(lightGroups == 1 && groups[0] == &stage0LightGroups[0]);
        }
    }
    missionFlags = 1;
    for (int layout = 0; layout < 3; ++layout) {
        stageLayout = layout;
        for (int event : {-1, 0, 1}) {
            stageEventIndex = event;
            tick(updateStage0Area);
            assert(!lightUpdates && stageViewMode == (layout && !event));
            assert(mode[2] == ((layout == 1 && event < 1) || (layout == 2 && !event) ? 0 : -1));
        }
    }
}

static void firstStageExits()
{
    const int flags[] = {0x1000, 0x200, 0x400, 0x800, 0x10, 0x20, 0x40, 0x80};
    const int change[] = {2, 3, 3, 2, 0, 1, 2, 1};
    const int arrival[] = {7, 4, 5, 6, 1, 0, 2, 3};
    const float facing[] = {0, 0, 0, 3, 0, 0, -1.5f, 1.5f};
    Vec4 query = {0, 1, 0, 1};
    heightMaps[3] = &alternate;
    for (int k = 0; k < 8; ++k) {
        setup(0, 0);
        heightDone = 0;
        alternateHeightMap = heightMaps[3];
        gameFlags = k & 1 ? Timing50Hz : 0;
        cells[0].area = 36 + k;
        player.rotation.y = facing[k];
        if (k < 2) {
            tick(updateStage0Area);
            assert(!fades);
            player.stateFlags = 0x20000000;
        }
        tick(updateStage0Area);
        assert(fades == 1 && fade == ToBlack && frames == (k & 1 ? 25 : 30));
        assert(areaChangeIndex == change[k] && stageEventFlags == flags[k]);
        cells[0].area = 0;
        for (int i = frames; i; --i)
            tick(updateStage0Area);
        tick(updateStage0Area);
        assert(loads == 1 && !draws && !heightDone && stage0HeightMap(&query) == &alternate);
        ready = true;
        tick(updateStage0Area);
        assert(!draws && !heightDone && !stage0HeightMap(&query));
        assert(pendingGeometry == stage0AreaChanges[change[k]].areas);
        tick(updateStage0Area);
        assert(heightDone && !*heightDone && !stage0HeightMap(&query));
        tick(updateStage0Area);
        assert(!draws && fades == 1 && !stage0HeightMap(&query));
        *heightDone = 1;
        tick(updateStage0Area);
        assert(stage0HeightMap(&query) == &alternate && fades == 2 && fade == FromBlack && !resets);
        const auto &p = stage0Arrivals[arrival[k]];
        assert(player.position.x == p.x && player.position.y == p.y && player.position.z == p.z);
        assert(player.lighting.rotation.y == wrapAngle(p.w) && !stageEventFlags);
        finished = true;
        tick(updateStage0Area);
        assert(!missionFlags && !timerFlags && !controlLocks && draws);
    }
    setup(0, 2);
    updateStageArea = updateStage0Area;
    stageEventIndex = 4;
    eventState = 2;
    tick(updateStageArea);
    assert(updateStageArea == updateStage0Alternate && !stageSlotIndex && !draws);
    tick(updateStageArea);
    assert(stageSlotIndex == 1 && !stopStageRain && pendingGeometry == stage0AlternateAreaChanges->areas);
    ready = true;
    tick(updateStageArea);
    assert(stageSlotIndex == 2 && stopStageRain && stageEventFlags == 0x100);
    assert(stageViewMode == 1 && !stageView && draws == 1 && !mode[0]);
    tick(updateStageArea);
    assert(draws == 1 && !mode[0] && loads == 2);
}

AreaSlot areaSlots[8];
AreaBinding areaBindingBuffers[8][32];
static int actions, animations;

void setActorAction(Actor *actor, int action)
{
    assert(actor == &player && !action);
    ++actions;
}

void playActorAnimation(Actor *actor, int animation, int blend)
{
    assert(actor == &player && !animation && !blend);
    ++animations;
}

static void stage3Views()
{
    setup(3, 0);
    const int meshes[] = {63, 2, 2, 2, 6, 6, 12, 4, 4, 14, 10, 10, 14, 6,
                          6, 6, 14, 12, 8, 8, 55, 55, 59, 55, 63, 62, 62, 62};
    const int passes[] = {0, 0x7000, 0x7000, 0x7001, 0, 0x7000};
    for (int room = 0; room < 28; ++room) {
        cells[2].area = room;
        focus.y = room == 24 ? -1471 : 0;
        tick(updateStage3Area);
        assert(lightUpdates == 1 && lightGroups == stage3LightSets[room].count);
        for (int k = 0; k < 6; ++k)
            assert(mode[k] == (meshes[room] & (1 << k) ? passes[k] : -1));
    }
    cells[2].area = 16;
    focus.y = -1100;
    tick(updateStage3Area);
    assert(mode[1] == -1);
    cells[2].area = 24;
    focus.y = -1470;
    for (int i = 0; i < 3; ++i) {
        player.position = {i ? 6000.0f : 5300.0f, -1400, i == 2 ? -5199.0f : -3600.0f, 1};
        tick(updateStage3Area);
        assert(cameraZone == i && stageView && mode[0] == -1);
        player.position.x = 5800;
        tick(updateStage3Area);
        assert(cameraZone == i && stageView);
        player.position.y -= 1;
        tick(updateStage3Area);
        assert(!cameraZone && !stageView);
    }
    for (int room : {21, 25}) {
        cells[2].area = room;
        player.position.y = room == 21 ? -1000 : -880;
        tick(updateStage3Area);
        assert(!stageView);
        ++player.position.y;
        tick(updateStage3Area);
        assert(stageView);
    }
    focus.x = 10500;
    cells[1].area = 82;
    cells[3].area = 23;
    for (int layout = 0; layout < 3; ++layout) {
        stageLayout = layout;
        for (int event = 0; event < 3; ++event) {
            stageEventIndex = event;
            tick(updateStage3Area);
            assert(currentArea == ((layout < 2 && event == layout + 1) ? 51 : 82));
            assert(transition == currentArea && requested == currentArea - 1);
        }
    }
    suspended = 1;
    tick(updateStage3Area);
    assert(draws == 4 && !mode[0] && mode[1] == 0x7000 && mode[3] == 0x7001 && !mode[4]);
    assert(activeAreaMask == 0x6300000);
    suspended = 0;
    const int eventMasks[3][4] = {{35, 14, 10, 10}, {9, 10, 14}, {2, 10}};
    const int hidden[] = {1, 2, 0};
    missionFlags = 1;
    for (int layout = 0; layout < 3; ++layout) {
        stageLayout = layout;
        for (int event = 0; event < 4 - layout; ++event) {
            stageEventIndex = event;
            tick(updateStage3Area);
            assert(!lightUpdates && activeAreaMask == (event == hidden[layout] ? 0 : 0x400));
            for (int k = 0; k < 6; ++k)
                assert(mode[k] == ((eventMasks[layout][event] & (1 << k)) ? (k == 3 ? 1 : passes[k]) : -1));
        }
    }
}

static void stage3Exits()
{
    const int area[] = {40, 41, 42, 43, 44, 45, 46, 47, 38, 39};
    const int arrivalX[] = {16145, 17232, 17130, 15578, 8800, 10075, 9934, 8462, 5223, 4447};
    const float facing[] = {3, 1.5f, 0, 0, 0, -1.5f, 0, 0, 0, 0};
    for (int k = 0; k < 10; ++k) {
        setup(3, k % 3);
        actions = animations = 0;
        for (int i = 0; i < 8; ++i) {
            areaSlots[i].bindings = areaBindingBuffers[i];
            for (int j = 0; j < 32; ++j)
                areaSlots[i].bindings[j].value = i * 32 + j;
        }
        stageEventFlags = 3;
        gameFlags = k % 2 ? Timing50Hz : 0;
        player.rotation.y = facing[k];
        cells[0].area = area[k];
        if (k == 2 || k == 3 || k >= 8) {
            tick(updateStage3Area);
            assert(!fades);
            player.stateFlags = 0x20000000;
        } else if (k < 6) {
            player.position.y = k == 0 ? -1101 : k == 1 ? -1051 : -501;
            tick(updateStage3Area);
            assert(!fades);
            ++player.position.y;
        }
        tick(updateStage3Area);
        assert(fades == 1 && frames == 30 && controlLocks && stageEventFlags == (3 | (16 << k)));
        assert(areaChangeIndex == (k < 4 ? 0 : k < 9 ? 1 : 2));
        cells[0].area = 0;
        for (int i = 0; i < 30; ++i)
            tick(updateStage3Area);
        tick(updateStage3Area);
        int n = k < 4 ? 4 : 3;
        assert(!loads && !draws && (missionFlags & ReplaceStageHeights));
        for (int i = 0; i < 8; ++i) {
            assert(loadedAreas[i] == EmptyArea);
            for (int j = 0; j < 32; ++j)
                assert(areaSlots[i].bindings[j].value == (i < n ? j : i * 32 + j));
        }
        ready = true;
        for (int i = 0; i < n; ++i)
            tick(updateStage3Area);
        assert(loads == n && !draws && stageEventFlags == 3 && missionFlags == 0x9000);
        assert(fades == 2 && frames == (k % 2 ? 25 : 30) && fade == FromBlack);
        assert((int)player.position.x == arrivalX[k] && player.position.w == 1);
        assert(resets == (k < 2 || k == 4 || k == 5));
        assert(actions == (k == 1) && animations == actions);
        finished = true;
        tick(updateStage3Area);
        assert(!controlLocks && !missionFlags);
    }
}

int main()
{
    mission = &session;
    session.player = &player;
    tower();
    rooms();
    stage26();
    bonusRegions();
    bonusTransitions();
    boxQueries();
    gardens();
    lateRooms();
    lateEntrances();
    swapScenes();
    stage6Heights();
    stage7Heights();
    stage7Events();
    earlyRooms();
    earlyTransitions();
    firstStageLights();
    firstStageExits();
    stage3Views();
    stage3Exits();
}
