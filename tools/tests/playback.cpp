#include "area_loading.h"
#include "audio.h"
#include "controller.h"
#include "debug_text.h"
#include "fade.h"
#include "input.h"
#include "mission_event.h"
#include "model.h"
#include "packet_api.h"
#include "screen.h"
#include "settings.h"
#include "stage.h"
#include "stage_props.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>

unsigned short releaseLanguage, controllerFlags;
unsigned releasedButtons[2], heldButtons[2];
PacketCursor *packetCursor;
static int blackouts, decoded, stopped, ambient, sceneBank, variant, swaps, healed, closed;
static bool areasReady, audioReady;

void idleTask(void *) {}
void clearAreaLights() {}
void processEventCommands(void *task)
{
    EventManager *m = (EventManager *)task;
    assert(m->commands && m->duration > 0);
    ++decoded;
}
int moveEventCamera(void *) { return 0; }
void loadEventLights(EventManager *) {}
void updateEventChoice(EventManager *) {}
void drawEventImage() {}
int setTextMode(unsigned short) { return 1; }
int drawColoredText(int, int, const char *, int, unsigned) { return 1; }
int drawWideText(int, int, const unsigned short *, int) { return 1; }
int waitForAreaLoads() { return areasReady; }
int stageSoundsReady() { return audioReady; }
int sceneSoundsReady() { return audioReady; }
int playChannelEffect(unsigned short, unsigned char, unsigned short, unsigned short) { return 1; }
int loopChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(channel == 23 && left == MaxVolume && right == MaxVolume);
    ambient = id;
    return 1;
}
int stopEffect(unsigned short id) { assert(ambient == id); ambient = 0; return 1; }
int stopChannel(unsigned char channel) { assert(channel == stopped % 24 + 1); ++stopped; return 1; }
void loadSceneSounds(int cut, int stage, int layout)
{
    assert(currentStage == stage && stageLayout == layout);
    sceneBank = cut;
}
void closeSceneSounds() { ++closed; }
void loadStageVariant(int stage, int layout, int bank)
{
    assert(currentStage == stage && stageLayout == layout);
    variant = bank;
}
void swapModelResources(int a, int b) { assert(a == 2 && b == 3); ++swaps; }
void restoreHealth(unsigned short player) { assert(!player); ++healed; }

PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b) { assert(a == 1 && b == 1); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned state) { assert(!state); return p; }
void prepareSolid(SolidPacket *, int count) { assert(count == 4); }
PacketCursor *submitSolidQuad(PacketCursor *p, const SolidPacket *quad)
{
    assert(quad->color.rgba == 0xff000000 && !quad->flags);
    assert(quad->position[0].x == 0x6c00 && quad->position[3].y == 0x8780);
    ++blackouts;
    return p;
}

static void checkCuts(const unsigned *scene, unsigned bytes)
{
    unsigned count = scene[5];
    assert(count && 32 + count * 8 <= bytes);
    int tracks = 0;
    for (unsigned i = 0; i < count; ++i) {
        unsigned start = 32 + scene[8 + i * 2];
        unsigned end = i + 1 < count ? 32 + scene[10 + i * 2] : bytes;
        unsigned duration = scene[9 + i * 2];
        assert(start + 64 <= end && end <= bytes && duration && duration <= 32767);
        const unsigned *record = scene + start / 4;
        assert(*record == 64);
        for (int j = 0; j < 16; ++j) {
            unsigned char *track = 0;
            assert(eventCutTrack(&track, i, j) == int(duration));
            assert(record[j] >= 64 && record[j] < end - start);
            assert(track == eventScene + start + record[j]);
            ++tracks;
        }
    }
    assert(tracks == int(count * 16));
}

// Execute the driver's skip paths with the disc's real cut directory.
// Commands and renderer calls are boundaries in this test.
static void checkSkip()
{
    EventManager m = {};
    missionFlags = gameFlags = 0;
    heldButtons[0] = releasedButtons[0] = 0;
    stageEventIndex = 0;
    sceneFlags = eventScene[28];
    gameMode = InCutscene;
    playEvent(&m);
    assert(m.phase == 1 && m.cuts == m.lastCut + 1 && m.focalLength == 800.0f);
    assert(m.cut == 0 && m.duration > 1 && eventCutCount == m.cuts);
    heldButtons[0] = Start;
    playEvent(&m);
    if (m.branching) {
        assert(m.phase == 1 && m.cut == (m.skipCut ? m.skipCut : m.lastCut));
        heldButtons[0] = 0;
        releasedButtons[0] = Start;
        playEvent(&m);
        releasedButtons[0] = 0;
        heldButtons[0] = Start;
        playEvent(&m);
        if (m.phase == 1) {
            assert(m.cut == m.lastCut);
            heldButtons[0] = 0;
            m.elapsed = m.duration - 1;
            playEvent(&m);
        }
    } else {
        assert(eventCut == m.lastCut);
    }
    assert(m.phase == 2);
    playEvent(&m);
    assert(stageEventIndex == 1 && m.update == finishEvent && !m.phase);
    heldButtons[0] = 0;
}

void checkSceneFiles()
{
    unsigned bytes;
    int files = 0, cuts = 0, branches = 0;
    while (fread(&bytes, 4, 1, stdin) == 1) {
        assert(bytes >= 64 && !(bytes % 4) && bytes <= 32 * 1024 * 1024);
        std::vector<unsigned> data(bytes / 4);
        eventScene = (unsigned char *)data.data();
        assert(fread(eventScene, 1, bytes, stdin) == bytes);
        assert(memcmp(eventScene, "EVDv", 4) == 0);
        checkCuts(data.data(), bytes);
        checkSkip();
        ++files;
        cuts += data[5];
        branches += eventScene[24] != 0;
        eventScene = 0;
    }
    assert(feof(stdin) && files == 356 && cuts == 3768 && branches == 16);
}

static void checkClock(bool slow)
{
    unsigned scene[64] = {};
    eventScene = (unsigned char *)scene;
    scene[5] = 2;
    scene[6] = 0x01010000;
    scene[8] = 16;
    scene[9] = 12;
    scene[10] = 96;
    scene[11] = 2;
    scene[12] = scene[32] = 64;
    unsigned char *missing = eventScene;
    assert(eventCutTrack(&missing, 0, 1) == 12 && !missing);
    EventManager m = {};
    gameFlags = slow ? Timing50Hz : 0;
    missionFlags = 0;
    gameMode = InCutscene;
    eventCut = 0;
    playEvent(&m);
    for (int tick = 1; tick < (slow ? 10 : 12); ++tick) {
        playEvent(&m);
        assert(!m.cut && m.frame == tick + (slow ? tick / 5 : 0));
    }
    playEvent(&m);
    assert(m.cut == 1 && !m.frame && m.duration == 2);
    playEvent(&m);
    playEvent(&m);
    assert(m.phase == 2 && (missionFlags & 0x10));
    eventScene = 0;
}

void checkPlayback()
{
    stageSignals = 0;
    checkClock(false);
    checkClock(true);
    EventManager m = {};
    currentStage = 9;
    stageLayout = 0;
    eventRoute[0] = 0;
    stageEventIndex = 4;
    controllerFlags = 1;
    sceneFlags = eventFlags = 0;
    beginEvent(&m);
    assert(m.phase == 1 && !m.update);
    areasReady = true;
    beginEvent(&m);
    assert(!m.phase && m.update == prepareEvent);
    m.update(&m);
    assert(m.phase == 1 && sceneBank == 6 && ambienceDepth == -1);
    audioReady = true;
    m.update(&m);
    assert(!m.phase && m.update == playEvent && m.alternate == idleTask && !controllerFlags);

    currentStage = 4;
    previousEventMode = 2;
    stageEventIndex = 2;
    stageEventCount = 3;
    playerActors[0]->statusFlags = 1;
    areaLoadActive = 1;
    finishEvent(&m);
    assert(m.phase == 3 && stopped == 24);
    finishEvent(&m);
    assert(m.phase == 3);
    areaLoadActive = 0;
    audioReady = false;
    finishEvent(&m);
    assert(m.phase == 4 && variant == 1);
    finishEvent(&m);
    assert(m.phase == 4 && !swaps);
    audioReady = true;
    finishEvent(&m);
    assert(swaps == 1 && healed == 1 && !playerActors[0]->statusFlags);
    assert(!ambienceDepth && closed == 1 && gameMode == InMission && m.update == loadEvent);

    for (int stage : {0, 16, 26}) {
        currentStage = stage;
        startStageAmbience();
        assert(ambient == (stage == 26 ? 3470 : 3064));
        stopStageAmbience();
        assert(!ambient && !ambienceDepth);
    }
    assert(blackouts && decoded);
}
