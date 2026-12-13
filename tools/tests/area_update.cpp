// Single-cell maps isolate the area callback from the geometry of the
// disc maps. Keep the transition, camera selection and light tables live.
#include "area_lights.h"
#include "camera_control.h"
#include "camera_data.h"
#include "continue.h"
#include "environment.h"
#include "fixed_flames.h"
#include "mission_event.h"
#include "player_camera.h"
#include "results.h"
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
short currentStage, eventCut;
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
static MapCell cells[3];
static int mode[8], draws, fades, frames, resets, sky, environment, setups;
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
    ++draws;
    return 1;
}

void setEnvironment(int id) { environment = id; ++setups; }
void selectSky(int index) { sky = index; }
void startFade(int count, FadeMode value) { ++fades; frames = count; fade = value; }
int fadeComplete() { return finished; }
short actorPauses() { return 0; }
short gameplaySuspended() { return 0; }
int carriedCount(int, Loadout *) { assert(false); return 0; }
int waitForAreaLoads() { return 1; }
int loadAreaGeometry() { ++loads; return ready; }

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
    missionFlags = timerFlags = gameFlags = stageEventFlags = 0;
    stageActors.playerLockFlags = controlLocks = 0;
    areaFadeFrames = areaChangeIndex = 0;
    sky = environment = setups = fades = resets = loads = 0;
    finished = ready = false;
    player = {};
    player.health = 100;
    focus = {10, 0, -10, 1};
    for (int i = 0; i < 3; ++i) {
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

int main()
{
    mission = &session;
    session.player = &player;
    tower();
    rooms();
    stage26();
    bonusRegions();
    bonusTransitions();
}
