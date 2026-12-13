#include "audio.h"
#include "block_pool.h"
#include "environment.h"
#include "fade.h"
#include "packet_api.h"
#include "settings.h"
#include "texture_cache.h"
#include "title.h"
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

TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
int TextureCache::loadGroup(const char *path, int mode)
{
    assert(!std::strcmp(path, "title_E.con") && mode == -1);
    return ++groups;
}

void runJapaneseTitle(void *) { assert(false); }
void runLocalizedTitle(void *) { assert(false); }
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
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68 || mode == 72); return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int index)
{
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

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    checkStart();
    checkGlyphs();
    checkLayers();
}
