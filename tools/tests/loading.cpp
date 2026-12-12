#include "legacy_files.h"
#include "model.h"
#include "model_draw.h"
#include "save.h"
#include "screen.h"
#include "stage_resources.h"
#include "texture_cache.h"
#include <cassert>
#include <cstring>

short currentStage;
unsigned short gameLanguage, stageLayout;
unsigned gameFlags;
GameProgress progress;
void *graphicsDevice;
TextureCache textureCache;
LegacyModel legacyItems[72], legacyEquipment[36];
static Model pool[32];
static bool busy[32], online, hasItem;
static Model *readingMesh, *readingMotion;
static int itemCount, equipmentCount, textures;
static const char *motionPath[32];
static unsigned char motion[32];

ApiMatrix::ApiMatrix() {}
ApiQuaternion::ApiQuaternion() {}
ApiVector3::ApiVector3() {}
ApiVector4::ApiVector4() {}
Model::Model() {}
Model::~Model() {}
LegacyModel::LegacyModel() {}
LegacyModel::~LegacyModel() {}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}

Model *acquireModel()
{
    for (int i = 0; i < 32; ++i) {
        if (!busy[i]) {
            busy[i] = true;
            return &pool[i];
        }
    }
    assert(false);
}

void releaseModel(Model *model)
{
    int i = model - pool;
    assert(i >= 0 && i < 32 && busy[i]);
    busy[i] = false;
}

int Model::close() { path = nullptr; return 1; }
int Model::closeMotion()
{
    animation = nullptr;
    motionPath[this - pool] = nullptr;
    return 1;
}
void Model::setTextureFolder(const char *, int index) { assert(index >= 0 && index <= 2); }

// Each file request must resume on the same model on the second poll.
int Model::open(void *, const char *name)
{
    assert(name && !readingMotion);
    if (!readingMesh) {
        readingMesh = this;
        return 0;
    }
    assert(this == readingMesh);
    readingMesh = nullptr;
    path = name;
    return 1;
}

int Model::loadMotion(const char *name, int option)
{
    assert(name && !option && !readingMesh);
    if (!readingMotion) {
        readingMotion = this;
        return 0;
    }
    assert(this == readingMotion);
    readingMotion = nullptr;
    motionPath[this - pool] = name;
    animation = motion + (this - pool);
    return 1;
}

int LegacyModel::open(void *, const char *name, int mode)
{
    if (mode == 2) {
        assert(this == &legacyEquipment[equipmentCount]);
        assert(!strcmp(name, legacyFiles[71 + equipmentCount]));
        ++equipmentCount;
    } else {
        assert(!mode && this == &legacyItems[itemCount]);
        assert(!strcmp(name, legacyFiles[itemCount]));
        ++itemCount;
    }
    return 1;
}

int TextureCache::loadGroup(const char *name, int mode)
{
    const char *files[] = {"always_font_E.con", "items.con", "system.con", "ESRB.con"};
    assert(mode == 0x200000 && textures < 8 && !strcmp(name, files[textures / 2]));
    return ++textures % 2 == 0;
}

int onlineSessionActive() { return online; }
int playerHasItem(int player, int code)
{
    assert(!player && code == 10021);
    return hasItem;
}

static void checkStartup()
{
    StageLoad load = {};
    signed char ready = 0;
    load.ready = &ready;
    gameFlags = 0x800001;
    int polls = 1;
    while (!loadStartupResources(&load)) {
        assert(!ready && ++polls < 120);
        if (load.phase)
            assert(gameFlags == 0x1800001);
    }
    assert(gameFlags == 1 && ready && polls == 116);
    assert(itemCount == 71 && equipmentCount == 36 && textures == 8);
    assert(itemFileIndex == 70 && equipmentFileIndex == 35);
    assert(releaseStartupResources());
    gameFlags = 0;
}

static void checkMerge()
{
    ModelRequest left[25] = {}, right[3] = {{0, 2}, {1, 0}, {RequestEnd, RequestEnd}};
    ModelRequest out[24] = {};
    for (int i = 0; i < 24; ++i)
        left[i] = {(unsigned short)(i * 2), 1};
    left[24] = {RequestEnd, RequestEnd};
    mergeModelRequests(out, left, right);
    assert(!out[0].slot && !out[0].flags && out[1].slot == 1);
    for (int i = 2; i <= 21; ++i)
        assert(out[i].slot == 2 * (i - 1) && out[i].flags == 1);
    assert(out[22].slot == RequestEnd && !out[23].slot);
    assert(selectedModels(97) == selectedModels(0) && selectedModels(105)[0].slot == 103);
    assert(selectedModels(98) == selectedModels(99) && selectedModels(106) == selectedModels(0));
}

static void processList(const ModelRequest *list)
{
    StageLoad load = {};
    for (int polls = 0; !loadModelRequests(&load, list); ++polls) {
        assert(polls < 80 && loadingRequests == 1);
        if (readingMesh)
            assert(!load.modelPhase && readingMesh == loadingModel);
        else if (readingMotion)
            assert(load.modelPhase == 2 && readingMotion == loadingModel);
        else
            assert(!load.modelPhase && !loadingModel);
    }
    assert(!loadingRequests && !load.request && !readingMesh && !readingMotion);
}

static void checkLists()
{
    const int indices[31] = {
        2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 12, 12, 12, 12, 12,
        2, 13, 14, 2, 15, 16, 15, 15, 15, 15, 17, 2, 2, 21, 22
    };
    int requests = 0;
    for (currentStage = 0; currentStage < 31; ++currentStage) {
        assert(stageResourceIndex() == indices[currentStage]);
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            ModelRequest *list = stageModels[currentStage][stageLayout];
            processList(list);
            for (int i = 0; list[i].slot != RequestEnd; ++i) {
                assert(i < 19 && list[i].slot < ModelResourceCount);
                assert(modelReady(list[i].slot));
                ++requests;
            }
            assert(releaseModelRequests(list));
            for (bool used : busy)
                assert(!used);
        }
    }
    assert(requests == 1066);
}

static void checkCostumes()
{
    ModelRequest list[] = {{2, 0}, {3, 0}, {6, 0}, {9, 0}, {11, 0}, {RequestEnd, RequestEnd}};
    for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
        for (int mode = 0; mode < 32; ++mode) {
            gameFlags = mode & 1 ? SplitScreen : 0;
            online = mode & 2;
            hasItem = mode & 4;
            progress.flags[1] = (mode >> 3) & 1;
            gameLanguage = (mode >> 4) & 1;
            processList(list);
            int rikimaru = 2;
            if (gameFlags || !stageLayout)
                rikimaru = hasItem && !gameFlags ? 0 : progress.flags[1] ? 2 : 1;
            Model *r = getModel(2);
            assert(r->resourceId == rikimaru && r->path == modelFiles[rikimaru].mesh);
            assert(motionPath[r - pool] == (!online && !gameLanguage ? modelFiles[2].alternate : modelFiles[2].motion));
            assert(getModel(3)->resourceId == (gameFlags ? 3 : stageLayout + 2));
            assert(getModel(6)->resourceId == (stageLayout == 1 && !gameFlags && hasItem ? 5 : 6));
            assert(getModel(9)->resourceId == (gameLanguage ? 9 : 8));
            assert(getModel(11)->resourceId == (gameLanguage || gameFlags ? 11 : 10));
            assert(releaseModelRequests(list));
        }
    }
}

int main()
{
    resetModelResources();
    checkStartup();
    checkMerge();
    checkLists();
    checkCostumes();
}
