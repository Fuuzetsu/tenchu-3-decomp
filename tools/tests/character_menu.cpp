#include "effect_render.h"
#include "model_motion.h"
#include <initializer_list>
#include <cstdio>
#include <cstdlib>
#include "test_view.h"
#include "audio.h"
#include "block_pool.h"
#include "character.h"
#include "character_menu.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "packet_api.h"
#include "portrait_flame.h"
#include "resource.h"
#include "save.h"
#include "settings.h"
#include "stage_resources.h"
#include "texture_cache.h"
#include "view.h"
#include <cassert>
#include <cstring>

unsigned short gameLanguage, releaseLanguage, stageLayout;
unsigned stageSignals;
static Camera camera;
Camera *primaryCamera = &camera;
ViewState primaryView;
PacketCursor *packetCursor;
TextureCache textureCache;
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}

static CharacterMenu *menu;
static int loaded, released, pages, prepared, texture, drawn, channel, sound;
static int scenery, figures;
static bool musicReady, allowFade;
static unsigned char *ready;
static SpritePacket labels[7];

static Model actors[10];
ModelResource modelResources[ModelResourceCount];
unsigned displayFlags;
static int joints, submissions, releasedFigures, blends, gestures, actions, gear;
static unsigned char *discBank;
ApiQuaternion::ApiQuaternion() {}
Model::Model() { std::memset(this, 0, sizeof(*this)); }
Model::~Model() {}

// Exercise the external motion clock without meshes or a graphics device.
void Model::evaluateExternalBone(int) { assert(false); }
int updateModelPose(ModelLighting *model)
{
    auto *actor = model->instance;
    assert(actor && actor->externalBank && !actor->boneCount);
    model->lastFrame = actor->motionLength() - 1;
    actor->advanceExternalMotion();
    return !actor->blending;
}
int loadActorModel(ModelLighting *model, int id, int option)
{
    assert(!option && (id == 2 || id == 6 || id == 9));
    ++figures;
    model->modelId = id;
    model->instance = &actors[id];
    *model->instance = Model();
    model->instance->baseSpeed = 0.5f;
    return 1;
}
void releaseActorModel(ModelLighting *) { ++releasedFigures; }
int drawActorModel(ModelLighting *model, int mode)
{
    assert(mode == 2 && model->viewDetail[0] == 128 && model->viewDetail[1] == 128);
    ++submissions;
    return 1;
}
void playModelChannel(ModelLighting *, int channel, int sequence, int option)
{
    assert(!channel && !sequence && option == 1);
    ++gestures;
}
int blendModelChannel(ModelLighting *, int channel, int key, float duration)
{
    assert(key == (channel ? 6 : 4) && duration == 10);
    ++blends;
    return 1;
}
void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode)
{
    assert(!mode && (joint == 5 || joint == 7));
    if (model->modelId == 71)
        assert(parent->modelId == 2 && joint == 5);
    else
        assert(parent->modelId == 6);
    joints |= 1 << (joint + (parent->modelId == 2));
}

float randomUnit() { return .5f; }
int randomBelow(int limit) { return limit / 2; }
int musicState() { return MusicPlaying; }
int playMusic(unsigned short track) { assert(track == 10); return musicReady; }
int fadeMusic(unsigned short rate) { assert(rate == 550); return allowFade; }
void startFade(int, FadeMode) {}
int fadeComplete() { return allowFade; }
int playChannelEffect(unsigned short id, unsigned char slot, unsigned short left, unsigned short right)
{
    assert(left == 0x3fff && right == left);
    if (id == 41 || id == 57 || id == 62)
        ++actions;
    sound = id;
    channel = slot;
    return 1;
}

void prepareResource(int mode) { assert(!mode); }
FileReadTask *startFileRead(const char *path, void *buffer, int size, unsigned char *done)
{
    assert(buffer && buffer == menu->archive && !*done);
    assert(path == selectionFiles[gameLanguage].path && size == (int)selectionFiles[gameLanguage].size);
    assert(!std::strncmp(path, "\\TDATA\\SELCHR", 13));
    ready = done;
    return nullptr;
}

int TextureCache::loadGroup(const char *name, int mode)
{
    assert(mode == -1 && loaded < 2);
    assert(!std::strcmp(name, loaded ? "chr_sel_moji_E.con" : "charselect.con"));
    ++loaded;
    return 1;
}
void TextureCache::releaseGroup(const char *name)
{
    assert(!std::strcmp(name, released ? "chr_sel_effect_E.con" : "charselect.con"));
    ++released;
}
int loadResultTexture(unsigned char *archive, ArchiveEntry *entry, int mode)
{
    assert(!mode && archive == menu->archive && entry == &selectionPages[gameLanguage][pages]);
    return 30 + pages++;
}
void selectResultTexture(int slot, int mode)
{
    assert(!mode && slot == 29 + pages);
}
unsigned char *unpackEntry(const unsigned char *archive, const ArchiveEntry *entry)
{
    assert(archive == menu->archive && entry == &selectionPages[gameLanguage][7]);
    void *bank;
    resourcePool.allocate(&bank, entry->size);
    if (discBank) {
        std::memcpy(bank, discBank, entry->size);
    } else {
        // Frame counts from the KMTv headers. Include both Tesshu tracks
        // to exercise language and release-region choices independently.
        static const short lengths[] = {
            145, 119, 119, 29, 49, 69, 99, 99, 29, 49, 151, 119, 119, 31, 49, 151
        };
        auto *words = (unsigned *)bank;
        words[0] = 0x744c544d;
        words[1] = 16;
        for (int i = 0; i < 16; ++i) {
            words[i + 2] = 80 + i * sizeof(MotionHeader);
            auto *header = (MotionHeader *)((unsigned char *)bank + words[i + 2]);
            header->frames = lengths[i];
        }
    }
    return (unsigned char *)bank;
}
void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); ++prepared; }
PacketCursor *resetPacketBlend(PacketCursor *p) { drawn = 0; return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68); return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int slot) { texture = slot; return p; }
PacketCursor *packetState(PacketCursor *p, unsigned mode) { assert(!mode); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(sprite->flags == EnableBlend && sprite->texture == texture && drawn < 7);
    labels[drawn++] = *sprite;
    return p;
}

ApiMatrix *apiIdentity(ApiMatrix *out)
{
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            out->elements[i][j] = i == j;
    return out;
}
void subtractTextureQuad(int, unsigned) { assert(false); }
static int removed, pieces, redraws, flares;
void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    model->motionFlags = NoMotion;
    if (file == 71 || file == 73) {
        assert(!mode && !variant && (unsigned long)offset == (file == 71 ? 23920 : 131024));
        model->modelId = file;
        return;
    }
    const unsigned offsets[] = {0, 0x2690, 0x4d20, 0x60cc0, 0xae230, 0xae030};
    assert(file >= 493 && file <= 498 && mode == 1 && !variant);
    assert((unsigned long)offset == offsets[file - 493]);
    model->modelId = file;
    scenery |= 1 << (file - 493);
}
void initBaseMotion(ModelLighting *model, unsigned offset)
{
    if (model->modelId < 493)
        return;
    assert(!offset && model->ambientIndex == 1);
    int index = model->modelId - 493;
    int x = !menu->layout || index > 3 ? 0 : (index & 1) ? 60 : -60;
    assert(model->position.x == x && model->rotation.w == 1);
}
void updateModelBounds(ModelLighting *) {}
void releaseLegacyModel(ModelLighting *) { ++removed; }
int drawModel(ModelLighting *model, int mode)
{
    if (model->modelId < 493) {
        assert(mode == 0x1002);
        ++gear;
        return 1;
    }
    assert(model->modelId >= 493 && model->modelId <= 498);
    if (mode) {
        assert(mode == 2 && model->origin.x == model->position.x);
        pieces |= 1 << (model->modelId - 493);
    } else {
        ++redraws;
    }
    return 1;
}
void drawDirectionalEffect(int id, float strength, Vec4 *source, int fromCamera)
{
    assert(menu->layout && !id && strength == 1 && source->x < 0 && !fromCamera);
    ++flares;
}

static void checkWave()
{
    for (int i : {0, 1, 10, 11, 12, 13, 20}) {
        auto *wave = startSelectionWave(nullptr, i, 12);
        assert(wave->index == (i < 10 ? i : i - 10) && wave->parameter == 12);
        assert(wave->verticesX == (i >= 10 && i < 20 ? 16 : 31) && wave->verticesY == 21);
        for (auto &p : wave->buffers)
            resourcePool.allocate(&p, 64);
        runTasks(0);
        for (auto p : wave->buffers)
            assert(!p);
        runTasks(0);
        assert(taskCount == 2);
    }
}
PortraitFlame *startPortraitFlame(const Vec4 *origin, float width, int count)
{
    auto *task = (PortraitFlame *)createTask(nullptr, 200, sizeof(PortraitFlame), "test");
    task->origin = *origin;
    task->width = width;
    task->count = count;
    return task;
}
PortraitFlame *startPortraitHaze(const Vec4 *origin, float width, int count)
{
    return startPortraitFlame(origin, width, count);
}

static void frame(unsigned button = 0, unsigned stick = 0)
{
    pressedButtons[0] = button;
    stickPressed[0] = stick;
    resetEffectQueue();
    ++frameTimers[UnpausedFrames];
    runTasks(0);
}

static void checkMenu(bool unlocked, int target)
{
    unsigned result = 0;
    loaded = released = pages = prepared = drawn = 0;
    scenery = figures = removed = pieces = redraws = flares = 0;
    selectionWaveColor = 0;
    joints = submissions = releasedFigures = blends = gestures = actions = gear = 0;
    ready = nullptr;
    musicReady = allowFade = false;
    stageLayout = 99;
    progress.unlocks = unlocked ? 4 : 0;
    int layout = unlocked ? 1 : gameLanguage ? 2 : 0;
    menu = openCharacterSelection(&result, 0);
    assert(menu->layout == layout && menu->wind == stageWind && stageWind->period == 3000);
    frame();
    frame();
    assert(menu->phase == 1 && ready && !loaded && (gameFlags & 0x1000000));
    *ready = 1;
    frame();
    assert(!menu->archive && *(unsigned *)menu->motion == 0xf44c544d && pages == 5 && loaded == 2);
    assert(!(gameFlags & 0x1800000) && menu->phase == 2);
    frame();
    assert(menu->update == updateCharacterMenu && selectionWaveColor == 0x808080);
    assert(ambientColors[1].y == 0.319f && prepared == (releaseLanguage ? 11 : 14));
    frame();
    assert(camera.focalLength == 800 && camera.eye.y == -134.22202f);
    assert(scenery == (layout ? 31 : 63));
    Light saved[17];
    std::memcpy(saved, lights, sizeof(saved));
    frame();
    assert(menu->timer == 20 && menu->visible == 0x30);
    for (int i = 0; i < 23; ++i)
        frame();
    assert(menu->phase == 3 && menu->signals == 1 && !drawn);
    assert(!std::memcmp(saved, lights, sizeof(saved)));
    assert(figures == (layout ? 3 : 2) && gestures == figures && joints == 0xe0);
    assert(menu->figures[0]->model.position.x == 180 && menu->figures[1]->model.position.x == -180);
    for (int i = 0; i < 19; ++i)
        frame();
    assert(menu->signals == 3 && submissions == 40);
    frame();
    frame();
    assert(menu->phase == 5 && sound == 39);
    musicReady = true;
    frame();
    frame();
    assert(menu->phase == 100 && drawn == (unlocked ? 7 : 6));
    frame();
    assert(pieces == scenery && menu->lightScale == 1 && effectCount[0] == 1);
    assert(effectWordCount[0] == 50 && effectWords[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
    assert(effectWords[3].bits == 232 && effectWords[5].bits == 28);
    assert(effectWords[22].scalar == -76 && effectWords[23].scalar == -96);
    assert(effectWords[25].scalar == 1 && effectWords[26].bits == 0xd0766b67);
    runTasks(1);
    assert(redraws == (layout ? 5 : 6));
    assert(menu->flame->count == (releaseLanguage ? 300 : 205));
    assert(menu->haze->count == (releaseLanguage ? 20 : 15));
    assert(labels[drawn - 2].rgba == selectedColors[1]);
    assert(labels[drawn - 2].corners[0].x == (1728 + (releaseLanguage ? 48 : 80)) * 16);
    for (int i = 0; i < 80; ++i)
        frame();
    assert(menu->figures[0]->playing == FocusPose && menu->figures[0]->blendFrames == 8);
    assert(menu->figures[1]->playing == RestPose);
    frame(0, Right);
    assert(menu->cursor == (unlocked ? 1 : 2) && sound == 38);
    assert(effectCount[0] == (unlocked ? 0 : 1));
    frame(Right);
    assert(effectCount[0] == 1 && effectWords[22].scalar == 288);
    assert(menu->cursor == 2 && menu->pose[Ayame] == 2 && menu->lightSets[3][0] == 4);
    frame(Left);
    frame(Left);
    if (target == Ayame || target == Tesshu)
        frame(Right);
    if (target == Ayame && unlocked)
        frame(Right);
    frame(target < 0 ? ButtonB : ButtonA);
    frame();
    assert(stageLayout == 99 && menu->phase == (target < 0 ? 800 : 700));
    allowFade = true;
    frame();
    if (target >= 0) {
        assert(stageLayout == target && menu->pose[target] == 4 && menu->phase == 701);
        auto *actor = menu->figures[target];
        auto *mesh = actor->model.instance;
        int index = target == Rikimaru ? 2 : target == Ayame ? 7 : releaseLanguage ? 12 : 17;
        assert(mesh->motionIndex == index - 2 && blends == 2);
        assert(mesh->animation == menu->motion + ((unsigned *)menu->motion)[index]);
        int show = target == Rikimaru ? 35 : target == Ayame ? 10 : 20;
        assert(!gear);
        for (int n = 0; n < 40 && actor->model.motionFrame < show; ++n) {
            assert(!actor->showEquipment && !(menu->signals & ConfirmationComplete));
            frame();
        }
        assert(actor->showEquipment && gear == (target == Rikimaru ? 1 : target == Ayame ? 2 : 0));
        for (int n = 0; n < 155 && !(menu->signals & 8); ++n)
            frame();
        assert(menu->signals & 8);
        assert(actor->model.motionFrame == mesh->frameCount - 1);
        assert(actions == (target == Rikimaru ? 2 : target == Ayame ? 4 : 0));
    }
    for (int i = 0; !result && i < 24; ++i)
        frame();
    assert(releasedFigures == figures && removed == (layout ? 8 : 9) && !!flares == !!layout);
    assert(result == (target < 0 ? 1u : 2u) && released == 2 && !stageWind);
    frame();
    assert(taskCount == 2);
}

int main(int argc, char **argv)
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initView();
    checkWave();
    confirmButton = ButtonA;
    cancelButton = ButtonB;
    primaryView.viewProjection.rows[3].w = 1;
    if (argc == 2) {
        gameLanguage = releaseLanguage = std::atoi(argv[1]);
        assert(gameLanguage <= French);
        int size = selectionPages[gameLanguage][7].size;
        discBank = new unsigned char[size];
        assert(std::fread(discBank, 1, size, stdin) == (unsigned)size);
        for (int i = 0; i < 3; ++i)
            checkMenu(true, i);
        delete[] discBank;
        return 0;
    }
    for (gameLanguage = 0; gameLanguage < 6; ++gameLanguage) {
        for (releaseLanguage = 0; releaseLanguage <= 1; ++releaseLanguage) {
            checkMenu(false, -1);
            checkMenu(false, Ayame);
            checkMenu(true, Rikimaru);
            checkMenu(true, Tesshu);
            checkMenu(true, Ayame);
        }
    }
    sound = 0;
    frameTimers[UnpausedFrames] = -2;
    delaySelectionSound(nullptr, 57, 3, 3);
    frame();
    frame();
    assert(!sound);
    frame();
    assert(sound == 57 && channel == 3);
}
