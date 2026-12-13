#include "../../src/results/result_task.h"
#include "audio.h"
#include "fade.h"
#include "game_over.h"
#include "input.h"
#include "message_window.h"
#include "model_motion.h"
#include "resource.h"
#include "rikimaru_scene.h"
#include "texture_cache.h"
#include <cassert>
#include <cmath>
#include <cstring>

BlockPool resourcePool;
TextureCache textureCache;
unsigned short gameLanguage;
unsigned stageSignals, gameFlags, pressedButtons[2], confirmButton = ButtonA, cancelButton = ButtonB;
static Camera camera;
Camera *primaryCamera = &camera;
static RikimaruScene scene;
static RikimaruCamera shot;
static RikimaruBackdrop bg;
static int allocations, models, music, effects, groups, released, reads, pages, result, frames, drawn;
static signed char *loadDone;
static MessageWindow prompt;
static int *promptReady;

TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
int TextureCache::loadGroup(const char *path, int mode)
{
    if (mode == -1)
        assert(!std::strcmp(path, "gameover1.con"));
    else {
        assert(!std::strcmp(path, "gameover_riki_E.con") && mode == 0x200000);
        if (!groups++)
            return 0;
    }
    return 1;
}
void TextureCache::releaseGroup(const char *path)
{
    assert(!std::strcmp(path, released++ ? "gameover1_E.con" : "gameover_riki_E.con"));
}
void BlockPool::allocate(PoolAddress *p, unsigned size)
{
    assert(!(size & 2047) && size);
    *p = new unsigned char[size]();
    ++allocations;
}
void BlockPool::release(PoolAddress *p)
{
    assert(*p);
    delete[] (unsigned char *)*p;
    *p = 0;
    --allocations;
}
void prepareResource(int mode) { assert(!mode); }
int readResourceFile(const char *path, void *buffer, int size, signed char *done)
{
    auto &file = rikimaruFiles[gameLanguage + 2];
    assert(path == file.path && buffer == scene.archive && size == ((file.size + 2047) & ~2047u));
    assert(!*done && allocations == 3);
    loadDone = done;
    return ++reads == 2;
}
int loadResultTexture(unsigned char *archive, ArchiveEntry *entry, int mode)
{
    assert(archive == scene.archive && entry == &rikimaruAssets[gameLanguage][pages]);
    assert(mode == !pages);
    ++pages;
    return 0;
}
void uploadResultPage(void *page, int mode) { assert(!page && !mode); }
Task *createTask(TaskCallback fn, short priority, unsigned size, const char *name)
{
    Task *task;
    if (fn == updateRikimaruScene) {
        assert(priority == 5 && size == sizeof(scene) && !std::strcmp(name, "GamOvr"));
        task = &scene;
    } else if (fn == moveRikimaruCamera) {
        assert(priority == 128 && size == sizeof(shot) && !std::strcmp(name, "G1cam"));
        task = &shot;
    } else {
        assert(fn == updateRikimaruBackdrop && priority == 16 && size == sizeof(bg));
        assert(!std::strcmp(name, "GovrBG"));
        task = &bg;
    }
    task->update = fn;
    return task;
}
void destroyTask(Task *task) { task->update = 0; }
Task *showGameOverMessage(int hero, int delay, unsigned char *finished)
{
    assert(hero == Rikimaru && delay == 200 && finished == &scene.finished && !*finished);
    return nullptr;
}
LeafVortex *createLeafVortex(const Vec4 *target, unsigned char *done, int index)
{
    assert(target == &shot.target && done == &scene.finished && index == effects++);
    return nullptr;
}
LeafFall *createLeafFall(const Vec4 *target, unsigned char *done)
{
    assert(target == &shot.target && done == &scene.finished && effects++ == 3);
    return nullptr;
}
int startSceneSmoke(const Vec4 *anchor, const Vec4 *offset, SceneSmoke *out, int unused)
{
    assert(anchor == &shot.start && offset == &scene.offset && out == &scene.smoke && !unused);
    ++effects;
    return 1;
}
void initLegacyItem(ModelLighting *model, const int *ptr, unsigned variant, int id, signed char mode)
{
    assert(model == &bg.model && ptr == (int *)scene.model && !variant && id == 489 && mode == 1);
    ++models;
}
void initBaseMotion(ModelLighting *model, unsigned offset) { assert(model == &bg.model && !offset); }
void releaseLegacyModel(ModelLighting *actor) { assert(actor == &bg.model); --models; }
int advanceModelAnimation(ModelLighting *actor) { assert(actor == &bg.model); ++frames; return 1; }
void updateModelBounds(ModelLighting *actor) { assert(actor == &bg.model); }
int drawModel(ModelLighting *actor, int mode) { assert(actor == &bg.model && !mode); return ++drawn; }
int playMusic(unsigned short track) { assert(track == 5); return ++music; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(id == 39 && (channel == 1 || channel == 2) && left == MaxVolume && right == left);
    return 1;
}
void startFade(int duration, FadeMode mode) { assert(duration == (mode == ToBlack ? 140 : 120)); }
int fadeComplete() { return 1; }
template <> MessageWindow *openMessageWindow<ExitPrompt>(const WindowLayout *layout, int *ready)
{
    assert(!*ready && layout->width == 544);
    promptReady = ready;
    return &prompt;
}
void closeMessageWindow(MessageWindow *window) { assert(window == &prompt && !*promptReady); }

static void tick(unsigned input = 0)
{
    pressedButtons[0] = input;
    scene.update(&scene);
    if (bg.update)
        bg.update(&bg);
    if (shot.update)
        shot.update(&shot);
}

static void start()
{
    scene = {};
    shot = {};
    bg = {};
    gameFlags = 0x1800000;
    stageSignals = EndStage;
    music = effects = groups = released = reads = pages = result = frames = drawn = 0;
    assert(startRikimaruScene(&result) == &scene);
    for (int i = 0; i < 12; ++i)
        tick();
    assert(scene.step == 8 && !scene.loaded && reads == 2 && groups == 2 && !pages);
    *loadDone = 1;
    for (int i = 0; i < 5; ++i)
        tick();
    assert(scene.step == 30 && !stageSignals && !gameFlags && effects == 5);
    assert(pages == 3 && models == 1 && scene.musicDelay == 60 && shot.step == 1);
    assert(shot.eye.y == -90 && shot.speed == 0.1f && shot.center.z == -136);
}

static void finish(int expected)
{
    for (int i = 0; scene.update && i < 10; ++i)
        tick();
    assert(result == expected && scene.finished && stageSignals == EndStage);
    assert(!scene.update && !shot.update && !bg.update && !models && !allocations && released == 2);
}

static void checkArc()
{
    for (int i = 0; i < 60; ++i)
        tick();
    assert(!music && !scene.musicDelay && frames == drawn);
    tick();
    assert(music == 1 && scene.step == 31);
    bg.alternate(&bg);
    assert(drawn == frames + 1);
    for (int i = 0; i < 1500 && shot.step == 1; ++i) {
        float previous = camera.eye.z;
        tick();
        assert(camera.eye.x == 12 && camera.eye.z <= previous && camera.target.y == -83);
    }
    assert(shot.step == 2 && shot.speed < 0.1f);
    assert(std::fabs(camera.eye.y - shot.end.y) < 1 && std::fabs(camera.eye.z - shot.end.z) < 1);
}

int main()
{
    start();
    tick(Start);
    assert(scene.step == 40 && !music);
    finish(2);
    for (gameLanguage = 1; gameLanguage < 3; ++gameLanguage) {
        start();
        checkArc();
        tick(cancelButton);
        assert(scene.step == 100);
        *promptReady = 1;
        tick();
        tick(gameLanguage == 1 ? confirmButton : cancelButton);
        assert(!*promptReady);
        *promptReady = 1;
        tick();
        if (gameLanguage == 2) {
            assert(scene.step == 31);
            tick(Start);
        }
        finish(gameLanguage);
    }
}
