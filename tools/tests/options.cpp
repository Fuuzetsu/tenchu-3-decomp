#include "audio.h"
#include "audio_path.h"
#include "block_pool.h"
#include "fade.h"
#include "options.h"
#include "packet_api.h"
#include "save_task.h"
#include "screen.h"
#include "settings.h"
#include "texture_cache.h"
#include <cassert>
#include <cstddef>
#include <cstring>

static_assert(offsetof(SaveBuffer, data) + offsetof(SaveData, controls) == 32);
static_assert(sizeof(SaveData) == 0x434);
unsigned pressedButtons[2], stickPressed[2], menuButtons[2];
unsigned repeatButtons[2], sharedPressed, sharedButtons, sharedStickPressed, sharedStickButtons, sharedMenuButtons;
unsigned confirmButton = ButtonA, cancelButton = ButtonB;
unsigned short gameLanguage, releaseLanguage;
int playerPort[2];
SaveBuffer gameSave;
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
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68 || mode == 66 || mode == 0xaa); return p; }
PacketCursor *passPacket(PacketCursor *p, unsigned value)
{
    assert(!value || value == 0x1ff3 || value == (unsigned)(unsigned long)spriteBuffer);
    return p;
}

static SpritePacket recordTiles[8][20];
static int recordRows, tileCount[8], tileStart;
static bool captureRecords;
void finishPackets(PacketCursor *)
{
    assert(recordRows < 8);
    tileCount[recordRows] = sprites - tileStart;
    tileStart = sprites;
    ++recordRows;
}
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(lastTexture == sprite->texture);
    if (captureRecords && sprite == spriteBuffer) {
        // Only collect the rows after the page header and scroll arrows.
        if (tileStart < 0)
            tileStart = sprites + menu->count + (menu->row == 2 ? 0 : 2);
        if (recordRows < 8 && sprites >= tileStart && sprites - tileStart < 20)
            recordTiles[recordRows][sprites - tileStart] = *sprite;
    }
    ++sprites;
    return p;
}
void selectPrimaryController() { playerPort[0] = 1; playerPort[1] = 0; }
static int stoppedPorts, motorTime;
void stopVibration(int player) { stoppedPorts |= 1 << player; }
void forceVibration(int player, short small, short large, int count)
{
    if (count) {
        assert(!player && small == 1 && ((large == 100 && count == 10) || (large == 120 && count == 30)));
        motorTime = count;
        return;
    }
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
SaveData newGame;
GameAudio *gameAudio;
static int bankStep, restarts;
static bool closed;
TrackCache::TrackCache() {}
TrackCache::~TrackCache() {}
EffectSlot::EffectSlot() {}
ApiVector3::ApiVector3() {}
GameAudio::GameAudio() {}
void GameAudio::closeSceneBank() { assert(bankStep++ == 0); }
void GameAudio::closePlayerBanks() { assert(bankStep++ == 1); }
void GameAudio::closeStageBank() { assert(bankStep++ == 2); }
void GameAudio::clearBankCache() { assert(bankStep++ == 3); }
int closeMusic() { closed = true; return 1; }
int musicState() { return closed ? MusicIdle : MusicPlaying; }
int loadLoopingMusic(unsigned short track) { assert(track == 28 && closed); return 1; }
int playMusic(unsigned short track) { assert(track == 28); ++restarts; return 1; }

static void tick(unsigned press = 0, unsigned move = 0)
{
    pressedButtons[0] = sharedPressed = sharedButtons = press;
    menuButtons[0] = stickPressed[0] = sharedMenuButtons = sharedStickPressed = sharedStickButtons = move;
    recordRows = 0;
    tileStart = -1;
    captureRecords = menu && menu->update == runMissionRanks;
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
    menu = nullptr;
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
    assert(menu->difficulty == 2 && !gameSave.data.difficulty && lastSound == 22);
    tick(ButtonB);
    assert(!menu->difficulty && menu->phase == 2);
    tick(ButtonA);
    tick(Right);
    tick(ButtonA);
    assert(gameSave.data.difficulty == 1 && lastSound == 39);
    for (int i = 0; i < 3; ++i)
        tick(0, Down);
    tick(ButtonA);
    tick(0, Right);
    tick(ButtonA);
    assert(gameSave.data.settings[0] == 1);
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
    assert(menu->autoSave && !gameSave.data.settings[1]);
    tick(ButtonB);
    assert(!menu->autoSave && !gameSave.data.settings[1]);
    tick(ButtonA);
    tick(Right);
    tick(ButtonA);
    assert(gameSave.data.settings[1] == 1 && menu->row == 2);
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
    assert(gameSave.data.settings[3] == 1 && regional == 1);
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

static void checkSound()
{
    GameAudio audio;
    gameAudio = &audio;
    gameSave.data.musicVolume = 100;
    gameSave.data.effectsVolume = 0;
    newGame.musicVolume = 65;
    newGame.effectsVolume = 80;
    openMenu(English);
    tick(0, Down);
    tick(0, Down);
    tick(ButtonA);
    waitFor(runSoundOptions, 2);
    tick(Right);
    assert(gameSave.data.musicVolume == 100 && menu->art.sprites[8].corners[0].x == (soundOptionArt[8].x + 1728 + 176) * 16);
    tick(0, Left);
    assert(gameSave.data.musicVolume == 99);
    tick(ButtonA);
    assert(gameSave.data.musicVolume == 65);
    tick(0, Down);
    tick(Left);
    assert(menu->row == 1 && gameSave.data.effectsVolume == 0 && taskCount == 5 && lastSound == 27);
    tick(Right);
    assert(gameSave.data.effectsVolume == 1 && taskCount == 5);
    tick(ButtonA);
    tick();
    assert(gameSave.data.effectsVolume == 80 && taskCount == 4);
    tick(0, Down);
    tick(ButtonA);
    tick(Left);
    tick(ButtonA);
    assert(lastSound == 20 && menu->phase == 20 && menu->voice == 2 && !gameSave.data.voiceOption && !bankStep);
    gameSave.data.flags |= 1;
    tick(ButtonA);
    assert(bankStep == 4 && gameSave.data.voiceOption == 2 && menu->phase == 2);
    tick(0, Down);
    assert(menu->row == 0);

    // Exercise the retained output-mode path directly. Its row is skipped.
    menu->phase = 10;
    tick(Right);
    tick(ButtonA);
    assert(menu->phase == 11 && gameSave.data.settings[2] == 1);
    tick();
    assert(restarts == 1 && menu->phase == 2);
    tick(Back);
    waitFor(runLocalizedOptions, 2);
    assert(menu->cursor == 2);
    closeMenu();
    gameAudio = nullptr;
}

static void checkControls()
{
    for (int i = 0; i < 8; ++i)
        newGame.controls[1][i] = gameSave.data.controls[1][i] = i;
    openMenu(English);
    for (int i = 0; i < 3; ++i)
        tick(0, Down);
    tick(ButtonA);
    assert(controlArt[4].u == 166);
    waitFor(runControlOptions, 2);
    assert(playerPort[0] == 1 && menu->controlRow[0] == 0);
    tick(ButtonA);
    tick(0, Left);
    assert(menu->binding[0] == 7 && menu->controlMode[0] == 1);
    tick(Back);
    assert(!gameSave.data.controls[1][0] && !menu->controlMode[0]);
    tick(ButtonA);
    tick(0, Right);
    tick(ButtonA);
    assert(gameSave.data.controls[1][0] == 1 && gameSave.data.controls[1][1] == 0);
    assert(menu->art.sprites[27].corners[0].y == (controlArt[6].y / 2 + 1936) * 16);
    assert(!gameSave.data.controls[0][0]);

    for (int i = 0; i < 3; ++i)
        tick(0, Up);
    assert(menu->controlRow[0] == 8);
    tick(ButtonA);
    tick(0, Right);
    assert(menu->vibration[0] == 1 && !gameSave.data.vibration[1] && motorTime == 10);
    tick(ButtonA);
    assert(motorTime == 30 && gameSave.data.vibration[1] == 1);
    tick(0, Down);
    tick(ButtonA);
    tick(Left);
    tick(ButtonA);
    assert(gameSave.data.manualCamera[1] == 1);
    tick(0, Down);
    tick(ButtonA);
    assert(!gameSave.data.manualCamera[1] && !gameSave.data.vibration[1]);
    assert(!std::memcmp(gameSave.data.controls[1], newGame.controls[1], 8));
    tick(Back);
    tick();
    assert(stoppedPorts == 15 && menu->phase == 101);
    tick();
    assert(playerPort[0] == UnassignedPort && menu->update == leaveOptionPage);
    for (int i = 27; i < 35; ++i)
        assert(menu->art.sprites[i].corners[0].y == (controlArt[5].y / 2 + 1936) * 16);
    waitFor(runLocalizedOptions, 2);
    closeMenu();
}

static void checkSkills()
{
    progress = {};
    openMenu(English);
    tick(0, Up);
    tick(ButtonA);
    waitFor(runSkillList, 10);
    assert(menu->art.sprites[5].rgba == 0x808080);
    assert(menu->art.sprites[10].uv[0].v == 297 * 16 + 8);
    tick(0, Up);
    assert(menu->row == 1);
    tick(0, Down);
    tick(ButtonA);
    tick(ButtonA);
    assert(!menu->showingSkill && lastSound == 20 && menu->listFocus);
    tick(Back);
    tick(Back);
    waitFor(runLocalizedOptions, 2);
    assert(menu->cursor == 7);
    progress.unlocks = 7;
    for (auto &missions : progress.missions)
        for (auto &mission : missions)
            mission.skillEarned = 1;
    tick(ButtonA);
    waitFor(runSkillList, 10);
    assert(menu->art.sprites[5].rgba == 0x30808080);
    int checked = 0;
    for (int player = 0; player < 3; ++player) {
        int count = player == 2 ? 8 : 11;
        assert(menu->row == player);
        tick(ButtonA);
        tick(0, Up);
        assert(menu->column == count - 1);
        tick(0, Down);
        for (int i = 0; i < count; ++i) {
            assert(menu->column == i);
            tick(ButtonA);
            assert(menu->showingSkill && !menu->listFocus && lastSound == 39);
            for (int layer = 0; layer < 2; ++layer) {
                auto &part = menu->art.help[layer];
                auto &art = skillPanelArt[layer * 30 + checked];
                assert(part.texture == art.texture && part.uv[0].u == art.u * 16 && part.uv[0].v == art.v * 16);
            }
            ++checked;
            tick(Back);
            assert(!menu->showingSkill && menu->listFocus);
            tick(0, Down);
        }
        tick(Back);
        tick(0, Down);
    }
    assert(checked == 30 && !menu->row);
    tick(Back);
    waitFor(runLocalizedOptions, 2);
    closeMenu();
}

static void checkRecords()
{
    progress = {};
    const int count[] = {13, 12, 8};
    for (int player = 0; player < 3; ++player) {
        for (int i = 0; i < 14; ++i)
            progress.missions[player][i].rank[0] = i < count[player] ? 1 : -1;
    }
    MissionRecord &first = progress.missions[0][0];
    first.cleared = first.skillEarned = 1;
    first.score = 420;
    first.time = (12 * 60 + 34) * 60 + 30;
    openMenu(English);
    tick(ButtonA);
    waitFor(runMissionRanks, 2);
    assert(menu->recordCount == 13 && menu->alpha == 128);
    tick();
    // One earned-skill marker, mission name, three ranks and ten numeric tiles.
    assert(recordRows == 8 && tileCount[0] == 15);
    const int digits[] = {4, 2, 0, 1, 2, 10, 3, 4, 11, 5};
    const int positions[] = {490, 499, 508, 539, 548, 557, 560, 569, 578, 581};
    for (int i = 0; i < 10; ++i) {
        const SpritePacket &tile = recordTiles[0][i + 5];
        assert(tile.corners[0].x == (1728 + positions[i]) * 16);
        assert(tile.uv[0].u == digits[i] * 256 + 8 && tile.uv[0].v == 196 * 16 + 8);
    }
    assert(tileCount[1] == 6 && recordTiles[1][4].uv[0].u == 346 * 16 + 8);
    assert(recordTiles[3][0].uv[0].u == rankArt[31].u * 16 + 8);
    assert(recordTiles[3][0].uv[0].v == rankArt[31].v * 16 + 8);

    tick(0, Up);
    assert(!menu->scroll && lastSound == 20);
    tick();
    tick(0, Down);
    assert(menu->scroll == 1 && menu->scrollDelay == 30);
    for (int i = 0; i < 28; ++i)
        tick(0, Down);
    assert(menu->scroll == 1);
    tick(0, Down);
    assert(menu->scroll == 2 && menu->scrollDelay == 10);
    for (int i = 0; i < 4; ++i) {
        tick();
        tick(0, Down);
    }
    assert(menu->scroll == 5 && lastSound == 20 && tileCount[7] == 4);
    tick(Right);
    for (int i = 0; i < 8; ++i)
        tick();
    assert(menu->phase == 4 && menu->slide == 192 && !menu->alpha);
    tick();
    assert(menu->slide == -192 && menu->row == 1 && !menu->scroll && menu->recordCount == 12);
    waitFor(runMissionRanks, 2);
    tick(Right);
    waitFor(runMissionRanks, 2);
    assert(!menu->row);
    progress.unlocks |= 4;
    tick(Left);
    waitFor(runMissionRanks, 2);
    assert(menu->row == 2 && menu->recordCount == 8 && recordRows == 8);
    tick(0, Down);
    assert(!menu->scroll && lastSound == 20);
    tick(Back);
    waitFor(runLocalizedOptions, 2);
    closeMenu();
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    checkOptions();
    checkSound();
    checkControls();
    checkSkills();
    checkRecords();
    checkRepeat();
}
