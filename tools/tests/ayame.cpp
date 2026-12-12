#include "ayame_scene.h"
#include "game_over.h"
#include "game_state.h"
#include "input.h"
#include "effect_queue.h"
#include "model_motion.h"
#include "model_draw.h"
#include "texture_cache.h"
#include "view.h"
#include "audio.h"
#include "fade.h"
#include "message_window.h"
#include <cassert>
#include <initializer_list>
#include <cmath>
#include <cstring>
#include "pause.h"
#include "screen.h"
#include "stage.h"
#include "camera_control.h"

static Camera camera;
Camera *primaryCamera = &camera;
unsigned heldButtons[2], pressedButtons[2], releasedButtons[2];
unsigned confirmButton = ButtonA, cancelButton = ButtonB;
short currentStage;
unsigned menuButtons[2], inputCodes, recentStickButtons[2], stickHistory[2][6], controlLocks;
Actor *playerActors[2];
CameraController *cameraControllers[2];
static int cameraResets;
void resetCameraController(CameraController *control, const Vec4 *pos, float heading, int mode)
{
    assert(control == cameraControllers[0] && heading == 1.25f && !mode && pos->x == 10);
    ++cameraResets;
}

void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
static int textures, models, draws, music, sound, fade;
static unsigned char *messageDone;

TextureCache textureCache;
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
int TextureCache::loadGroup(const char *path, int mode)
{
    assert(mode == 0x200000 && textures < 2);
    assert(!std::strcmp(path, textures ? "gameover_aya_E.con" : "gameover2.con"));
    ++textures;
    return 1;
}
void TextureCache::releaseGroup(const char *path)
{
    assert(textures && !std::strcmp(path, textures == 2 ? "gameover2.con" : "gameover_aya_E.con"));
    --textures;
}

void startFade(int frames, FadeMode mode)
{
    assert((mode == ToBlack && frames == 140) || (mode == FromBlack && frames == 20));
    fade = frames;
}
int fadeComplete() { return !fade; }
int playMusic(unsigned short track) { assert(track == 30); return ++music; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert((id == 38 || id == 39) && left == 0x3fff && right == 0x3fff);
    sound = channel;
    return 1;
}

void resetLights() {}
void loadStageLighting(int stage) { assert(stage == 32); }
Task *showGameOverMessage(int character, int delay, unsigned char *done)
{
    assert(character == Ayame && delay == 230 && !*done);
    messageDone = done;
    return nullptr;
}
void initLegacyItem(ModelLighting *, const int *offset, unsigned variant, int file, signed char mode)
{
    assert(!offset && !variant && file == 490 && !mode);
    ++models;
}
void initBaseMotion(ModelLighting *, unsigned offset) { assert(!offset); }
void releaseLegacyModel(ModelLighting *) { assert(models); --models; }
int advanceModelAnimation(ModelLighting *model) { model->transform = identity; return 0; }
void setJointMatrices(ModelLighting *model) { assert(model->transform.rows[0].x == 12); }
int drawModel(ModelLighting *model, int mode)
{
    assert(mode == 0x1002 && model->nearest[0] == 1 && model->nearest[1] == 2);
    assert(!std::memcmp(&model->origin, &model->position, sizeof(Vec4)));
    assert(model->position.w == 1 && std::isfinite(model->position.y));
    ++draws;
    return 0;
}

float apiDot3(const ApiVector3 *a, const ApiVector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}
ApiVector3 *apiNormalize3(ApiVector3 *out, const ApiVector3 *in)
{
    float len = std::sqrt(apiDot3(in, in));
    *out = len ? ApiVector3(in->x / len, in->y / len, in->z / len) : ApiVector3(0, 0, 0);
    return out;
}

static void tick(unsigned keys = 0)
{
    if (fade)
        --fade;
    pressedButtons[0] = keys;
    resetEffectQueue();
    drawQueue.count = 0;
    drawQueue.first = nullptr;
    runTasks(0);
}

static AyameScene *start(int *result)
{
    gameFlags = 0xffffffff;
    music = sound = draws = 0;
    AyameScene *scene = (AyameScene *)startAyameScene(result);
    for (int i = 0; i < 5; ++i)
        tick();
    assert(textures == 2 && !models && scene->step == 1);
    assert(messageDone == &scene->finished && scene->water->owner == scene);
    assert(gameFlags == 0xfe7fffff && fade == 20);
    assert(camera.target.y == -815 && camera.eye.y == -815);
    tick();
    assert(models == 5 && draws == 5 && !scene->flowers[0]);
    int paths[] = {0, 5, 7, 8, 9};
    for (int i = 0; i < 5; ++i) {
        Flower *f = scene->flowers[i + 1];
        assert(f->pathId == paths[i] && f->index == i && f->position.y == -970);
    }
    return scene;
}

static void finish(int *result, int expected)
{
    assert(fade == 140 && sound == (expected == 1 ? 2 : 1));
    for (int i = 0; i < 139; ++i) {
        tick();
        assert(!*messageDone && models == 5 && *result == 0);
    }
    tick();
    assert(*messageDone && textures == 2 && !effectCount[0]);
    tick();
    tick();
    assert(!models && textures == 2 && *result == 0);
    tick();
    assert(!textures && *result == expected);
    tick();
    assert(taskCount == 2);
}

static void checkLanding(AyameScene *scene)
{
    int frames[5] = {}, firstWave = 0, surface = 0;
    for (int frame = 2; frame <= 700; ++frame) {
        tick();
        assert(draws == frame * 5);
        if (!surface && camera.eye.y == -600 && camera.target.y == 0)
            surface = frame;
        for (int i = 0; i < 5; ++i) {
            Flower *f = scene->flowers[i + 1];
            if (f->update == followFlowerPath)
                assert(f->key <= flowerPathLengths[f->pathId]);
            if (f->update == floatFlower && f->step && !frames[i]) {
                assert(f->position.y == -20 && f->timer == 24);
                if (i == 1)
                    assert(std::fabs(f->position.x) > 128 || std::fabs(f->position.z) > 128);
                frames[i] = frame;
            }
        }
        if (scene->water->ripples[0].active && !firstWave)
            firstWave = frame;
    }
    const int expected[] = {442, 351, 468, 493, 521};
    for (int i = 0; i < 5; ++i)
        assert(frames[i] == expected[i]);
    // Flower 1 is outside the 64-cell splash area when it lands.
    assert(firstWave == 443 && surface == 237);
    assert(music == 1 && scene->step == 2 && effectCount[0] == 1024);
}

static void checkContact(AyameScene *scene)
{
    // Force a head-on encounter with a known midpoint.
    for (int i = 1; i <= 5; ++i) {
        Flower *f = scene->flowers[i];
        f->position.x = i * 60.0f;
        f->position.z = 0;
        f->contact = 0;
        f->step = 31;
        f->timer = 50;
    }
    Flower *a = scene->flowers[1], *b = scene->flowers[2];
    a->position.x = 0;
    b->position.x = 10;
    tick();
    assert(a->contact == 2 && b->contact == 1 && a->step == 50 && b->step == 50);
    a->step = b->step = 60;
    a->speed = b->speed = 24;
    a->phase = 0;
    b->phase = 3.14159265f;
    int before = taskCount;
    tick();
    assert(taskCount == before + 1 && a->phase == 180 && b->phase == 180);
    assert(a->position.x < 0 && b->position.x < 10);
    tick();
    assert(scene->splash.column == 33 && scene->splash.row == 32);
    assert(scene->splash.amplitude == 2.82f && !(scene->flags & RequestSplash));
}

void checkAyameScene()
{
    int result = 0;
    AyameScene *scene = start(&result);
    checkLanding(scene);
    checkContact(scene);
    tick(ButtonB | Start);
    assert(scene->step == 100 && messageWindowCount() == 1);
    int otherReady = 0;
    assert(!openMessageWindow<PausePrompt>(nullptr, &otherReady));
    for (int i = 1; i < 8; ++i) {
        assert(drawQueue.count == 9);
        assert(drawQueue.commands[0].textured[0].x == 304 - 32 * i);
        tick(ButtonA);
        assert(scene->step == 100);
    }
    assert(drawQueue.count == 10);
    const DrawCommand &center = drawQueue.commands[4];
    assert(center.texture == 264 && center.textured[0].x == 64 && center.textured[3].x == 576);
    assert(center.textured[0].y == 216 && center.textured[3].y == 296);
    assert(center.textured[1].u == 30.0f / 256.0f);
    assert(drawQueue.commands[9].texture == 115);
    tick();
    tick(ButtonB);
    assert(scene->step == 102 && !sound && drawQueue.count == 9);
    tick();
    assert(!messageWindowCount() && drawQueue.count == 9);
    tick();
    assert(scene->step == 2 && !drawQueue.count);
    tick(ButtonB);
    for (int i = 0; i < 8; ++i)
        tick();
    tick(ButtonA | ButtonB);
    assert(scene->step == 103 && !fade);
    tick();
    tick();
    finish(&result, 1);
    result = 0;
    start(&result);
    tick(Start);
    assert(!music);
    finish(&result, 2);
}

static void menuTick(unsigned direction, unsigned buttons)
{
    drawQueue.count = 0;
    drawQueue.first = nullptr;
    pressedButtons[0] = buttons;
    menuButtons[0] = direction;
    updatePauseMenu();
    runTasks(1);
}

static void checkCheckpoint(Actor &player)
{
    requestCheckpoint();
    player.lighting.position = {3, 4, 5, 1};
    player.areaLayer = 99;
    controlLocks = 1;
    saveCheckpoint();
    controlLocks = 0;
    for (unsigned flag : {0x200, 0x20, 0x400, 0x800000, 0x8000}) {
        player.stateFlags = flag;
        saveCheckpoint();
    }
    player.stateFlags = 0;
    player.lighting.position = {10, 20, 30, 1};
    player.lighting.rotation.y = 1.25f;
    player.areaLayer = 7;
    saveCheckpoint();
    player.lighting.position = {-1, -1, -1, 1};
    player.lighting.rotation.y = 0;
    player.areaLayer = 0;
    saveCheckpoint();
    gameFlags = SplitScreen;
    requestCheckpoint();
    restoreCheckpoint();
    assert(!cameraResets && !player.areaLayer);
    gameFlags = 0;
    saveCheckpoint();
    restoreCheckpoint();
    assert(cameraResets == 1 && player.areaLayer == 7 && player.lighting.rotation.y == 1.25f);
    for (Vec4 p : {player.lighting.position, player.lighting.origin, player.previousPosition,
                   player.stagePosition, player.position})
        assert(p.x == 10 && p.y == 20 && p.z == 30 && p.w == 1);
}

void checkPause()
{
    static Actor player;
    playerActors[0] = &player;
    closePauseMenu();
    gameFlags = SplitScreen;
    openPauseMenu();
    menuTick(Up, ButtonA);
    assert(!drawQueue.count && taskCount == 2);
    gameFlags = 0;
    currentStage = 26;
    openPauseMenu();
    menuTick(Up, ButtonA);
    assert(!drawQueue.count);
    currentStage = 17;
    openPauseMenu();
    inputCodes = FirstSkillMenu;
    menuTick(Up, ButtonA);
    assert(!drawQueue.count && pauseSelection == 2);
    inputCodes = 0;
    menuTick(Up, 0);
    assert(pauseSelection == 0 && drawQueue.count == 4);
    assert(drawQueue.commands[0].textured[0].color == 0x80808080);
    assert(drawQueue.commands[1].textured[0].color == 0x20202020);
    assert(drawQueue.commands[2].textured[0].color == 0x40808080);
    assert(drawQueue.commands[3].textured[0].x == 227);
    menuTick(Down, 0);
    assert(pauseSelection == 2);
    recentStickButtons[0] = ButtonA | ButtonY;
    for (auto &key : stickHistory[0])
        key = ButtonA;
    menuTick(0, ButtonA);
    assert((pressedButtons[0] & Start) && recentStickButtons[0] == ButtonY);
    for (auto key : stickHistory[0])
        assert(!key);
    closePauseMenu();
    for (int stage : {5, 28}) {
        currentStage = stage;
        openPauseMenu();
        menuTick(stage == 28 ? Up : Down, ButtonA);
        assert(messageWindowCount() == 1 && drawQueue.count == 13);
        for (int i = 1; i < 8; ++i)
            menuTick(0, 0);
        assert(drawQueue.count == 15 && drawQueue.commands[14].texture == 14);
        assert(drawQueue.commands[13].texture == (stage == 28 ? 49 : 14));
        assert(drawQueue.commands[1].texture == (stage == 28 ? 49 : 14));
        assert(drawQueue.commands[3].textured[0].x == (stage == 28 ? 127 : 227));
        menuTick(0, 0);
        menuTick(0, ButtonA);
        menuTick(0, 0);
        assert(!messageWindowCount() && !player.requests);
        menuTick(0, 0);
        assert(player.requests == (stage == 28 ? 0x201 : 0x101));
        assert(pressedButtons[0] & Start);
        player.requests = 0;
        closePauseMenu();
    }
    assert(taskCount == 2);
    checkCheckpoint(player);
}
