#include "../../src/results/result_task.h"
#include "area_loading.h"
#include "audio.h"
#include "fade.h"
#include "game_over.h"
#include "input.h"
#include "lens_flare.h"
#include "message_window.h"
#include "model_motion.h"
#include "resource.h"
#include "stage_control.h"
#include "stage_layers.h"
#include "tesshu_scene.h"
#include "texture_cache.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

BlockPool resourcePool;
StageMesh areaMeshes[8];
TextureCache textureCache;
unsigned short gameLanguage;
unsigned gameFlags, pressedButtons[2], confirmButton = ButtonA, cancelButton = ButtonB;
void *graphicsDevice;
static Camera camera;
Camera *primaryCamera = &camera;
static TesshuScene scene;
static Crow birds[5];
static Feather feather;
static MessageWindow prompt;
static int *promptReady;
static int count, allocations, deleted, calls, opened, models, attached, skies, music, fading;
static int result, submitted, animated, drawn;
static float strength;
static unsigned char *loaded;

ApiVector3::ApiVector3() {}
StageMesh::StageMesh() {}
StageMesh::~StageMesh() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
void StageMesh::setName(const char *name) { assert(!std::strcmp(name, "stg_model\\gameover3\\")); }
int StageMesh::close() { return 1; }
int StageMesh::open(void *device, const char *path)
{
    assert(device == graphicsDevice);
    assert(!std::strcmp(path, this == areaMeshes ? "stg_model\\gameover3\\gameover3.bgm" :
                                                  "stg_model\\gameover3\\susuki.bgm"));
    return ++opened % 2 == 0;
}
int TextureCache::loadGroup(const char *path, int mode)
{
    assert(!std::strcmp(path, "gameover_tetu_E.con") && mode == 0x200000);
    return 1;
}
void TextureCache::releaseGroup(const char *path) { assert(!std::strcmp(path, "gameover_tetu_E.con")); }
void BlockPool::allocate(PoolAddress *p, unsigned size) { *p = new unsigned char[size](); ++allocations; }
void BlockPool::release(PoolAddress *p)
{
    if (*p) {
        delete[] (unsigned char *)*p;
        *p = nullptr;
        --allocations;
    }
}
FileReadTask *startFileRead(const char *path, void *buffer, int size, unsigned char *ready)
{
    assert(path == tesshuFiles[gameLanguage].path && size == (int)tesshuFiles[gameLanguage].size);
    assert(!*ready);
    loaded = ready;
#ifdef DISC_ARCHIVE
    assert(std::fread(buffer, 1, size, stdin) == (unsigned)size);
#endif
    return nullptr;
}

#ifndef DISC_ARCHIVE
unsigned char *unpackEntry(const unsigned char *archive, const ArchiveEntry *entry)
{
    assert(archive == scene.archive);
    void *buffer;
    resourcePool.allocate(&buffer, entry->size);
    if (entry == tesshuAssets[gameLanguage]) {
        *(int *)buffer = 540;
        auto *track = (Vec4 *)buffer + 1;
        for (int i = 0; i < 540 * 3; ++i)
            track[i] = {(float)i, 1, 2, 1};
    } else if (entry == &tesshuAssets[gameLanguage][2]) {
        ((unsigned *)buffer)[0] = 0x744c544d;
        ((unsigned *)buffer)[1] = 6;
        for (int i = 2; i < 8; ++i) {
            ((unsigned *)buffer)[i] = 16 * i;
            auto *header = (MotionHeader *)((unsigned char *)buffer + 16 * i);
            header->frames = 540;
        }
    }
    return (unsigned char *)buffer;
}
#endif

void prepareResource(int mode) { assert(!mode); }
int loadResultTexture(unsigned char *archive, ArchiveEntry *entry, int mode)
{
    assert(archive == scene.archive && entry == &tesshuAssets[gameLanguage][1] && !mode);
    return 0;
}
void uploadResultPage(void *page, int mode) { assert(mode == (page ? 10 : 0)); }
void selectStageLayers(int layer) { assert(layer == 28); }
Task *showGameOverMessage(int hero, int delay, unsigned char *done)
{
    assert(hero == Tesshu && delay == 400 && done == &scene.finished && !*done);
    return nullptr;
}
Task *createTask(TaskCallback fn, short priority, unsigned size, const char *name)
{
    Task *task;
    if (fn == loadTesshuScene) {
        assert(priority == 16 && size == sizeof(scene) && !std::strcmp(name, "Over3"));
        task = &scene;
    } else if (fn == updateCrow) {
        assert(priority == 32 && size == sizeof(Crow) && count < 5 && !std::strcmp(name, "Crow"));
        task = &birds[count++];
    } else {
        assert(fn == updateFeather && size == sizeof(feather) && !std::strcmp(name, "Feath"));
        task = &feather;
    }
    task->update = fn;
    return task;
}
void destroyTask(Task *task) { task->update = nullptr; ++deleted; }
void initStageDraw(StageDrawNode *node, StageMesh *mesh, int alternate)
{
    assert(node == (mesh == areaMeshes ? &scene.background : &scene.grass) && !alternate);
}
void resetAreaDraws() { submitted = 0; }
int submitModelNode(ModelDrawNode *node, int mode)
{
    assert(node == (submitted++ ? &scene.grass : &scene.background) && !mode);
    return 1;
}
void drawDirectionalEffect(int id, float level, Vec4 *p, int useCamera)
{
    assert(id == 1 && p->x == -2390 && p->y == -2274 && p->z == 8600 && useCamera);
    strength = level;
    ++skies;
}
int playMusic(unsigned short id) { assert(id == 29); return ++music; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(id == 39 && channel >= 1 && channel <= 2 && left == MaxVolume && left == right);
    return 1;
}
void startFade(int frames, FadeMode mode) { assert(frames == (mode == ToBlack ? 140 : 15)); fading = frames; }
int fadeComplete() { return 1; }
template <> MessageWindow *openMessageWindow<ExitPrompt>(const WindowLayout *layout, int *ready)
{
    assert(!*ready && layout->height == 112 && layout->x == 48);
    promptReady = ready;
    return &prompt;
}
void closeMessageWindow(MessageWindow *window) { assert(window == &prompt && !*promptReady); }

int loadActorModel(ModelLighting *, int id, int option)
{
    assert(id == 80 && !option);
    ++models;
    return 1;
}
void releaseActorModel(ModelLighting *) { --models; }
void initLegacyItem(ModelLighting *item, const int *ptr, unsigned variant, int id, signed char mode)
{
    assert(item == &feather.model && ptr == (int *)feather.mesh && !variant && id == 492 && mode == 1);
}
void releaseLegacyModel(ModelLighting *item) { assert(item == &feather.model); }
void attachModel(ModelLighting *item, ModelLighting *parent, int joint, int mode)
{
    assert(item == &feather.model && parent == &feather.crow && joint == 5 && !mode);
    ++attached;
}
void initExternalMotion(ModelLighting *actor, unsigned char *bank, unsigned index)
{
    assert(bank == scene.motion && (index == 0 || (index >= 2 && index <= 7)));
    assert(((unsigned *)bank)[0] == 0xf44c544d && ((unsigned *)bank)[1] == 6);
    assert(actor == (index == 0 ? &feather.model : index == 7 ? &feather.crow : &birds[index - 2].model));
    if (index) {
        unsigned offset = ((unsigned *)bank)[index];
        assert(offset <= tesshuAssets[gameLanguage][2].size - sizeof(MotionHeader));
        const auto *header = (const MotionHeader *)(bank + offset);
        assert(header->frames == 540);
        actor->lastFrame = header->frames;
    }
    ++calls;
}
int advanceModelAnimation(ModelLighting *actor)
{
    if (actor == &feather.crow) {
        const Vec4 *positions = (Vec4 *)scene.camera + 1 + 1080;
        assert(actor->frame < 540);
        assert(!std::memcmp(&actor->position, positions + actor->frame, sizeof(Vec4)));
    }
    // Model playback is stubbed at one step per host tick.
    if (++actor->frame == actor->lastFrame)
        actor->motionFlags |= ReachedLastFrame;
    ++animated;
    return 1;
}
int drawActorModel(ModelLighting *actor, int mode)
{
    assert(mode == 2 && actor != &feather.crow && actor->motionFlags & HoldFinalFrame);
    ++drawn;
    return 1;
}
void updateModelBounds(ModelLighting *item) { assert(item == &feather.model); }
int drawModel(ModelLighting *item, int mode) { assert(item == &feather.model && mode == 2); ++drawn; return 1; }

static void tick(unsigned buttons = 0)
{
    pressedButtons[0] = buttons;
    scene.update(&scene);
    for (auto &bird : birds)
        if (bird.update)
            bird.update(&bird);
    if (feather.update)
        feather.update(&feather);
}

static void run(bool retry, bool early = false)
{
    scene = {};
    feather = {};
    for (auto &bird : birds)
        bird = {};
    result = count = deleted = opened = skies = music = calls = attached = animated = drawn = 0;
    gameFlags = 0x1800000;
    assert(startTesshuScene(&result) == &scene);
    tick();
    assert(scene.step == 1 && !count && loaded == &scene.loaded && allocations == 1);
    *loaded = 1;
    tick();
    assert(count == 5 && models == 6 && scene.step == 2 && scene.frames == 540);
    assert(tesshuAssets[gameLanguage][0].size == 16 + 3 * 540 * sizeof(Vec4));
    assert(!scene.archive && camera.focalLength == 800 && allocations == 4);
    for (int i = 0; i < 12 && scene.update == loadTesshuScene; ++i)
        tick();
    assert(scene.update == updateTesshuScene && !gameFlags && fading == 15 && opened == 4);
    assert(attached == 1 && calls == 7 && !scene.step);
    for (int i = 0; i < 5; ++i) {
        assert(birds[i].track == 2u + i);
        assert(!std::memcmp(&birds[i].model.position, crowPositions + i + 2, sizeof(Vec4)));
    }

    if (early) {
        tick(Start);
        assert(scene.step == 2 && models == 6);
        tick();
        tick();
        assert(scene.finished && !deleted);
        tick();
        assert(result == 2 && deleted == 7 && !models && !allocations);
        return;
    }
    auto *track = (Vec4 *)scene.camera + 1;
    assert(scene.eyes == track && scene.targets == track + 540);
    assert(feather.positions > track + 1080 && feather.positions < track + 1620);
    const int preRoll = feather.positions - (track + 1080);
    // Child tasks already advance while the two stage meshes load.
    for (int i = 0; i < 601; ++i) {
        tick();
        assert(submitted == 2 && music == 1 && scene.step == 1);
        if (i < 540) {
            assert(!std::memcmp(&camera.eye, track + i, sizeof(Vec4)));
            assert(!std::memcmp(&camera.target, track + i + 540, sizeof(Vec4)));
        }
        if (i < 540 - preRoll)
            assert(!std::memcmp(&feather.crow.position, track + i + 1080 + preRoll, sizeof(Vec4)));
        if (!i)
            assert(strength == 0.68f);
    }
    assert(scene.lightFrame == 600 && strength == 2 && !scene.frames && skies == 601);
    assert(deleted == 6 && !models && drawn == 6 * 540 && animated == 7 * 540);
    tick(cancelButton);
    assert(scene.step == 100 && !*promptReady);
    *promptReady = 1;
    tick();
    assert(scene.step == 101);
    tick(retry ? cancelButton : confirmButton);
    assert(scene.step == (retry ? 102u : 103u) && !*promptReady);
    *promptReady = 1;
    tick();
    if (retry) {
        assert(scene.step == 1 && !scene.choice);
        tick(Start);
    }
    assert(scene.step == 2 && fading == 140 && !scene.finished);
    tick();
    tick();
    assert(scene.finished && !result && scene.step == 4);
    tick();
    assert(result == (retry ? 2 : 1) && !scene.update);
    assert(deleted == 7 && !models && !allocations);
}

int main(int argc, char **argv)
{
#ifdef DISC_ARCHIVE
    assert(argc == 2);
    gameLanguage = std::atoi(argv[1]);
    run(gameLanguage == 1);
#else
    run(true, true);
    run(false);
    gameLanguage = 1;
    run(true);
#endif
}
