#include "audio.h"
#include "block_pool.h"
#include "fade.h"
#include "options.h"
#include "packet_api.h"
#include "save_task.h"
#include "screen.h"
#include "settings.h"
#include "texture_cache.h"
#include <cassert>
#include <cstring>

unsigned repeatButtons[2], sharedPressed, sharedButtons, sharedStickPressed, sharedStickButtons, sharedMenuButtons;
unsigned confirmButton = ButtonA, cancelButton = ButtonB;
unsigned short gameLanguage, releaseLanguage;
int playerPort[2];
SaveData gameSave;
GameProgress progress;
Task *activeSaveTask;
TextureCache textureCache;
PacketCursor *packetCursor;
static SpritePacket buffer;
SpritePacket *spriteBuffer = &buffer;

static int result, attempts, releases, sounds, lastSound, lastChannel, sprites, uploads, motorStops;
static int fades, frames, saves, loads, applied, regional, lastTexture;
static bool fadeDone;
static FadeMode direction;
static OptionsTask *menu;

TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
int TextureCache::loadGroup(const char *path, int mode)
{
    assert(!std::strcmp(path, "option_E.con") && mode == 0x200000);
    return ++attempts >= 2;
}
void TextureCache::releaseGroup(const char *path)
{
    assert(!std::strcmp(path, "option_E.con"));
    ++releases;
}
void beginResultTextures() {}
void uploadResultPage(void *, int mode) { assert(!mode); ++uploads; }
void prepareSprite(SpritePacket *, int count) { assert(count == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int id) { lastTexture = id; return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b) { assert(a == 1 && b == 1); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned value) { assert(value == 0); return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68 || mode == 66); return p; }
PacketCursor *passPacket(PacketCursor *p, unsigned value) { assert(!value || value == 0x1ff3); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(lastTexture == sprite->texture);
    ++sprites;
    return p;
}
void selectPrimaryController() { playerPort[0] = 1; playerPort[1] = 0; }
void forceVibration(int player, short small, short large, int count)
{
    assert(player >= 0 && player <= 1 && !small && !large && !count);
    ++motorStops;
}
void finishFade(FadeMode mode) { direction = mode; }
void startFade(int count, FadeMode mode) { ++fades; frames = count; direction = mode; }
int fadeComplete() { return fadeDone; }
int fadeMusic(unsigned short rate) { assert(rate == 1100); return 1; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(left == right && left == 0x3fff);
    lastSound = id;
    lastChannel = channel;
    return ++sounds;
}
void beginSave(signed char confirm) { assert(!confirm); ++saves; activeSaveTask = menu; }
void beginLoad(signed char confirm) { assert(!confirm); ++loads; activeSaveTask = menu; }
void applySettings() { ++applied; }
void applyRegionalEffects() { ++regional; }
void runMissionRanks(void *) { assert(false); }
void runSoundOptions(void *) { assert(false); }
void runControlOptions(void *) { assert(false); }
void runSkillList(void *) { assert(false); }

static void tick(unsigned press = 0, unsigned move = 0)
{
    sharedPressed = sharedButtons = press;
    sharedMenuButtons = sharedStickPressed = sharedStickButtons = move;
    runTasks(0);
}

static void waitFor(TaskCallback run, int phase)
{
    for (int i = 0; i < 60; ++i) {
        if (menu->update == run && menu->phase == phase)
            return;
        tick();
    }
    assert(false);
}

static void openMenu(int language)
{
    gameLanguage = releaseLanguage = language;
    attempts = result = uploads = 0;
    fadeDone = true;
    menu = openOptions(&result);
    assert(menu->priority == 30000 && menu->update == loadOptions);
    tick();
    assert(attempts == 1 && menu->archive && menu->phase == 1 && direction == ToBlack);
    tick();
    assert(attempts == 2 && !menu->archive && taskCount == 4 && frames == 15 && direction == FromBlack);
    assert(menu->update == enterOptionPage && menu->cursor == 0 && menu->column == -1);
    auto *back = (OptionsBackground *)taskHead->next;
    assert(back->priority == 29900 && back->menu == menu);
    sprites = 0;
    tick();
    assert(menu->layout == (language == Japanese ? japaneseOptionArt : localizedOptionArt));
    assert(sprites == 19 && uploads == 4 && back->scroll == 4095 && menu->frames == 16);
    for (int i = 0; i < 16; ++i)
        tick();
    assert(menu->update == (language == Japanese ? runJapaneseOptions : runLocalizedOptions));
    assert(menu->phase == 0 && menu->art.sprites[2].rgba == 0x80808080);
    for (int i = 0; i < 4; ++i)
        tick();
    assert(menu->phase == 2 && menu->alpha == 128);
}

static void closeMenu()
{
    int before = releases;
    tick(Back);
    assert(lastSound == 52 && menu->phase == 100);
    tick();
    assert(result == 1 && releases == before + 1 && direction == ToBlack && frames == 30);
    tick();
    tick();
    assert(taskCount == 2);
}

static void checkOptions()
{
    openMenu(English);
    tick(0, Up);
    assert(menu->cursor == 7);
    tick(0, Down);
    tick(0, Down);
    tick(ButtonA);
    tick(0, Left);
    assert(menu->difficulty == 2 && !gameSave.difficulty && lastSound == 22);
    tick(ButtonB);
    assert(!menu->difficulty && menu->phase == 2);
    tick(ButtonA);
    tick(Right);
    tick(ButtonA);
    assert(gameSave.difficulty == 1 && lastSound == 39);
    for (int i = 0; i < 3; ++i)
        tick(0, Down);
    tick(ButtonA);
    tick(0, Right);
    tick(ButtonA);
    assert(gameSave.settings[0] == 1);
    tick(0, Down);
    tick(ButtonA);
    assert(menu->page == 8 && playerPort[0] == 1);
    tick();
    assert(menu->update == leaveOptionPage);
    for (int i = 0; i < 9; ++i)
        tick();
    assert(menu->update == enterOptionPage && menu->column == -1);
    waitFor(runSaveOptions, 2);
    tick(0, Up);
    tick(ButtonA);
    tick(Left);
    assert(menu->autoSave && !gameSave.settings[1]);
    tick(ButtonB);
    assert(!menu->autoSave && !gameSave.settings[1]);
    tick(ButtonA);
    tick(Right);
    tick(ButtonA);
    assert(gameSave.settings[1] == 1 && menu->row == 2);
    for (int i = 0; i < 2; ++i) {
        tick(0, Down);
        tick(ButtonA);
        assert(menu->page == 11 && menu->row == i);
        waitFor(runOptionTransfer, 1);
        assert(saves == 1 && loads == i && activeSaveTask == menu);
        tick();
        assert(menu->phase == 1);
        activeSaveTask = nullptr;
        tick();
        assert(menu->phase == 2);
        tick();
        assert(menu->page == 10 && applied == i);
        waitFor(runSaveOptions, 2);
    }
    tick(Back);
    assert(motorStops == 2 && playerPort[0] == UnassignedPort && playerPort[1] == UnassignedPort);
    waitFor(runLocalizedOptions, 2);
    assert(menu->cursor == 5);
    tick(0, Down);
    tick(ButtonA);
    tick();
    assert(menu->update == showBrightnessChart && frames == 20);
    fadeDone = false;
    tick();
    assert(menu->phase == 1 && lastTexture == 162 && frames == 10);
    fadeDone = true;
    tick();
    tick(Back);
    tick();
    assert(menu->update == enterOptionPage && direction == FromBlack && menu->page == 0);
    waitFor(runLocalizedOptions, 2);
    assert(menu->cursor == 6);
    closeMenu();

    openMenu(Japanese);
    tick(0, Up);
    assert(menu->cursor == 8);
    for (int i = 0; i < 3; ++i)
        tick(0, Down);
    tick(ButtonA);
    tick(0, Right);
    tick(ButtonA);
    assert(gameSave.settings[3] == 1 && regional == 1);
    closeMenu();
}

static void checkRepeat()
{
    for (int rate = 0; rate < 2; ++rate) {
        gameFlags = rate ? Timing50Hz : 0;
        int interval = rate ? 20 : 23;
        int before = sounds;
        startOptionSound(27, 23);
        for (int i = 0; i < interval; ++i)
            tick(Left);
        assert(sounds == before + 1 && lastChannel == 2 && lastSound == 27);
        tick(0, Right);
        assert(sounds == before + 2);
        tick();
        tick();
        assert(taskCount == 2);
    }
    gameFlags = 0;
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    checkOptions();
    checkRepeat();
}
