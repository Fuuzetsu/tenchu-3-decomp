#include "audio.h"
#include "block_pool.h"
#include "environment.h"
#include "fade.h"
#include "packet_api.h"
#include "settings.h"
#include "save.h"
#include "save_task.h"
#include "texture_cache.h"
#include "title.h"
#include "tutorial.h"
#include "movie.h"
#include <cassert>
#include <cstring>

unsigned repeatButtons[2];
unsigned short gameLanguage, releaseLanguage;
VersusRecord versusRecord;
int titleReturn;
TextureCache textureCache;
static TexturedPacket quad;
SpritePacket *spriteBuffer = (SpritePacket *)&quad;
PacketCursor *packetCursor;

static int lastSound, lastChannel, groups, uploads, sprites, quads, background;
static FadeMode fade;
static int fadeTime;
static unsigned choice;

static int tutorialAttempts, tutorialReleases, movieFrames, diagram;
static const char *moviePath;
int movieFullScreen;
MovieRect movieRect;
MovieRect::operator float *() { return &left; }

int openMovie(const char *path, int repeat)
{
    assert(!moviePath && path && repeat == 1);
    moviePath = path;
    movieFrames = 0;
    return 1;
}
void setMovieRate(unsigned rate) { assert(rate == 30); }
void closeMovie() { assert(moviePath); moviePath = nullptr; }
int advanceMovie() { return moviePath ? ++movieFrames : 0; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b)
{
    assert(a == 1 && b == 1);
    return p;
}
PacketCursor *passPacket(PacketCursor *p, unsigned value)
{
    assert(!value || value == 0x1ff3);
    return p;
}

TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
int TextureCache::loadGroup(const char *path, int mode)
{
    if (!std::strcmp(path, "tutorial_E.con")) {
        assert(mode == 0x200000);
        return ++tutorialAttempts > 1;
    }
    assert(!std::strcmp(path, "title_E.con") && mode == -1);
    return ++groups;
}

void finishFade(FadeMode mode) { fade = mode; }
void startFade(int frames, FadeMode mode) { fade = mode; fadeTime = frames; }
void setFog(float start, float end, int, int, int, int, float scale)
{
    assert(start == 7000 && end == 10000 && scale == 1);
}

int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(left == 0x3fff && right == left);
    lastChannel = channel;
    return lastSound = id;
}

void uploadResultPage(void *, int mode) { assert(!mode); ++uploads; }
void prepareResultQuad(TexturedPacket *packet, int n) { assert(packet == &quad && n == 4); }
void prepareSprite(SpritePacket *, int n) { assert(n == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68 || mode == 72 || mode == 66 || mode == 0xaa); return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int index)
{
    if (index == 146 || (index >= 180 && index <= 203))
        diagram = index;
    if (index == 23 || index == 24)
        background = index;
    return p;
}
PacketCursor *submitShadedQuad(PacketCursor *p, const TexturedPacket *packet)
{
    assert(packet == &quad && packet->flags == SmoothShading);
    ++quads;
    return p;
}
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *) { ++sprites; return p; }
PacketCursor *packetState(PacketCursor *p, unsigned value) { assert(!value); return p; }

static void checkStart()
{
    TitleTask title = {};
    title.choice = &choice;
    gameLanguage = French;
    releaseLanguage = English;
    versusRecord.secondWins = 5;
    updateLocalizedTitle(&title);
    assert(!versusRecord.secondWins && groups == 1 && titleLanguage == English);
    assert(fade == FromWhite && fadeTime == 100 && title.frames == 90);
    assert(title.sprites[17].texture == 21 && title.update == runLocalizedTitle);
    title = {};
    title.choice = &choice;
    versusRecord.starts = 4;
    frameTimers[UnpausedFrames] = 123;
    updateJapaneseTitle(&title);
    assert(!versusRecord.starts && groups == 2 && title.startTime == 123);
    assert(fade == ToBlack && title.update == runJapaneseTitle && title.sprites[12].texture == 21);
    auto *back = (TitleLayer *)taskHead->next;
    assert(back->priority == 29950 && back->menu == &title && back->update == updateTitleBackground);
    runTasks(0);
    assert(back->phase == 1 && background == 23 && sprites == 2 && quads == 1);
    assert(quad.st[3].s == .625f && quad.st[3].t == .875f && back->offset == .9995f);
    title.hidden = 1;
    runTasks(0);
    runTasks(1);
    assert(back->offset == .9995f && sprites == 2 && quads == 1);
    title.hidden = 0;
    title.display = 3;
    for (int i = 0; i < 60; ++i)
        runTasks(0);
    assert(uploads == 1 && background == 24 && back->phase == 4 && back->brightness == 1);
    assert(back->sprites[1].rgba == 0x808080);
    choice = 1;
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
    choice = 0;
}

static TitleLayer makeLayer(TitleTask *menu)
{
    TitleLayer layer = {};
    layer.taskFlags = TaskActive;
    layer.menu = menu;
    layer.choice = &choice;
    return layer;
}

static void checkGlyphs()
{
    for (int i = 0; i < 12; ++i) {
        TitleTask menu = {};
        TitleLayer glyph = makeLayer(&menu);
        glyph.index = i;
        lastSound = 0;
        updateTitleGlyph(&glyph);
        assert(glyph.phase == 1 && glyph.alternate == drawTitleGlyph);
        if (i < 3)
            assert(lastSound == 63 && lastChannel == i + 2);
        else
            assert(lastSound == (i == 11 ? 47 : i & 1 ? 52 : 0));
        menu.display = 1;
        for (int f = 0; f < 50; ++f)
            updateTitleGlyph(&glyph);
        assert(glyph.phase == 20 && glyph.sprites[0].rgba == 0x80737373);
        if (i < 3) {
            TitleLayer skip = makeLayer(&menu);
            skip.index = i;
            menu.display = 3;
            updateTitleGlyph(&skip);
            assert(skip.phase == 20 && skip.sprites[0].corners[0].x == glyph.sprites[0].corners[0].x);
        }
    }
}

static void checkLayers()
{
    TitleTask menu = {};
    auto flash = makeLayer(&menu);
    auto prompt = makeLayer(&menu);
    auto text = makeLayer(&menu);
    auto shadow = makeLayer(&menu);
    for (int i = 0; i < 85; ++i) {
        if (flash.taskFlags & TaskActive)
            updateTitleFlash(&flash);
        updateStartPrompt(&prompt);
        updateTitleLettering(&text);
        updateTitleShadow(&shadow);
    }
    assert(!(flash.taskFlags & TaskActive) && lastSound == 46);
    assert(prompt.phase == 2 && prompt.alternate == drawTitleLettering);
    assert(text.phase == 4 && shadow.phase == 4);
    assert(text.sprites[1].rgba == 0x808080 && !shadow.sprites[1].rgba);
    menu.display = 3;
    for (int i = 0; i < 42 && (prompt.taskFlags & TaskActive); ++i)
        updateStartPrompt(&prompt);
    assert(!(prompt.taskFlags & TaskActive));
    text = makeLayer(&menu);
    shadow = makeLayer(&menu);
    updateTitleLettering(&text);
    updateTitleShadow(&shadow);
    assert(text.phase == 4 && shadow.phase == 4);
    assert(text.alpha == 1 && !shadow.brightness);
}

unsigned sharedPressed, sharedButtons, sharedStickButtons, sharedMenuButtons;
unsigned confirmButton = ButtonA, cancelButton = ButtonB;
int playerPort[2];
GameProgress progress;
short currentStage;
Task *activeSaveTask;
static bool twoControllers;
static int nextMode, primary, warnings, track, music, fadeRate, submenuId;
static int *submenuResult;

void clearActiveSkills() {}
void setNextMode(signed char mode) { nextMode = mode; }
void selectPrimaryController() { ++primary; }
int hasTwoControllers() { return twoControllers; }
void beginSpaceWarning() { ++warnings; }
void beginLoadWarning() { ++warnings; }
void beginResultTextures() {}
int fadeComplete() { return 1; }
int musicState() { return music; }
int playMusic(unsigned short id) { track = id; return music = MusicPlaying; }
int loadMusic(unsigned short id) { track = id; return 1; }
int loadLoopingMusic(unsigned short id) { return loadMusic(id); }
int closeMusic() { return music = MusicIdle; }
int fadeMusic(unsigned short rate) { fadeRate = rate; return music = MusicStopped; }
OptionsTask *openOptions(int *result) { submenuResult = result; submenuId = 28; return nullptr; }

static void tick(unsigned pressed = 0, unsigned move = 0)
{
    ++frameTimers[UnpausedFrames];
    sharedButtons = sharedPressed = pressed;
    sharedStickButtons = sharedMenuButtons = move;
    runTasks(0);
}

static void waitFor(TitleTask *menu, unsigned phase, int limit = 100)
{
    while (menu->phase != phase && --limit > 0)
        tick();
    assert(menu->phase == phase);
}

static TitleTask *startJapanese(bool unlocked, bool skip)
{
    choice = 0;
    gameMode = TitleScreen;
    releaseLanguage = gameLanguage = Japanese;
    progress.missions[0][12].rank[0] = unlocked ? 0 : -1;
    music = MusicPlaying;
    nextMode = primary = warnings = 0;
    auto *menu = startTitleMenu(30, &choice);
    tick();
    tick();
    assert(menu->phase == 1 && menu->update == runJapaneseTitle);
    if (!skip) {
        waitFor(menu, 10, 310);
        assert(menu->frames == 300 && menu->layers == 63);
    }
    tick(Start);
    waitFor(menu, 30);
    assert(menu->lastItem == (unlocked ? 5 : 4) && warnings == 1);
    return menu;
}

static void finish(unsigned expected)
{
    for (int i = 0; !choice && i < 10; ++i)
        tick();
    assert(choice == expected);
    for (int i = 0; i < 3; ++i)
        tick();
    assert(taskCount == 2);
}

static void checkJapaneseMenu()
{
    auto *menu = startJapanese(false, false);
    tick(0, Down);
    assert(menu->cursor == 2 && menu->scrollY == -5);
    for (int i = 0; i < 6; ++i)
        tick();
    assert(menu->previous == 1 && menu->scrollY == -5 && menu->phase == 31);
    waitFor(menu, 30);
    tick(0, Up);
    assert(menu->cursor == 0 && menu->scrollY == 5);
    waitFor(menu, 30);
    assert(menu->sprites[2].rgba == 0x40404040);
    twoControllers = true;
    tick(0, Down);
    waitFor(menu, 30);
    assert(menu->sprites[2].rgba == 0x80808080);
    tick(ButtonA);
    tick();
    assert(menu->phase == 41 && menu->display == 4);
    twoControllers = false;
    tick();
    assert(menu->cursor == 0 && menu->phase == 31);
    waitFor(menu, 30);
    tick(0, Up);
    waitFor(menu, 30);
    assert(menu->cursor == 4);
    tick(ButtonA);
    finish(5);
    assert((gameFlags & SplitScreen) && nextMode == 2 && primary == 1);

    menu = startJapanese(true, true);
    tick(0, Up);
    waitFor(menu, 30);
    assert(menu->cursor == 5);
    tick(0, Up);
    waitFor(menu, 30);
    tick(ButtonA);
    finish(2);
    assert(currentStage == 17 && nextMode == 1 && !(gameFlags & SplitScreen));
    assert(fadeTime == 90 && fadeRate == 550);

    menu = startJapanese(false, true);
    tick(0, Down);
    waitFor(menu, 30);
    tick(ButtonA);
    assert(menu->music == 28 && menu->phase == 50);
    activeSaveTask = menu;
    tick();
    assert(menu->phase == 50);
    activeSaveTask = nullptr;
    waitFor(menu, 72);
    assert(submenuId == 28 && track == 28 && fadeRate == 1100 && menu->hidden);
    *submenuResult = 1;
    music = MusicIdle;
    waitFor(menu, 30);
    assert(!menu->hidden && track == 2 && fade == FromBlack);
    frameTimers[UnpausedFrames] = menu->startTime + menu->timeout;
    tick();
    finish((unsigned)-2);
    assert(fadeTime == 30);
}

static int releases;
void TextureCache::releaseGroup(const char *path)
{
    if (!std::strcmp(path, "tutorial_E.con")) {
        ++tutorialReleases;
        music = MusicIdle;
        return;
    }
    assert(!std::strcmp(path, "title_E.con"));
    ++releases;
}

static TitleTask *startLocalized(bool unlocked)
{
    choice = 0;
    gameMode = TitleScreen;
    releaseLanguage = English;
    gameLanguage = French;
    progress.missions[0][12].rank[0] = unlocked ? 0 : -1;
    music = MusicPlaying;
    nextMode = primary = warnings = 0;
    auto *menu = startTitleMenu(30, &choice);
    tick();
    assert(menu->update == runLocalizedTitle);
    tick();
    return menu;
}

static TutorialMenu *loadLessons()
{
    auto *lessons = (TutorialMenu *)taskHead->next;
    assert(lessons->update == loadTutorial);
    tutorialAttempts = 0;
    tick();
    assert(lessons->archive && lessons->phase == 1 && tutorialAttempts == 1);
    tick();
    assert(lessons->phase == 2 && tutorialAttempts == 2);
    tick();
    assert(!lessons->archive && lessons->update == runTutorial);
    assert(fadeTime == 15 && fade == FromBlack);
    auto *back = (TutorialBackground *)taskHead->next;
    assert(back->menu == lessons && back->priority == 29900);
    tick();
    assert(back->scroll == 4095 && back->sprites[1].uv[1].u == 0x1010);
    return lessons;
}

static void checkTutorial()
{
    auto *menu = startLocalized(false);
    tick(Start);
    waitFor(menu, 4);
    tick(0, Up);
    waitFor(menu, 4);
    tick(0, Up);
    waitFor(menu, 4);
    assert(menu->cursor == 3);
    tick(ButtonA);
    waitFor(menu, 42);
    auto *lessons = loadLessons();
    int played = 0;
    for (int category = 0; category < 3; ++category) {
        assert(lessons->category == category && !lessons->focus);
        tick(ButtonA);
        assert(lessons->focus == 1 && !lessons->lesson);
        tick(0, Up);
        assert(lessons->lesson == lessonCounts[category] - 1);
        for (int i = 0; i < lessonCounts[category]; ++i) {
            tick(0, Down);
            assert(lessons->lesson == i && lessons->art.lessons[i].rgba == 0x80808080);
            tick(ButtonA);
            assert(lessons->update == showTutorialClip);
            tick();
            ++played;
            assert(lessons->phase == 2 && moviePath == tutorialMovies[category][i]);
            assert(diagram == tutorialDiagrams[category][i] && movieFrames == 1);
            assert(movieRect.left == 368 && movieRect.top == 136);
            assert(movieRect.right == 592 && movieRect.bottom == 296);
            tick();
            assert(movieFrames == 2);
            tick(i & 1 ? Back : ButtonB);
            assert(!moviePath && lessons->update == runTutorial);
            assert(lessons->focus == 1 && lessons->phase == 1);
        }
        tick(Back);
        assert(!lessons->focus && !lessons->phase);
        tick(0, Down);
    }
    assert(played == 25 && lessons->category == 3);
    tick(0, Down);
    assert(lessons->category == 0);
    tick(Back);
    waitFor(menu, 4);
    assert(track == 2 && !currentStage && tutorialReleases == 2 && menu->cursor == 3);
    tick(0, Down);
    waitFor(menu, 4);
    tick(ButtonA);
    finish(5);
    assert(releases == 4);
}

static void checkLocalizedMenu()
{
    auto *menu = startLocalized(false);
    assert(menu->phase == 1 && menu->opacity == 125 && menu->sprites[5].rgba == 0x7d808080);
    for (int i = 0; i < 42; ++i)
        tick();
    assert(menu->blink == 1 && !menu->opacity);
    tick(Start);
    assert(menu->phase == 2 && menu->display == 1);
    for (int i = 0; i < 8; ++i)
        tick();
    assert(menu->phase == 3 && menu->display == 2 && warnings == 1);
    assert(menu->sprites[0].rgba == 0x80181818 && menu->sprites[6].rgba == 0x80808080);
    auto start = menu->startTime;
    activeSaveTask = menu;
    tick();
    assert(menu->phase == 3 && menu->startTime == start + 1);
    activeSaveTask = nullptr;
    tick();
    assert(menu->sprites[7].rgba == 0x40404040);
    twoControllers = true;
    tick(0, Down);
    waitFor(menu, 4);
    tick(ButtonA);
    tick();
    assert(menu->phase == 11 && menu->display == 3 && menu->sprites[13].rgba == 0x80808080);
    tick(0, Down);
    assert(menu->sprites[14].rgba == 0x80808080);
    tick(ButtonA);
    finish(1);
    assert(releases == 1 && nextMode == 3 && (gameFlags & SplitScreen));

    menu = startLocalized(true);
    tick(Start);
    waitFor(menu, 4);
    tick(0, Up);
    waitFor(menu, 4);
    assert(menu->cursor == 5);
    tick(ButtonA);
    finish(5);
    assert(releases == 2 && nextMode == 2);

    menu = startLocalized(false);
    frameTimers[UnpausedFrames] = menu->startTime + menu->timeout;
    tick();
    finish((unsigned)-2);
    assert(releases == 3 && fadeTime == 30);

    // Returning from the tutorial reopens it immediately. Starting the
    // playable tutorial bypasses the ordinary title texture release.
    titleReturn = 1;
    menu = startLocalized(false);
    assert(!titleReturn && menu->phase == 40 && menu->cursor == 3);
    tick();
    assert(menu->phase == 42 && track == 26);
    auto *lessons = loadLessons();
    tick(0, Up);
    assert(lessons->category == 3);
    tick(ButtonA);
    assert(lessons->phase == 100 && lessons->focus == 2);
    finish(4);
    assert(currentStage == 28 && releases == 3);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    checkStart();
    checkGlyphs();
    checkLayers();
    checkJapaneseMenu();
    checkLocalizedMenu();
    checkTutorial();
}
