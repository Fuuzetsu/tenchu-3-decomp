#include "area_loading.h"
#include "fade.h"
#include "model_frame.h"
#include "resource.h"
#include "screen.h"
#include "stage.h"
#include "stage_maps.h"
#include "stage_transition.h"
#include "test_vectors.h"
#include <cassert>
#include <cstdio>
#include <cstring>

short currentStage;
unsigned short stageLayout;
unsigned gameFlags, displayFlags;
void *graphicsDevice;
Matrix4 identity;
static Mission session;
Mission *mission = &session;
static Actor player;
static int opens, reads, checkpoints;
int fades, fadeFrames;
FadeMode lastFade;
static bool disc, opening, rejected;
static signed char *waiting;

StageMesh::StageMesh() {}
StageMesh::~StageMesh() {}
void StageMesh::setName(const char *filename) { strcpy(name, filename); }
int StageMesh::close() { assert(!opening); loaded = 0; return 1; }

int StageMesh::open(void *, const char *filename)
{
    assert(this == &areaMeshes[pendingGeometry->slot] && !loaded);
    assert(filename && *filename && filename == areaMeshNames[currentStage][pendingGeometry->mesh]);
    if (!opening) {
        opening = true;
        return 0;
    }
    opening = false;
    ++opens;
    loaded = 1;
    return 1;
}

void startFade(int frames, FadeMode mode)
{
    fadeFrames = frames;
    ++fades;
    lastFade = mode;
}

static void checkBindings()
{
    auto *data = areaSlots[pendingGeometry->slot].bindings;
    assert(data[0].value > 0 && data[0].value < 32);
    for (int j = 1; j <= data[0].value; ++j) {
        int k = data[j].slot;
        assert(k < 8 && loadedAreas[k] == (data[j].mesh | AreaReady));
        assert(areaDrawModes[k] == data[j].mode);
        assert(areaDrawMeshes[k] == areaMeshes + pendingGeometry->slot);
        assert(areaDrawNodes[k].mesh == areaDrawMeshes[k] && areaDrawNodes[k].drawType == 11);
    }
}

void requestCheckpoint()
{
    assert(!areaLoadActive && !areaLoadStep && pendingArea == -1);
    checkBindings();
    ++checkpoints;
}

int readResource(const char *path, void *buffer, int offset, int bytes, signed char *ready)
{
    assert(!waiting && !*ready && areaReadCount == 1);
    assert(path == stageMapPaths[currentStage] && offset == pendingGeometry->offset && bytes == 256);
    assert(buffer == areaSlots[pendingGeometry->slot].bindings);
    if (!rejected) {
        rejected = true;
        return 0;
    }
    rejected = false;
    waiting = ready;
    ++reads;
    if (disc) {
        int header[4];
        assert(fread(header, 4, 4, stdin) == 4);
        assert(header[0] == currentStage && header[1] == offset);
        assert(header[2] == pendingGeometry->slot && header[3] == pendingGeometry->mesh);
        assert(fread(buffer, 1, bytes, stdin) == 256);
    } else {
        auto *bindings = (AreaBinding *)buffer;
        bindings[0].value = 1;
        bindings[1] = {32, (unsigned char)pendingGeometry->slot, (unsigned char)pendingGeometry->mesh, 2};
    }
    return 1;
}

static void complete()
{
    if (!waiting)
        return;
    assert(areaLoadStep == 4 && !loadAreaGeometry() && areaLoadStep == 4);
    *waiting = 1;
    waiting = nullptr;
}

static void checkQueue()
{
    resetAreaQueue();
    assert(areaQueueEmpty() && popArea() == -1);
    queueArea(4, 1);
    queueArea(1, 7);
    queueArea(4, 1);
    assert(popArea() == 1);
    queueArea(4, 2);
    queueArea(1, 8);
    displayFlags = 0x400000;
    assert(popArea() == -1 && !areaQueueEmpty());
    displayFlags = 0;
    assert(popArea() == 2 && popArea() == 8 && areaQueueEmpty());
    for (int i = 0; i < 15; ++i)
        queueArea(i, i);
    for (int i = 0; i < 14; ++i)
        assert(popArea() == i);
    assert(areaQueueEmpty());
    resetAreaReads();
    for (int i = 0; i < 16; ++i)
        assert(submitAreaRead("unused", i, 256, nullptr) == i);
    assert(submitAreaRead("unused", 0, 256, nullptr) == -1);
    resetAreaReads();
    assert(!areaReadCount && !pollAreaRead(5));
}

static void checkInitialAreas(int stage, int layout)
{
    currentStage = stage;
    stageLayout = layout;
    stageLoadStep = 200;
    initAreaLoading();
    setAreaMeshNames();
    auto &set = stageAreaLayouts[stage][layout];
    int expected = 0;
    for (int slot = 0; slot < 8; ++slot) {
        areaSlots[slot].bindings = areaBindingBuffers[slot];
        memset(areaBindingBuffers[slot], 0, 256);
        areaDrawModes[slot] = 99;
    }
    for (int i = 0; i < set.count; ++i) {
        auto &geometry = set.geometry[set.first + i];
        if (set.slots[i].flags & 16)
            continue;
        if (stage >= 29) {
            // Bonus stages skip the header read. Supply a ready binding
            // here to test that branch independently of stage setup.
            auto *buffer = areaBindingBuffers[geometry.slot];
            buffer[0].value = 1;
            buffer[1] = {32, (unsigned char)geometry.slot, (unsigned char)geometry.mesh, 0};
        }
        ++expected;
    }
    opens = reads = checkpoints = 0;
    int ticks = 0;
    while (!loadInitialAreas()) {
        assert(++ticks < 128);
        complete();
    }
    assert(!waiting && !opening && !rejected && !areaReadCount);
    assert(opens == expected && checkpoints == expected && reads == (stage >= 29 ? 0 : expected));
    assert(stageLoadStep == (stage == 4 ? 209 : 205));
}

static void checkRequests(int stage)
{
    currentStage = stage;
    stageLayout = 0;
    initAreaLoading();
    assert(onAreaChange);
    // The stage 9 request limit is 6 but there are just six descriptors.
    int last = stage == 9 ? 5 : lastArea;
    for (int i = 0; i <= last; ++i) {
        auto &geometry = areaGeometry[i];
        if (!geometry.bytes)
            continue;
        memset(loadedAreas, EmptyArea, sizeof(loadedAreas));
        int count = checkpoints;
        requestArea(i);
        assert(areaLoadActive && pendingArea == i && !areaLoadStep);
        requestArea(i);
        assert(areaQueueEmpty());
        int ticks = 0;
        while (!waitForAreaLoads()) {
            assert(++ticks < 32);
            complete();
        }
        assert(checkpoints == count + 1 && pendingArea == -1);
        requestArea(i);
        assert(!areaLoadActive && areaQueueEmpty());
    }
}

static void checkTransition()
{
    currentStage = 2;
    stageLayout = 0;
    initAreaLoading();
    checkAreaTransition(99);
    assert(!gameFlags && !fades);
    checkAreaTransition(101);
    checkAreaTransition(101);
    assert(fades == 1 && fadeFrames == 15 && lastFade == ToHalfBlack && gameFlags == 0x83000000);
    assert(popArea() == 1 && areaQueueEmpty());
    loadedAreas[1] = AreaReady | 1;
    checkAreaTransition(101);
    assert(fades == 2 && fadeFrames == 15 && lastFade == FromHalfBlack && !gameFlags);
}

template <int N>
static void checkReplacement(int stage, AreaReplacement (&changes)[N])
{
    currentStage = stage;
    stageLayout = 0;
    initAreaLoading();
    for (auto &change : changes) {
        missionFlags = ReplaceStageAreas;
        int ticks = 0;
        int count = checkpoints;
        if (stage == 29) {
            auto &geometry = change.areas[0];
            auto *data = areaBindingBuffers[geometry.slot];
            data[0].value = 1;
            data[1] = {32, (unsigned char)geometry.slot, (unsigned char)geometry.mesh, 0};
        }
        while (!replaceStageAreas(&change)) {
            assert(++ticks < 100 && (missionFlags & ReplacingStageData));
            complete();
        }
        assert(checkpoints == count + change.count);
        assert(missionFlags == (ReplaceStageAreas | AreaFadePending));
        if (stage == 7 && change.areas[0].mesh == 0 && disc)
            assert(areaDrawMeshes[3] == areaMeshes && areaDrawMeshes[6] == areaMeshes);
    }
    missionFlags = 0;
}

void checkRelocation();

int main(int argc, char **argv)
{
    disc = argc == 2 && !strcmp(argv[1], "disc");
    mission->player = &player;
    checkQueue();
    for (int stage = 0; stage < 31; ++stage) {
        if (!stageAreaLayouts[stage] || !areaMeshNames[stage]) {
            assert(stage == 16 || stage == 19 || stage == 27);
            continue;
        }
        for (int layout = 0; layout < 3; ++layout)
            checkInitialAreas(stage, layout);
    }
    for (int stage = 0; stage < 10; ++stage)
        checkRequests(stage);
    checkTransition();
    checkReplacement(0, stage0AreaChanges);
    checkReplacement(0, stage0AlternateAreaChanges);
    checkReplacement(1, stage1AreaChanges);
    checkReplacement(2, stage2AreaChanges);
    checkReplacement(3, stage3AreaChanges);
    checkReplacement(5, stage5AreaChanges);
    checkReplacement(6, stage6AreaChanges);
    checkReplacement(7, stage7AreaChanges);
    checkReplacement(8, stage8AreaChanges);
    checkReplacement(9, stage9AreaChanges);
    checkReplacement(17, stage17AreaChanges);
    checkReplacement(29, stage29AreaChanges);
    checkRelocation();
    if (disc)
        assert(getchar() == EOF);
}
