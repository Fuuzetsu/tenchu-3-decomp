#include "area_loading.h"
#include "audio.h"
#include "block_pool.h"
#include "character.h"
#include "doors.h"
#include "effect_render.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "inventory.h"
#include "item_selection.h"
#include "item_window.h"
#include "model_motion.h"
#include "resource.h"
#include "save.h"
#include "settings.h"
#include "stage_control.h"
#include "stage_lights.h"
#include "texture_cache.h"
#include "view.h"
#include "test_view.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

unsigned stageSignals;
static Camera camera;
Camera *primaryCamera = &camera;
static int outside, corners;

ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}
void effectView(int view, Matrix4 *matrix) { assert(!view); *matrix = identity; }
template <> void drawTextureQuad<BlendOne>(int, unsigned) { assert(false); }
int rejectEffect(int view, ApiVector4 point)
{
    assert(!view && point.w == 1);
    return corners++ % 4 < outside;
}

static void checkWindow()
{
    ItemWindow *window = startItemWindow();
    assert(window == itemWindow && window->group == 17 && window->priority == 23000);
    for (outside = 0; outside <= 4; ++outside) {
        corners = 0;
        resetEffectQueue();
        runTasks(0);
        assert(corners == 160);
        assert(effectCount[0] == (outside == 4 ? 0 : 40));
        for (unsigned i = 0; i < effectCount[0]; ++i) {
            EffectWord *p = effectWords + effectOffsets[i];
            assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            assert(p[3].bits == 8 && p[4].bits == WorldTextureFormat && p[5].bits == 24);
            float depth = 0;
            for (int j = 0; j < 4; ++j) {
                auto &point = windowBeams[i / 4][(i * 2 + j) % 8];
                auto *v = p + 22 + j * 6;
                assert(v[0].scalar == point.x && v[1].scalar == -point.y && v[2].scalar == point.z);
                depth += point.z;
                assert(v[4].scalar == (j < 2 ? .245f : .495f));
                assert(v[5].scalar == (j % 2 ? .495f : .245f));
                if (j & 1)
                    assert(v[3].bits == 0x808080);
            }
            assert(p[2].scalar == depth / 4);
        }
    }
    outside = 0;
    window->u = 63.995f;
    window->v = .1f;
    missionFlags = 1;
    resetEffectQueue();
    runTasks(0);
    assert(!effectCount[0] && window->u < .01f && window->v == 64);
    missionFlags = 0;
    for (int distance = 0; distance <= 320; distance += 20) {
        camera.eye = {82.0f + distance, 176, 59, 1};
        resetEffectQueue();
        runTasks(1);
        assert(effectCount[0] == 40 && window->v == 64);
        // At distance 260 the single-precision ramp truncates to seven.
        // The base color already sets the bottom three alpha bits.
        unsigned alpha = distance <= 260 ? 7 : 15;
        assert(effectWords[25].bits == (0x00606060 | (alpha << 24)));
    }
    stopItemWindow(window);
    runTasks(0);
    runTasks(0);
    assert(!itemWindow && taskCount == 2);
    stageSignals = 1;
    startItemWindow();
    runTasks(0);
    runTasks(0);
    assert(!itemWindow && taskCount == 2);
    stageSignals = 0;
}

short currentStage;
unsigned short stageLayout;
int stageActive;
void (*updateStageArea)(Vec4 *);
int (*drawStageModel)(ModelLighting *, int);
void *graphicsDevice;
StageMesh areaMeshes[8];
StageMesh::StageMesh() {}
StageMesh::~StageMesh() {}
TextureCache textureCache;
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
static ItemSelection *menu;
static unsigned char *ready;
static int opens, releases, fades, finishes, submitted, draws, trees, pages, loaded, prepared, closed;
static int sky, candlesCreated, torchesCreated, treeFile;
static unsigned char *discArchive;
static SpritePacket *lastPrepared;

void prepareResource(int mode) { assert(!mode); }
FileReadTask *startFileRead(const char *path, void *dest, int size, unsigned char *done)
{
    assert(dest && dest == menu->archive && !*done);
    assert(path == itemSelectionFiles[gameLanguage].path && (unsigned)size == itemSelectionFiles[gameLanguage].size);
    if (discArchive)
        std::memcpy(dest, discArchive, size);
    ready = done;
    return nullptr;
}
#ifndef DISC_ARCHIVE
unsigned char *unpackEntry(const unsigned char *archive, const ArchiveEntry *entry)
{
    auto *dir = itemRoomIndex.directory.pages[releaseLanguage == 6 ? 6 : gameLanguage];
    assert(archive == menu->archive);
    void *result;
    resourcePool.allocate(&result, entry->size);
    if (entry == &dir[18] || entry == &dir[19]) {
        assert(entry->size == 16 + 90 * 32);
        *(int *)result = 90;
        auto *track = (Vec4 *)result + 1;
        for (int i = 0; i < 180; ++i)
            track[i] = {(float)i, (float)(entry - dir), 0, 1};
    } else {
        assert(entry == &dir[11] || entry == &dir[12]);
    }
    return (unsigned char *)result;
}
#endif
void StageMesh::setName(const char *name) { assert(!std::strcmp(name, "stg_model\\itemselect\\")); }
int StageMesh::close() { ++closed; return 1; }
int StageMesh::open(void *device, const char *name)
{
    assert(device == graphicsDevice && !std::strcmp(name, "stg_model\\itemselect\\item.bgm"));
    return ++opens > 1;
}
int TextureCache::loadGroup(const char *path, int mode)
{
    assert(mode == -1 && !std::strcmp(path, "select_item_E.con"));
    ++pages;
    return 1;
}
void TextureCache::releaseGroup(const char *path)
{
    assert(!std::strcmp(path, "select_item_E.con"));
    --pages;
}
int stage2ItemAction(int item) { assert(false); }
int stage3ItemAction(int item) { assert(false); }
int stage4ItemAction(int item) { assert(false); }
int defaultItemAction(int item) { assert(false); }
void resetLights() {}
void loadStageLighting(int stage) { assert(stage == 33); }
void resetAreaDraws() {}
void initStageDraw(StageDrawNode *node, StageMesh *mesh, int alternate)
{
    assert(node == &menu->room && mesh == areaMeshes && !alternate);
}
int submitModelNode(ModelDrawNode *node, int mode)
{
    assert(node == &menu->room && !mode);
    ++submitted;
    return 1;
}
void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    assert(!variant);
    if (model == &menu->tree) {
        assert(mode == 1 && !offset);
        treeFile = file;
        return;
    }
    int slot = model - menu->models;
    int id = itemMenu[stageLayout][slot].id;
    assert(!mode && id >= 0 && file == displayMesh[id]);
    int packed = id == 5 && !useDefaultRegionLayout() ? 49 : id;
    assert(offset == menu->geometry + itemModelOffsets[packed]);
    if (discArchive)
        assert(!std::memcmp(offset, "KMDv", 4));
    ++loaded;
}
void setModelLights(ModelLighting *model, int a, int b, int c, int d, int ambient)
{
    int slot = model - menu->models;
    assert(a == 1 && b == 2 && c == 3 && d == 4 && ambient == 0);
    auto &pos = itemPositions[stageLayout][slot];
    assert(model->position.x == pos.x && model->position.w == 1 && model->origin.z == pos.z);
    assert((itemMenu[stageLayout][slot].id == 23 ? model->rotation.x : model->rotation.y) == pos.w);
}
void initBaseMotion(ModelLighting *, unsigned offset) { assert(!offset); }
void releaseLegacyModel(ModelLighting *) { ++releases; }
int advanceModelAnimation(ModelLighting *) { return 1; }
int drawModel(ModelLighting *model, int mode)
{
    assert(mode == 2);
    if (model == &menu->tree)
        ++trees;
    else
        ++draws;
    return 1;
}
void prepareSprite(SpritePacket *s, int count) { assert(count == 2); lastPrepared = s; ++prepared; }
void drawScreenQuad(int z, unsigned color, int blend, int option)
{
    assert(z == 0xffffff && color == 0xff000000 && !blend && option == 1);
}
void startFade(int duration, FadeMode mode)
{
    assert((duration == 20 && mode == FromBlack) || (duration == 80 && mode == ToBlack));
    ++fades;
}
void finishFade(FadeMode mode) { assert(mode == ToBlack); ++finishes; }
int playMusic(unsigned short track) { assert(track == 6); return 1; }
void startSkyPreset(int preset) { assert(preset == 1); ++sky; }
void stopSky() { --sky; }
CandleTask *createCandles(Vec4 *positions, short *lights, short *count, short capacity, short flags)
{
    assert(positions == candles.positions && positions[1].y == -135);
    assert(*count == 2 && lights[0] == 2 && capacity == 2 && flags == 21);
    ++candlesCreated;
    return nullptr;
}
TorchTask *createTorches(Vec4 *positions, short *lights, short *count, short capacity, short flags)
{
    assert(positions == flames[0].positions && positions[0].z == 150);
    assert(*count == 1 && lights[0] == 2 && capacity == 1 && flags == 21);
    ++torchesCreated;
    return nullptr;
}
void updateItemSelection(void *) { assert(false); }

static void frame()
{
    resetEffectQueue();
    draws = trees = submitted = 0;
    runTasks(0);
}

static void checkCamera(unsigned char *data, int index)
{
    auto *track = (Vec4 *)data + 1;
    assert(*(int *)data == 90);
    assert(!std::memcmp(&camera.eye, track + index, sizeof(Vec4)));
    assert(!std::memcmp(&camera.target, track + 90 + index, sizeof(Vec4)));
}

static void checkRoom(int character, int stage, int expectedTree, bool fullExit)
{
    unsigned result = 0;
    stageLayout = character;
    currentStage = stage;
    inputCodes = 0;
    gameFlags = 0;
    opens = releases = fades = finishes = pages = loaded = prepared = closed = 0;
    sky = candlesCreated = torchesCreated = treeFile = 0;
    auto &save = progress.inventory[character];
    save.funds = 3210;
    save.items[0] = {3, 120};
    save.items[1] = {7, 2};
    save.items[2] = {-1, 0};
    save.items[3] = {10, 17};
    int valid = 0;
    for (auto &cell : itemMenu[character])
        valid += cell.id >= 0;
    inventoryStorage.backup[1].pickupTimer = 0;
    menu = openItemSelection(&result);
    frame();
    assert(currentStage == 31 && menu->stage == stage && ready && !*ready && closed == 1);
    assert(menu->phase == 1 && (gameFlags & 0x1000000));
    *ready = 1;
    frame();
    assert(menu->phase == 1 && !menu->geometry);
    frame();
    assert(menu->phase == 2);
    frame();
    assert(menu->phase == 3 && loaded == valid && !menu->archive && treeFile == expectedTree);
    assert(itemWindow && sky == 1 && candlesCreated == 1 && torchesCreated == 1);
    assert(save.items[0].count == 99 && inventoryStorage.players[0].active);
    auto *stock = inventoryStorage.players[0].stock;
    assert(stock[3].count == 99 && stock[7].count == 2 && stock[10].count == 0);
    assert(loadouts[0].size == 1 && loadouts[0].slots[0].item == 0 && loadouts[0].slots[1].item == -1);
    frame();
    assert(menu->update == enterItemRoom && menu->phase == 0 && pages == 1);
    assert(menu->remaining == (character == Tesshu ? -1 : 15));
    assert(menu->cursor == (character == Tesshu ? 19 : 15));
    if (character == Tesshu) {
        assert(menu->funds == 3210 && prepared == (releaseLanguage == Japanese ? 7 : 6));
        assert(lastPrepared == &menu->labels[1]);
    }
    assert(!gameFlags);
    int unlocked = 0;
    for (auto &cell : itemMenu[character])
        if (cell.id >= 0 && (stock[cell.id].flags & StockUnlocked))
            ++unlocked;
    for (int i = 0; i < 90; ++i) {
        if (i == 1)
            inputCodes = EnableItems;
        // Index -1 aliases the word before the player inventory.
        inventoryStorage.backup[1].pickupTimer = i == 2 ? StockUnlocked : 0;
        frame();
        assert(submitted == 1 && trees == 1 && !inputCodes);
        assert(draws == (!i ? unlocked : i == 2 ? 32 : valid));
        checkCamera(menu->entrance, i);
    }
    assert(menu->update == updateItemSelection && menu->phase == 0 && fades == 1);
    menu->funds = 2500;
    menu->update = leaveItemRoom;
    menu->phase = fullExit ? 0 : 2;
    if (fullExit) {
        for (int i = 0; i < 89; ++i) {
            frame();
            assert(submitted == 1 && trees == 1 && draws == valid);
            checkCamera(menu->exitCamera, i);
        }
    }
    frame();
    if (fullExit)
        checkCamera(menu->exitCamera, 89);
    assert(!draws && !result && finishes == 2 && fades == (fullExit ? 2 : 1));
    if (fullExit) {
        // Frame 90 falls through from phase 1. Phase 2 repeats the fade finish.
        assert(menu->phase == 2);
        frame();
        assert(finishes == 3);
    }
    assert(menu->phase == 3 && (gameFlags & 0x1000000));
    frame();
    assert(releases == valid + 1 && closed == 2 && !pages && !sky && currentStage == stage);
    assert(!std::memcmp(&inventoryStorage.backup[0], &loadouts[0], sizeof(Loadout)));
    assert(save.funds == (character == Tesshu ? 2500 : 3210) && result == 1);
    frame();
    assert(!itemWindow && taskCount == 2);
}

int main(int argc, char **argv)
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initView();
    checkWindow();
#ifdef DISC_ARCHIVE
    assert(argc == 2);
    gameLanguage = releaseLanguage = std::atoi(argv[1]);
    unsigned size = itemSelectionFiles[gameLanguage].size;
    discArchive = new unsigned char[size]();
    assert(std::fread(discArchive, 1, size, stdin) == size);
#else
    for (gameLanguage = 0; gameLanguage < 6; ++gameLanguage) {
        releaseLanguage = gameLanguage;
#endif
        checkRoom(Rikimaru, 0, 532, true);
        checkRoom(Ayame, 29, 535, false);
        checkRoom(Tesshu, 3, 533, false);
        checkRoom(Rikimaru, 17, 6, false);
        if (gameLanguage == English) {
            releaseLanguage = 6;
            checkRoom(Rikimaru, 1, 534, true);
        }
#ifdef DISC_ARCHIVE
    delete[] discArchive;
#else
    }
#endif
}
