#include "bamboo.h"
#include "block_pool.h"
#include "camera_data.h"
#include "draw_packets.h"
#include "effect_render.h"
#include "model_motion.h"
#include "player_camera.h"
#include "stage.h"
#include "stage30.h"
#include "legacy_files.h"
#include "model.h"
#include "model_draw.h"
#include "save.h"
#include "screen.h"
#include "stage_resources.h"
#include "texture_cache.h"
#include <cassert>
#include <cstring>

unsigned repeatButtons[2], stageSignals;
int stageActive;
unsigned short stageView, cameraZone;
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
static int sceneryOpened, sceneryClosed, propPolls, stalks, formsReleased;
static int groupCount, releases, pathReleases;
static const char *groups[32], *pending;
static bool startup = true;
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
    if (mode == 1) {
        const int files[] = {475, 476, 474};
        assert(currentStage == 30 && sceneryOpened < 3);
        assert(this == &stage30Scenery[sceneryOpened] && name == legacyFiles[files[sceneryOpened]]);
        ++sceneryOpened;
    } else if (mode == 2) {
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

int LegacyModel::close(int mode)
{
    assert(currentStage == 30 && sceneryClosed < 3 && !mode);
    assert(this == &stage30Scenery[sceneryClosed++]);
    return 1;
}

int TextureCache::loadGroup(const char *name, int mode)
{
    if (!startup) {
        assert(mode == 0x200000 && groupCount < 32);
        if (!pending) {
            pending = name;
            return 0;
        }
        assert(!strcmp(name, pending));
        pending = nullptr;
        groups[groupCount++] = name;
        return 1;
    }
    const char *files[] = {"always_font_E.con", "items.con", "system.con", "ESRB.con"};
    assert(mode == 0x200000 && textures < 8 && !strcmp(name, files[textures / 2]));
    return ++textures % 2 == 0;
}

void TextureCache::releaseGroup(const char *name)
{
    const char *base = strrchr(name, '\\');
    if (base) {
        ++pathReleases;
        name = base + 1;
    }
    for (int i = 0; i < groupCount; ++i) {
        if (groups[i] && !strcmp(groups[i], name)) {
            groups[i] = nullptr;
            ++releases;
            return;
        }
    }
    assert(false);
}

int loadStageProps(int stage)
{
    assert(stage == currentStage && !pending && !readingMotion && !readingMesh);
    return ++propPolls == 2;
}

void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    assert(currentStage == 1 && !offset && !variant && mode == 1 && stalks < 30);
    assert(model == &bambooModels[stalks / 3][stalks % 3]);
    assert(file == bambooFiles[stalks / 3][stalks % 3]);
    ++stalks;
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

static ModelLighting *hanging[22];
static int placements, advances, bounds, draws, billboards, removed;

void initStageProp(ModelLighting *model, const int *offset, unsigned variant, LegacyModel *mesh, int mode)
{
    assert(currentStage == 30 && placements < 22 && !variant && mode == 1);
    assert((const void *)offset == stageObjectData);
    int part = placements == 7 ? PaperDoll : placements < 14 ? Bell : WindChime;
    assert(mesh == &stage30Scenery[part]);
    hanging[placements++] = model;
}

void releaseLegacyModel(ModelLighting *model)
{
    if (currentStage == 1) {
        assert(formsReleased < stalks && model == &bambooModels[formsReleased / 3][formsReleased % 3]);
        ++formsReleased;
    } else {
        assert(currentStage == 30 && removed < 22 && model == hanging[21 - removed]);
        ++removed;
    }
}

float randomUnit() { return 0.25f; }
int advanceModelAnimation(ModelLighting *model)
{
    assert(model == hanging[21 - advances % 22]);
    ++advances;
    return 1;
}
void updateModelBounds(ModelLighting *) { assert(++bounds == advances); }
int drawModel(ModelLighting *, int mode) { assert(mode == 2 && ++draws == bounds); return 1; }

void setBillboard(const Vec4 *p, const TexturedPoint *v)
{
    assert(p->x == -1693 && p->y == -6112 && p->z == 1243 && p->w == 1);
    for (int i = 0; i < 4; ++i) {
        assert(v[i].x == (i & 1 ? 1600 : -1600) && v[i].y == (i & 2 ? 1600 : -1600));
        assert(!v[i].z && v[i].color == 0x40808080);
        assert(v[i].u == (i & 1 ? 255 : 1) / 256.0f);
        assert(v[i].v == (i & 2 ? 255 : 1) / 256.0f);
    }
    ++billboards;
}

static void checkDecorations()
{
    static unsigned char objects[16];
    stageObjectData = objects;
    placements = advances = bounds = draws = billboards = removed = 0;
    createHangingProps();
    assert(placements == 22 && taskCount == 24);
    Moon *moon = (Moon *)createTask(updateStage30Moon, 20000, sizeof(Moon), "MOON");
    moon->alternate = updateStage30Moon;
    moon->phase = 0;
    moonActive = 1;
    runTasks(0);
    assert(!draws && billboards == 1 && moon->phase == 1);
    stageActive = 1;
    runTasks(0);
    assert(draws == 22 && billboards == 2);
    assert(hanging[0]->position.x == 6950 && hanging[7]->position.z == -9516);
    assert(hanging[21]->position.y == -2098);
    float yaw = hanging[0]->rotation.y;
    assert(yaw > 0.785f && yaw < 0.786f);
    for (int i = 1; i < 22; ++i)
        assert(hanging[i]->rotation.y == (i == 21 ? 4 * yaw : yaw));
    runTasks(1);
    assert(draws == 44 && billboards == 3 && hanging[0]->rotation.y == yaw);
    stageSignals = 1;
    runTasks(0);
    assert(!moonActive && !removed && draws == 44 && billboards == 3);
    runTasks(0);
    assert(removed == 22 && taskCount == 24);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
    stageSignals = stageActive = 0;
    stageObjectData = nullptr;
    for (int i = -128; i < 128; ++i) {
        cameraZone = 123;
        selectStage30View(i);
        assert(!cameraZone && stageView == (i == 46 || i == 60));
    }
}

static void checkStages()
{
    alignas(16) static unsigned char memory[65536], bitmap[32];
    static Allocation records[64];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 64);
    initTasks();
    gameFlags = online = hasItem = 0;
    const struct {
        int stage;
        SceneLoader load;
        SceneRelease release;
    } entries[] = {
#define STAGE(id) {id, loadStage##id##Resources, releaseStage##id##Resources}
        STAGE(0), STAGE(1), STAGE(2), STAGE(3), STAGE(4), STAGE(5), STAGE(6),
        STAGE(7), STAGE(8), STAGE(9), STAGE(17), STAGE(26), STAGE(29), STAGE(30),
        {16, loadStage0Resources, releaseStage0Resources},
        {28, loadStage0Resources, releaseStage0Resources}
#undef STAGE
    };
    for (auto entry : entries) {
        currentStage = entry.stage;
        bool branch = currentStage == 8 || currentStage == 9;
        for (int i = 0; i < (branch ? 5 : 3); ++i) {
            progress.flags[0] = progress.flags[2] = i >= 3;
            stageLayout = i % 3;
            StageLoad load = {};
            signed char ready = 0;
            load.ready = &ready;
            sceneryOpened = sceneryClosed = propPolls = stalks = formsReleased = 0;
            groupCount = releases = pathReleases = 0;
            if (stageLayout == 2 && (currentStage == 7 || currentStage == 9)) {
                for (int poll = 0; poll < 5; ++poll)
                    assert(!entry.load(&load) && load.phase == 1 && !pending && !ready);
                continue;
            }
            for (int poll = 0; !entry.load(&load); ++poll)
                assert(!ready && poll < 150);
            assert(ready && propPolls == 2 && !pending);
            assert(stalks == (currentStage == 1 ? 30 : 0));
            assert(sceneryOpened == (currentStage == 30 ? 3 : 0));
            int count = 2;
            if ((currentStage == 1 || currentStage == 8) && stageLayout == 2)
                --count;
            if ((currentStage == 5 && !stageLayout) || (currentStage == 7 && stageLayout == 1))
                ++count;
            assert(groupCount == count);
            if (branch && stageLayout < 2)
                assert(strstr(groups[0], i >= 3 ? "_a_E.con" : "_b_E.con"));
            if (currentStage == 30)
                checkDecorations();
            assert(entry.release());
            assert(releases == count && formsReleased == stalks && sceneryClosed == sceneryOpened);
            assert(pathReleases == (entry.load == loadStage0Resources || currentStage == 2 || currentStage == 26));
            for (bool used : busy)
                assert(!used);
        }
    }
}

int main()
{
    resetModelResources();
    checkStartup();
    startup = false;
    checkMerge();
    checkLists();
    checkCostumes();
    checkStages();
}
