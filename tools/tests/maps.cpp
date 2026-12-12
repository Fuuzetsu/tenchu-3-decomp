#include "block_pool.h"
#include "resource.h"
#include "screen.h"
#include "stage.h"
#include "stage_maps.h"
#include "stage_transition.h"
#include <cassert>
#include <cstdio>
#include <cstring>

static_assert(sizeof(HeightMap) == 64 && sizeof(AreaMap) == 48);

short currentStage;
unsigned short stageLayout;
unsigned gameFlags, missionFlags;
static signed char *swapReady;
static bool disc, retry, pending;
static int heights, areas;
static Allocation records[64];
static HeightMap *sampleMap;

static void checkHeights(HeightMap *map)
{
    assert(!memcmp(map->magic, "THIT", 4) && map->version == 1);
    auto values = (float *)((char *)map + map->heightOffset);
    auto materials = (unsigned char *)map + map->materialOffset;
    sampleMap = map;
    findHeightMap = [](Vec4 *) { return sampleMap; };
    for (int z = 0; z < map->depth; ++z) {
        for (int x = 0; x < map->width; ++x) {
            Vec4 position = {map->origin.x + (x + 0.5f) * map->spacing, 0,
                             map->origin.z - (z + 0.5f) * map->spacing, 1};
            Vec4 corners[4];
            unsigned char material = 0;
            assert(terrainQuadMaterial(&position, corners, &material));
            int first = z * (map->width + 1) + x;
            int last = first + map->width + 2;
            assert(corners[0].x == map->origin.x + x * map->spacing);
            assert(corners[0].z == map->origin.z - z * map->spacing);
            assert(corners[3].x == corners[0].x + map->spacing && corners[3].z == corners[0].z - map->spacing);
            assert(corners[0].y == values[first] && corners[1].y == values[first + 1]);
            assert(corners[2].y == values[last - 1] && corners[3].y == values[last]);
            assert(material == materials[last]);
        }
    }
    findHeightMap = nullptr;
}

static void checkAreas(int index)
{
    AreaMap *map = areaMaps[index];
    int stride = (int)(map->width / map->cellSize);
    for (int layer = 0; layer < map->layers; ++layer) {
        auto values = (signed char *)map + map->layerOffsets[layer];
        for (int z = 0; z < (int)(-map->minZ / map->cellSize); ++z) {
            for (int x = 0; x < stride; ++x) {
                Vec4 position = {map->originX + (x + 0.5f) * map->cellSize,
                                 -(layer + 0.5f) * map->layerHeight,
                                 -map->zOffset - (z + 0.5f) * map->cellSize, 1};
                assert(lookupArea(&position, index) == values[z * stride + x]);
            }
        }
    }
}

// Fail the first submission for each file range and then hold the
// completion byte at zero for a full poll after acceptance.
static bool submit(signed char *ready)
{
    assert(ready == &resourceReady && !*ready && !pending);
    retry = !retry;
    if (retry)
        return false;
    pending = true;
    return true;
}

static void populate(const char *path, void *buffer, int offset, int size, int capacity)
{
    assert(buffer && size > 0 && size <= capacity);
    if (disc) {
        char name[40];
        int args[3];
        assert(fread(name, 1, 40, stdin) == 40 && fread(args, 4, 3, stdin) == 3);
        assert(!strcmp(name, path) && offset == args[0] && size == args[1] && capacity == args[2]);
        assert(fread(buffer, 1, size, stdin) == (unsigned)size);
    }
}

int readResource(const char *path, void *buffer, int offset, int size, signed char *ready)
{
    if (missionFlags & ReplaceStageHeights) {
        assert(path == heightMapPaths[0] && buffer == heightMaps[3] && !*ready);
        if (!retry) {
            retry = true;
            return 0;
        }
        retry = false;
        swapReady = ready;
        populate(path, buffer, offset, size, records[3].count * 256);
        return 1;
    }
    assert(resourceLoadStep == 5 && stageMapIndex == heights && buffer == heightMaps[heights]);
    int first = (currentStage == 0 && stageLayout == 2 && !(gameFlags & SplitScreen)) ? 4 : 0;
    auto block = stageHeightSets[currentStage].blocks[first + heights];
    assert(offset == block.offset && size == block.bytes && path == heightMapPaths[currentStage]);
    assert(*records[heights].handle == buffer && records[heights].count * 256 == (unsigned)block.capacity);
    if (!submit(ready))
        return 0;
    populate(path, buffer, offset, size, block.capacity);
    if (!disc)
        heightMaps[heights]->spacing = 25.0f + heights;
    ++heights;
    return 1;
}

int allocateResource(const char *path, void **buffer, int offset, int size, signed char *ready, int unused)
{
    assert(!unused && resourceLoadStep == 9 && stageMapIndex == areas);
    assert(buffer == (void **)&areaMaps[areas] && !*buffer && path == stageMapPaths[currentStage]);
    auto block = stageAreaBlocks[currentStage][areas];
    assert(offset == block.offset && size == block.bytes);
    if (!submit(ready))
        return 0;
    resourcePool.allocate(buffer, size);
    populate(path, *buffer, offset, size, size);
    ++areas;
    return 1;
}

static void loadMaps(int stage, int layout, unsigned flags)
{
    currentStage = stage;
    stageLayout = layout;
    gameFlags = flags;
    heights = areas = 0;
    resourceLoadStep = 0;
    resourceReady = 1;
    stageMapIndex = -1;
    int polls = 0;
    while (!loadStageMaps()) {
        assert(++polls < 128);
        if (pending) {
            int phase = resourceLoadStep;
            assert((phase == 6 || phase == 10) && !loadStageMaps() && resourceLoadStep == phase);
            pending = false;
            resourceReady = 1;
        }
    }
    assert(!pending && !retry && resourceLoadStep == 11 && loadStageMaps());
    assert(heights == heightMapCounts[stage] && heightMapSpacing == heightMaps[0]->spacing);
    assert(areas == (stage >= 29 ? 0 : areaMapCounts[stage]));
    for (int i = 0; i < heights; ++i) {
        if (disc)
            checkHeights(heightMaps[i]);
    }
    if (stage == 0 && layout == 0) {
        for (auto &change : stage0HeightChanges) {
            missionFlags = ReplaceStageHeights;
            assert(!replaceStageHeights(&change) && retry && !swapReady);
            assert(!replaceStageHeights(&change) && !retry && swapReady);
            assert(!replaceStageHeights(&change) && !*swapReady);
            *swapReady = 1;
            swapReady = nullptr;
            assert(replaceStageHeights(&change) && !missionFlags);
            if (disc)
                checkHeights(heightMaps[3]);
        }
    }
    for (int i = 0; i < heights; ++i) {
        resourcePool.release((void **)&heightMaps[i]);
    }
    for (int i = 0; i < areas; ++i) {
        if (disc)
            checkAreas(i);
        resourcePool.release((void **)&areaMaps[i]);
    }
    for (auto &record : records)
        assert(!record.handle);
}

static void checkMapSelection()
{
    struct {
        AreaMap map;
        signed char area;
    } zone = {{40000, 1000, -40000, 40000, 1, 0, 0, -1, {48, -1, -1, -1}}};
    areaMaps[1] = &zone.map;
    HeightMap maps[4] = {};
    for (int i = 0; i < 4; ++i)
        heightMaps[i] = &maps[i];
    Vec4 p = {5000, 0, -16100, 1};
    assert(firstHeightMap(&p) == maps);
    int first[] = {0, 0, 1, 2, 2, 1, 0};
    int second[] = {0, 0, 1, 1, 2, 0, 0};
    for (int i = 0; i < 7; ++i) {
        zone.area = i;
        assert(stage0HeightMap(&p) == maps + first[i]);
        assert(stage1HeightMap(&p) == maps + second[i]);
    }
    p.y = 1;
    assert(!stage0HeightMap(&p));
    alternateHeightMap = maps + 3;
    assert(stage0HeightMap(&p) == maps + 3);
    alternateHeightMap = nullptr;
    zone.area = 2;
    --p.z;
    assert(stage1HeightMap(&p) == maps);
    p.x = 20000;
    assert(stage1HeightMap(&p) == maps + 3);
    assert(stage3HeightMap(&p) == maps + 2 && stage30HeightMap(&p) == maps + 2);
    p.x = 10000;
    p.z = -7000;
    assert(stage17HeightMap(&p) == maps + 1 && stage3HeightMap(&p) == maps + 1 && stage30HeightMap(&p) == maps);
    p.x = 4500;
    p.z = -6800;
    assert(stage9HeightMap(&p) == maps + 1);
    ++p.x;
    assert(stage9HeightMap(&p) == maps);
    for (auto &map : heightMaps)
        map = nullptr;
    p.z = -11000;
    assert(!stage30HeightMap(&p));
    areaMaps[1] = nullptr;
}

int main(int argc, char **argv)
{
    alignas(16) static unsigned char memory[4 * 1024 * 1024], bitmap[2048];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 64);
    disc = argc == 2 && !strcmp(argv[1], "disc");
    for (int stage = 0; stage < 31; ++stage) {
        if (stage == 19 || stage == 27) {
            assert(!heightMapCounts[stage] && !stageHeightSets[stage].blocks && !areaMapCounts[stage]);
            continue;
        }
        loadMaps(stage, 0, 0);
        if (!stage || !disc)
            loadMaps(stage, 2, 0);
        if (!disc) {
            loadMaps(stage, 1, 0);
            loadMaps(stage, 2, SplitScreen);
        }
    }
    if (disc)
        assert(getchar() == EOF);
    checkMapSelection();

    // Exercise the empty-height branch with a synthetic descriptor.
    currentStage = 10;
    resourceLoadStep = 0;
    stageHeightSets[10].blocks[0].capacity = 0;
    assert(!loadStageMaps() && heightMapSpacing == 50 && resourceLoadStep == 7);
    assert(!loadStageMaps() && loadStageMaps());
}
