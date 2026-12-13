#include "body_list.h"
#include "camera_data.h"
#include "cut_effects.h"
#include "effect_queue.h"
#include "fixed_flames.h"
#include "flame_effects.h"
#include "game_state.h"
#include "mission_event.h"
#include "packet_api.h"
#include "player_camera.h"
#include "projection.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_moon.h"
#include "stage_props.h"
#include "view.h"
#include <cassert>
#include <initializer_list>

unsigned short stageLayout, stageView, cameraZone, gameMode;
short eventCut, eventFrame, currentStage;
int stageActive, moonDraws;
Mission *mission;
unsigned missionFlags, activeAreaMask;
ProjectionSettings viewports[3];
int events;
static int bosses, sprites;
static Vec4 moonCenter;
static float moonExtent;
static unsigned moonColor;

unsigned short getGameMode() { return gameMode; }
void startEvents() { ++events; }
void createStage2Boss() { ++bosses; }
void createStage2Doors() {}
void createStage2Props() {}
void createStage8Fence() {}
void createStage26Grass() {}
void createStage26River() {}
void createStage29Lamps() {}
void createHangingProps() {}

#define CUT(n) void updateStage##n##Cuts(void *task) { trackCutTime(task); }
CUT(0) CUT(1) CUT(3) CUT(4) CUT(5) CUT(6) CUT(7) CUT(8) CUT(9) CUT(16) CUT(26) CUT(30)
#undef CUT

void setBillboard(const Vec4 *position, const TexturedPoint *v)
{
    assert(v[0].x == -v[3].y && v[0].color == v[3].color);
    if (position->x == -3600) {
        assert(position->y == -4200 && position->z == 3000 && position->w == 1);
        assert(v[0].x == -200 && v[3].color == 0xff808080);
    }
    moonCenter = *position;
    moonColor = v[0].color;
    moonExtent = v[3].y;
    ++moonDraws;
}

PacketCursor *packetCursor;
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
unsigned splitPacketCalls;
bool kimDustPass;
PacketCursor *passPacket(PacketCursor *p, unsigned n)
{
    assert(kimDustPass ? n == 2 : n <= 1);
    splitPacketCalls += n;
    return p;
}
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
bool ofudaPass;
unsigned ofudaTextures;
PacketCursor *setPacketTexture(PacketCursor *p, int texture)
{
    assert(texture == (ofudaPass ? 6 : 25));
    if (ofudaPass)
        ++ofudaTextures;
    return p;
}
PacketCursor *setPacketBlend(PacketCursor *p, unsigned alpha) { assert(alpha == 68); return p; }
bool smokePass;
unsigned smokeStatePairs;
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b)
{
    assert(a == 1 && b == unsigned(smokePass));
    if (smokePass)
        ++smokeStatePairs;
    return p;
}
PacketCursor *packetState(PacketCursor *p, unsigned n) { assert(!n); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *v)
{
    assert(v->flags == 0x158 && v->rgba == 0xff808080 && v->uv[1].v == 0x7f0);
    // projectOutside writes an integer 1 where the caller reads a float.
    assert(v->corners[0].w > 0 && v->corners[0].w < 1e-36f);
    assert(v->corners[0].x == v->corners[1].x && v->corners[0].y == v->corners[1].y);
    ++sprites;
    return p;
}

static void endTasks()
{
    stageSignals = EndStage;
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2 && !actorBodyCount);
    stageSignals = 0;
}

static void moons()
{
    static Actor actor;
    static Mission state;
    mission = &state;
    state.player = &actor;
    primaryCamera->eye = {0, 0, 0, 1};
    primaryView.view = identity;
    viewports[0].scaleX = viewports[0].scaleY = 1;
    viewports[0].nearPlane = 1;
    viewports[0].farPlane = 2;
    viewports[0].maxDepth = 1;
    selectClipBounds(0);
    Vec4 offset = {8, 10, 16, 1};
    createAreaMoon(&offset, 25, 2);
    activeAreaMask = 1;
    runTasks(0);
    assert(!sprites);
    activeAreaMask = 2;
    runTasks(1);
    assert(sprites == 1);
    endTasks();

    Moon moon = {};
    moonDraws = 0;
    actor.position.x = 10500;
    updateStage3Moon(&moon);
    assert(!moonActive && !moonDraws);
    actor.position.x = 10499;
    setGameplaySuspension(1);
    updateStage3Moon(&moon);
    assert(!moonActive && !moonDraws);
    setGameplaySuspension(0);
    gameMode = InMission;
    updateStage3Moon(&moon);
    assert(moonActive && moonExtent == 237 && moonCenter.x == -4000);
    gameMode = InCutscene;
    stageEventIndex = eventCut = 0;
    updateStage3Moon(&moon);
    assert(moonDraws == 2 && moonExtent == 1600 && moonCenter.x == 7746.7681f);
    eventCut = 1;
    updateStage3Moon(&moon);
    assert(moonExtent == 237 && moonColor == 0xff808080);
    moonActive = 0;
}

static int placings()
{
    bool seen[13] = {};
    int total = 0;
    for (Task *task = taskHead->next; task->next; task = task->next) {
        if (task->update != updateCandles && task->update != updateTorches && task->update != updateLanterns)
            continue;
        FlameTask *batch = (FlameTask *)task;
        for (int slot = 0; slot < 13; ++slot) {
            if (batch->count != fixedFlameCounts + slot)
                continue;
            assert(!seen[slot] && batch->capacity == *batch->count);
            seen[slot] = true;
            for (int j = 0; j < batch->capacity; ++j)
                assert(batch->positions[j].w == 1);
            total += batch->capacity;
        }
    }
    return total;
}

static void visibility()
{
    stageLayout = 0;
    placeStage3Flames();
    assert(placings() == 14);
    activeAreaMask = 0x400;
    missionFlags = 1;
    stageEventIndex = 0;
    updateStage3Flames();
    assert(!fixedFlameCounts[0] && !fixedFlameCounts[1] && fixedFlameCounts[2] == 6 && fixedFlameCounts[3]);
    ++stageEventIndex;
    updateStage3Flames();
    assert(!fixedFlameCounts[3]);
    endTasks();
    missionFlags = 0;

    placeStage5Flames();
    assert(placings() == 339);
    auto torch = (TorchTask *)taskHead->next;
    assert(torch->count == fixedFlameCounts + 12 && torch->capacity == 3);
    for (unsigned bit = 0; bit < 32; ++bit) {
        static const unsigned masks[] = {16, 0x20000, 12, 16, 0xe0, 0x600, 0x800, 0x3800,
                                         0x4000, 0x18000, 16, 0x20000, 2};
        static const int counts[] = {86, 82, 34, 7, 15, 13, 9, 22, 32, 13, 2, 21, 3};
        activeAreaMask = 1u << bit;
        updateStage5Flames();
        for (int n = 0; n < 13; ++n)
            assert(fixedFlameCounts[n] == ((activeAreaMask & masks[n]) ? counts[n] : 0));
    }
    for (unsigned mask : {0, 2, 0, 2}) {
        activeAreaMask = mask;
        updateStage5Flames();
        auto before = torch->smoke->life[0];
        resetEffectQueue();
        runTasks(0);
        assert((torch->smoke->life[0] != before) == !!mask);
    }
    endTasks();

    placeStage6Flames();
    assert(placings() == 86);
    activeAreaMask = 0x20000;
    updateStage6Flames();
    assert(fixedFlameCounts[0] == 25 && flameContacts.count == 1 && flameContacts.positions[0].y == -4893);
    activeAreaMask = 0;
    updateStage6Flames();
    assert(!fixedFlameCounts[0] && flameContacts.count == 1);
    endTasks();
    placeStage7Flames();
    assert(placings() == 75);
    endTasks();
}

static void starts()
{
    for (auto scene : {2, 8, 9, 17, 18, 26, 29, 30}) {
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            currentStage = scene;
            stageActive = events = bosses = 0;
            controlLocks = 0;
            stageEventIndex = 2;
            eventCut = 3;
            eventFrame = 17;
            assert(startStageScene(scene) == 1);
            assert(events == (scene != 18 && !((scene == 8 || scene == 9) && stageLayout == 2)));
            assert(bosses == (scene == 2 && !stageLayout));
            int n = placings();
            switch (scene) {
            case 2: assert(n == 31 && stageMeshReserve == 0x200000); break;
            case 8:
                assert(n == 52);
                activeAreaMask = 0x102;
                updateStage8Flames();
                assert(fixedFlameCounts[0] == 14 && !fixedFlameCounts[4]);
                break;
            case 9:
                assert(n == 53);
                activeAreaMask = 0x100;
                updateStage9Flames();
                assert(!fixedFlameCounts[0] && fixedFlameCounts[4] == 5);
                break;
            case 17: assert(n == 24 && actorBodyCount == 1); break;
            case 18: assert(stageActive && taskCount == 2); break;
            case 26: assert(!n && stageView == 2 && (controlLocks & 32)); break;
            case 29:
                assert(n == 24);
                for (activeAreaMask = 0; activeAreaMask <= 2; ++activeAreaMask) {
                    updateStage29Flames();
                    assert(fixedFlameCounts[0] == (activeAreaMask ? 0 : 17));
                    assert(fixedFlameCounts[1] == (activeAreaMask == 1 ? 7 : 0));
                }
                break;
            case 30:
                assert(n == 29);
                activeAreaMask = 0;
                updateStage30Flames();
                assert(fixedFlameCounts[2] == 1);
            }
            if (scene == 2 || scene == 29) {
                auto effect = (CutEffects *)taskHead->next;
                assert(effect->update == trackCutTime && effect->event == 2 && effect->cut == 3 && effect->frame == 17);
                missionFlags = 1;
                ++eventFrame;
                resetEffectQueue();
                runTasks(0);
                assert(effect->frame == 18);
                missionFlags = 0;
                if (scene == 29)
                    assert(moonActive && moonCenter.x == -10000 && moonExtent == 1000);
            }
            if (scene == 30) {
                resetEffectQueue();
                runTasks(1);
                assert(moonActive && moonCenter.x == -1693 && moonExtent == 1600);
            }
            endTasks();
        }
    }
}

void checkScenery();

void checkStageEffects()
{
    stageSignals = 0;
    initBodyLists();
    moons();
    visibility();
    starts();
    checkScenery();
    releaseBodyLists();
}
