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
#include "resource.h"
#include "screen_capture.h"
#include "settings.h"
#include "save.h"
#include <cstdio>
#include "screen.h"
#include "stage_resources.h"
#include "texture_cache.h"
#include <cassert>
#include <cstring>

unsigned repeatButtons[2], stageSignals;
int stageActive;
unsigned short stageView, cameraZone;
short currentStage, missionNumber;
unsigned short secondLayout, textLanguage;
static bool discMode;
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
    if (discMode) {
        putchar('G');
        puts(name);
    }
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

static unsigned char al[0x6000], extra[0x800], *readComplete;
static bool fileAllocated;
static int enemyPolls, commonReleased, resets;
static bool scenesTested[23];

void *allocateFileBuffer(int align, unsigned size)
{
    assert(!fileAllocated && align == 64 && size == (currentStage >= 29 ? sizeof(extra) : sizeof(al)));
    fileAllocated = true;
    return currentStage >= 29 ? extra : al;
}

void freeFileBuffer(void *buffer)
{
    assert(fileAllocated && !readComplete && buffer == (currentStage >= 29 ? extra : al));
    fileAllocated = false;
}

void prepareResource(int mode) { assert(!mode && fileAllocated); }

FileReadTask *startFileRead(const char *path, void *dest, int size, unsigned char *done)
{
    assert(!readComplete && !*done);
    if (currentStage >= 29) {
        assert(!strcmp(path, "\\ARC\\PAUSE_X.BIN;1") && dest == extra && size == 0x800);
    } else {
        assert(!strcmp(path, "\\ARC\\AL0000.BIN;1") && dest == al && size == 0x6000);
    }
    readComplete = done;
    return nullptr;
}

int loadEnemyStageData(int stage)
{
    assert(stage == currentStage && !fileAllocated && !commonReleased);
    return ++enemyPolls == 2;
}

void releaseEnemyStageData() { assert(enemyPolls == 2 && !commonReleased++); }
void releaseStageProps() { assert(commonReleased++ == 1); }

void setCaptureSize(float width, float height)
{
    assert(width == 1280 && height == 480);
    ++resets;
}

static int waitForTask(signed char &ready)
{
    int polls = 0;
    while (!ready) {
        assert(taskCount == 3 && ++polls < 180);
        runTasks(0);
        if (readComplete) {
            assert(polls == 1 && !pending);
            runTasks(0);
            assert(!*readComplete && !pending);
            *readComplete = 1;
            readComplete = nullptr;
        }
    }
    runTasks(0);
    assert(taskCount == 2 && !pending && !readingMesh && !readingMotion && !loadingModel);
    return polls;
}

static int loadScene(int index)
{
    signed char ready = 0;
    assert(taskCount == 2 && !pending);
    groupCount = releases = pathReleases = resets = 0;
    scenesTested[index] = true;
    StageLoad *load = startSceneLoad(index, &ready);
    assert(load->scene == index && load->priority == 4096 && load->ready == &ready);
    assert(!strcmp(load->name, "ScRe") && !ready && !load->phase && !load->modelPhase);
    return waitForTask(ready);
}

static void finishScene(int index, int keep = 0)
{
    releaseScene(index);
    assert(resets == 1 && releases + keep == groupCount);
    if (keep) {
        assert(keep == 1 && groups[groupCount - 1]);
        assert(!strcmp(groups[groupCount - 1], "joint_stealth.con"));
    }
    for (bool used : busy)
        assert(!used);
}

static void checkStartup()
{
    gameFlags = 0x800001;
    assert(loadScene(0) == 116 && gameFlags == 1);
    assert(itemCount == 71 && equipmentCount == 36 && textures == 8);
    assert(itemFileIndex == 70 && equipmentFileIndex == 35);
    finishScene(0);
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

static void setupTasks()
{
    alignas(16) static unsigned char memory[65536], bitmap[32];
    static Allocation records[64];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 64);
    initTasks();
}

static void checkStages()
{
    gameFlags = online = hasItem = 0;
    const int entries[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 16, 17, 26, 28, 29, 30};
    for (int stage : entries) {
        currentStage = stage;
        int index = stageResourceIndex();
        bool branch = currentStage == 8 || currentStage == 9;
        for (int i = 0; i < (branch ? 5 : 3); ++i) {
            progress.flags[0] = progress.flags[2] = i >= 3;
            stageLayout = i % 3;
            signed char ready = 0;
            sceneryOpened = sceneryClosed = propPolls = stalks = formsReleased = 0;
            groupCount = releases = pathReleases = 0;
            if (stageLayout == 2 && (currentStage == 7 || currentStage == 9)) {
                StageLoad load = {};
                load.ready = &ready;
                for (int poll = 0; poll < 5; ++poll)
                    assert(!sceneLoaders[index](&load) && load.phase == 1 && !pending && !ready);
                continue;
            }
            loadScene(index);
            assert(propPolls == 2);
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
            if (currentStage == 9) {
                startStage9Swap(&ready);
                assert(!ready && !modelReady(100) && !modelReady(12));
                waitForTask(ready);
                assert(modelReady(17) && modelReady(64) && modelReady(65));
            }
            finishScene(index);
            assert(releases == count && formsReleased == stalks && sceneryClosed == sceneryOpened);
            assert(pathReleases == (index == 2 || currentStage == 2 || currentStage == 26));
            for (bool used : busy)
                assert(!used);
        }
    }
}

static void checkSelection()
{
    gameFlags = 0;
    for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
        currentStage = 18;
        loadScene(stageResourceIndex());
        assert(modelReady(87) == (stageLayout != 1) && modelReady(playerModels[stageLayout]));
        assert(modelReady(92) && !groupCount && modelReady(32) && modelReady(47));
        finishScene(14);
        for (missionNumber = 0; missionNumber <= 12; ++missionNumber) {
            textLanguage = missionNumber % 7;
            loadScene(19);
            assert(groupCount == 1 && !strncmp(groups[0], "TP_", 3));
            if (missionNumber == 12)
                assert(!strcmp(groups[0], "TP_riki_sf_E.con"));
            finishScene(19);
        }
    }
    for (int i = 0; i < 4; ++i) {
        progress.flags[1] = i & 1;
        gameLanguage = i >> 1;
        loadScene(18);
        assert(groupCount == 1 && !strcmp(groups[0], "chr_sel_effect.con"));
        assert(getModel(2)->resourceId == 1 + (i & 1) && getModel(6)->resourceId == 6);
        assert(getModel(9)->resourceId == 8 + (i >> 1));
        finishScene(18);
    }
    loadScene(20);
    assert(modelReady(80) && !animationBank(80));
    finishScene(20);
}

static void checkPairs()
{
    assert(modelReady(23) && modelReady(30) && modelReady(20));
    signed char ready = 1;
    for (int pair = 2; pair <= 5; ++pair) {
        gameFlags |= 0x800000;
        startStage21Pair(pair, &ready);
        assert(!ready);
        runTasks(0);
        assert(gameFlags & 0x1000000);
        assert(!modelReady(stage21Pairs[pair - 2][0]));
        if (pair == 4)
            assert(modelReady(3) == !(progress.flags[1] & 1));
        waitForTask(ready);
        assert(gameFlags == SplitScreen);
        assert(modelReady(stage21Pairs[pair][0]) && modelReady(stage21Pairs[pair][1]));
    }
    ready = 0;
    startStage21Pair(6, &ready);
    assert(ready && taskCount == 2);
}

static void checkMultiplayer()
{
    const int selections[] = {0, 1, 2, 86, 91, 93, 94, 95, 96, 98, 101, 102, 103, 104, 105};
    gameFlags = SplitScreen;
    for (currentStage = 10; currentStage <= 25; ++currentStage) {
        if (currentStage > 15 && currentStage < 20)
            continue;
        for (int i = 0; i < 30; ++i) {
            online = i & 1;
            stageLayout = 0;
            secondLayout = selections[i / 2];
            progress.flags[1] = i & 1;
            int index = stageResourceIndex();
            loadScene(index);
            bool joint = index == 15;
            assert(groupCount == 1 + !online + joint);
            char file[32];
            snprintf(file, sizeof(file), "multi_texture_ST1%d.con", currentStage % 10);
            assert(!strcmp(file, groups[0]));
            if (!online)
                assert(!strcmp("multi_moji_E.con", groups[1]));
            for (int j = 0; mergedModels[j].slot != RequestEnd; ++j)
                assert(j < 22 && modelReady(mergedModels[j].slot));
            if (currentStage == 21)
                checkPairs();
            finishScene(index, joint);
        }
    }
    online = false;
}

static void checkCommon()
{
    const int coopArt[6] = {4, 5, 3, 0, 1, 2};
    for (currentStage = 0; currentStage < 31; ++currentStage) {
        bool coop = currentStage >= 20 && currentStage <= 25;
        gameFlags = coop || (currentStage >= 10 && currentStage <= 15) ? SplitScreen : 0;
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            for (gameLanguage = 0; gameLanguage < 7; ++gameLanguage) {
                commonResourcesReady = enemyPolls = commonReleased = 0;
                loadScene(1);
                assert(commonResourcesReady && enemyPolls == 2 && !fileAllocated);
                bool single = currentStage <= 9 || currentStage >= 29;
                assert(groupCount == 3 + (single || coop));
                if (coop) {
                    char file[32];
                    snprintf(file, sizeof(file), "MALTI_LOADMS_0%d_E.con", coopArt[currentStage - 20]);
                    assert(!strcmp(groups[3], file));
                }
                if (single) {
                    unsigned stage = currentStage == 9 ? 8 : currentStage;
                    const unsigned char *expected;
                    if (stage >= 29)
                        expected = extra + extraPauseOffsets[stageLayout][stage - 29][gameLanguage];
                    else
                        expected = al + pauseOffsets[stageLayout][stage][gameLanguage];
                    assert(!memcmp(pauseMessage, expected, 256));
                    if (discMode) {
                        putchar('M');
                        fwrite(pauseMessage, 1, 256, stdout);
                    }
                } else {
                    assert(pauseMessage[0] == 0xff && pauseMessage[1] == 0xfe);
                }
                releaseScene(1);
                assert(commonReleased == 2 && releases == groupCount && resets == 1);
                // These shared models remain available after common release.
                for (int slot = 84; slot <= 90; ++slot) {
                    assert(modelReady(slot));
                    releaseModelResource(slot);
                }
                for (bool used : busy)
                    assert(!used);
            }
        }
    }
}

int main(int argc, char **argv)
{
    discMode = argc == 2 && !strcmp(argv[1], "disc");
    if (discMode) {
        assert(fread(al, 1, sizeof(al), stdin) == sizeof(al));
        assert(fread(extra, 1, sizeof(extra), stdin) == sizeof(extra));
    } else {
        for (unsigned i = 0; i < sizeof(al); ++i)
            al[i] = i * 21 + i / 13;
        for (unsigned i = 0; i < sizeof(extra); ++i)
            extra[i] = i * 37 + i / 73;
    }
    setupTasks();
    resetModelResources();
    checkStartup();
    startup = false;
    checkMerge();
    checkLists();
    checkCostumes();
    checkStages();
    checkSelection();
    checkMultiplayer();
    checkCommon();
    for (bool covered : scenesTested)
        assert(covered);
}
