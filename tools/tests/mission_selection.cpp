#include "audio.h"
#include "character.h"
#include "enemy_data.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "mission_selection.h"
#include "movie.h"
#include "packet_api.h"
#include "save.h"
#include "screen.h"
#include "stage_props.h"
#include "texture_cache.h"
#include "title.h"

#include <cassert>
#include <cstring>

unsigned gameFlags, inputCodes, menuButtons[2], pressedButtons[2];
unsigned confirmButton = ButtonA, cancelButton = ButtonB;
unsigned short stageLayout;
short currentStage, enemyLayout;
static MissionSelection menu;
static unsigned result;
static bool ready, ended, released;
static int sound, previews, fade, rate, advances;
static const char *path;
TextureCache textureCache;
int movieFullScreen;
MovieRect movieRect;
MovieRect::operator float *() { return &left; }

Task *createTask(TaskCallback fn, short priority, unsigned bytes, const char *name)
{
    assert(fn == loadMissionSelection && priority == 30000 && bytes == sizeof(menu));
    assert(!strcmp(name, "SlMsn"));
    menu = {};
    menu.update = fn;
    return &menu;
}

void destroyTask(Task *task) { assert(task == &menu && released && !path); ended = true; }
void finishFade(FadeMode mode) { assert(mode == ToBlack || mode == FromBlack); }
void startFade(int n, FadeMode mode) { assert(n == 30 && mode == ToBlack); ++fade; }
int fadeComplete() { return ready; }
int loadLoopingMusic(unsigned short id) { assert(id == 10); return ready; }
int playMusic(unsigned short id) { assert(id == 10); return ready; }
int musicState() { return MusicPlaying; }
int fadeMusic(unsigned short speed) { assert(speed == 1100); return ready; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(channel == 1 && left == 0x3fff && right == left);
    sound = id;
    return 1;
}

TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
int TextureCache::loadGroup(const char *name, int flags)
{
    assert(!strcmp(name, "select_mission_E.con") && flags == 0x200000);
    return ready;
}
void TextureCache::releaseGroup(const char *name)
{
    assert(!strcmp(name, "select_mission_E.con"));
    released = true;
}

int openMovie(const char *name, int repeat)
{
    assert(!path && repeat && name == mapPreviewMovies[missionStage(stageLayout, menu.mission)]);
    path = name;
    ++previews;
    return 1;
}
void closeMovie() { assert(path); path = nullptr; }
void setMovieRate(unsigned fps) { rate = fps; }
int advanceMovie() { assert(path); ++advances; return 1; }

PacketCursor *packetCursor;
static TexturedPacket buffer;
SpritePacket *spriteBuffer = (SpritePacket *)&buffer;
static int sprites, quads, ranks, routes;
void uploadResultPage(void *, int mode) { assert(mode == 0); }
void prepareResultQuad(TexturedPacket *q, int n) { assert(n == 4 && q == &buffer); }
void prepareSprite(SpritePacket *, int n) { assert(n == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *packetState(PacketCursor *p, unsigned v) { assert(!v); return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned) { return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int) { return p; }
PacketCursor *passPacket(PacketCursor *p, unsigned) { return p; }
PacketCursor *submitShadedQuad(PacketCursor *p, const TexturedPacket *q)
{
    assert(q->st[0].t == (quads < 4 ? -0.1f : 0.0f));
    assert(q->st[2].t == (quads < 4 ? 1.1f : 1.2f));
    assert(q->position[0].x == (quads % 4 < 2 ? 0x6c00 : 0x8800));
    ++quads;
    return p;
}
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *s)
{
    ++sprites;
    if (s->texture == 42)
        ++routes;
    if (s->corners[0].z == 0xfffe00 && s->corners[0].y >= (1936 + 171) * 16 &&
        s->corners[0].y < (1936 + 183) * 16) {
        int grade = progress.missions[stageLayout][menu.mission].rank[ranks];
        assert(grade >= 0 && grade <= 5);
        bool selected = ranks == menu.layout;
        SpriteLayout *table = stageLayout == Tesshu ?
            (selected ? selectedTesshuRanks : otherTesshuRanks) : (selected ? selectedRanks : otherRanks);
        assert(s->texture == table[grade].texture && s->uv[0].v == table[grade].v * 16);
        assert(s->corners[0].x == (1728 + table[grade].x + 128 * ranks) * 16);
        ++ranks;
    }
    return p;
}
PacketCursor *submitRectangle(PacketCursor *p, const RectPacket *box)
{
    assert(box->corners[0].x == (1728 + 56) * 16 && box->corners[1].y == (1936 + 194) * 16);
    assert(box->rgba == 0x80040404);
    return p;
}

static void tick(unsigned move = 0, unsigned pressed = 0)
{
    menuButtons[0] = move;
    pressedButtons[0] = pressed;
    sound = sprites = quads = ranks = routes = 0;
    menu.update(&menu);
    if (!ended) {
        assert(sprites >= 10 && quads == 8);
        if (menu.phase > 1) {
            assert(movieRect.left == 56 && movieRect.top == 308);
            assert(movieRect.right == 200 && movieRect.bottom == 404);
        }
    } else {
        assert(!sprites && !quads);
    }
}

static void start(int hero, int first)
{
    resetSaveData();
    stageLayout = hero;
    currentStage = enemyLayout = -1;
    progress.missions[hero][0].rank[0] = -1;
    progress.missions[hero][first].rank[0] = 4;
    gameFlags = hero == Ayame ? Timing50Hz : 0;
    previews = advances = fade = 0;
    ended = released = ready = false;
    result = 99;
    movieFullScreen = 1;
    assert(openMissionSelection(&result) == &menu && !result);
    menu.update(&menu);
    assert(menu.phase == 0);
    ready = true;
    menu.update(&menu);
    assert(menu.phase == 3 && (gameFlags & 0x1000000));
    ready = false;
    menu.update(&menu);
    assert(menu.phase == 5 && menu.mission == first && !menu.layout && !movieFullScreen);
    assert(previews == 1 && !(gameFlags & 0x1800000));
    assert(rate == (hero == Ayame ? 25 : 30));
    ready = true;
    menu.update(&menu);
    assert(previews == 1 && menu.update == updateMissionSelection && !menu.phase);
    for (int i = 0; i < 7; ++i) {
        tick(Down, confirmButton);
        assert(menu.phase == 1 && !advances && !menu.result);
    }
    tick();
    assert(menu.phase == 2 && advances == 1 && ranks == 1);
    assert(menu.frontU > 0.99f && menu.backU < 0.5f);
}

static void finish(bool accept)
{
    tick(0, accept ? confirmButton | cancelButton : cancelButton);
    assert(menu.phase == 3 && sound == (accept ? 39 : 52));
    assert(currentStage == (accept ? missionStage(stageLayout, menu.mission) : -1));
    assert(enemyLayout == (accept ? menu.layout : -1));
    ready = false;
    tick();
    assert(menu.phase == 3 && !fade);
    ready = true;
    tick();
    assert(menu.phase == 4 && fade == 1);
    ready = false;
    tick();
    assert(!result && !ended && !released);
    ready = true;
    tick();
    assert(ended && result == (accept ? 1 : 2));
}

int main()
{
    for (int hero = 0; hero < 3; ++hero) {
        start(hero, 0);
        MissionRecord *missions = progress.missions[hero];
        tick(Up, confirmButton);
        assert(menu.phase == 2 && !sound);
        missions[0].rank[2] = 5;
        tick(Right);
        assert(menu.layout == 2 && sound == 38 && ranks == 1 && previews == 2);
        tick(Down);
        assert(!menu.mission && menu.layout == 2 && !sound && previews == 2);
        tick(Left);
        assert(!menu.layout && previews == 3);
        inputCodes = AllLayouts;
        tick(Right);
        assert(!inputCodes && ranks == 3 && menu.layout == 1);
        assert(missions[0].rank[0] == 4 && missions[0].rank[2] == 5 && !missions[0].rank[1]);

        int last = hero == Tesshu ? 7 : 11;
        inputCodes = AllMissions;
        tick(Down);
        assert(!inputCodes && menu.mission == 1 && !menu.layout && sound == 38);
        assert(!missions[last].rank[0] && missions[last + 1].rank[0] < 0);
        assert(routes == (hero == Tesshu ? 7 : 10));
        for (int i = 2; i <= last; ++i) {
            tick(Down);
            assert(menu.mission == i && sound == 38);
        }
        tick(Down, confirmButton);
        assert(menu.phase == 2 && !sound);
        for (int i = 0; i < 9; ++i)
            tick();
        assert(menu.scroll == (last == 11 ? 128 : 0));
        short *pin = missionMarkers[missionStage(hero, last)];
        assert(menu.labels[5].corners[0].x == (pin[0] + 1728) * 16);
        assert(menu.labels[4].rgba == 0x80808080);
        inputCodes = AllLayouts;
        tick(Right);
        finish(true);
    }
    start(Ayame, 2);
    assert(path == mapPreviewMovies[2]);
    tick(Up);
    assert(menu.mission == 2 && !sound);
    finish(false);
}
