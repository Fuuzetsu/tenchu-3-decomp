#include "match_banner.h"
#include "audio.h"
#include "debug_text.h"
#include "fade.h"
#include "message_window.h"
#include "mission.h"
#include "packet_api.h"
#include "resource.h"
#include "screen.h"
#include "stage_hud.h"
#include <cassert>
#include <cstdlib>
#include <initializer_list>

PacketCursor *packetCursor;
unsigned gameFlags, stageSignals, pressedButtons[2], confirmButton = ButtonA, cancelButton = ButtonB;
unsigned char hideOverlay;
VersusRecord versusRecord;
char debugText[256];
int sessionInterrupted;
static MatchBanner local;
static OnlineMatchPanel remote;
static Task *running;
static MessageWindow prompt;
static int online, host, result, suspended, sprites, rectangles, channel, numbers[5], texts;
static int *ready;
static FadeMode fade;

void initOnlineResults(void *) { assert(false); }
void updateOnlineResults(void *) { assert(false); }
void drawOnlineResults(void *) { assert(false); }
void updateOnlineMissionVerdict(void *) { assert(false); }
int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
void setActorSuspension(short value) { suspended = value; }
void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
void prepareResource(int mode) { assert(mode == 29); }
void selectPacketLayer(int, int enable) { assert(enable); }
void finishFade(FadeMode mode) { fade = mode; }
unsigned short changeGameMode(unsigned short mode) { assert(mode == 11); return 0; }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned alpha) { assert(alpha == 0x44); return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int id) { assert(id >= 112 && id <= 114); return p; }
PacketCursor *passPacket(PacketCursor *p, unsigned value) { assert(!value); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned value) { assert(value == 1); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *) { ++sprites; return p; }
PacketCursor *submitRectangle(PacketCursor *p, const RectPacket *r)
{
    assert(r->rgba == 0x30000000 && r->corners[0].x == 0x6c00 && r->corners[1].x == 0x9400);
    ++rectangles;
    return p;
}

Task *createTask(TaskCallback fn, short priority, unsigned size, const char *)
{
    assert(!running && (priority == 23000 || priority == 30000));
    assert(size == sizeof(local) || size == sizeof(remote));
    local = {};
    remote = {};
    running = size == sizeof(local) ? (Task *)&local : (Task *)&remote;
    running->update = fn;
    running->priority = priority;
    return running;
}
void destroyTask(Task *task) { assert(task == running); running = nullptr; }

int playChannelEffect(unsigned short id, unsigned char ch, unsigned short l, unsigned short r)
{
    assert(id == 39 && l == 0x3fff && l == r);
    channel = ch;
    return 1;
}

template <> MessageWindow *openMessageWindow<ExitPrompt>(const WindowLayout *layout, int *status)
{
    assert(!*status && layout->x == 48 && layout->y == 184);
    assert(layout->width == 544 && layout->height == 112);
    ready = status;
    return &prompt;
}
void closeMessageWindow(MessageWindow *w) { assert(w == &prompt && !*ready); }
int setTextMode(unsigned short page) { assert(!page); return 0; }
int drawColoredText(int x, int y, const char *message, int size, unsigned color)
{
    assert(x == (texts == 4 ? (versusRecord.winner == 1 ? 205 : 566) : texts % 2 ? 566 : 205));
    assert(y == 59 + 20 * (texts / 2) && color == 0x60606060 && size == 3);
    assert(texts < 5);
    numbers[texts++] = std::atoi(message);
    return 0;
}

static void reset()
{
    assert(!running);
    gameFlags = stageSignals = hideOverlay = 0;
    sessionInterrupted = result = suspended = channel = host = online = 0;
    ready = nullptr;
}

static void tick(unsigned a = 0, unsigned b = 0)
{
    assert(running);
    sprites = rectangles = texts = 0;
    pressedButtons[0] = a;
    pressedButtons[1] = b;
    running->update(running);
}

static void intros()
{
    reset();
    startVersusIntro(&result);
    int frames = 0;
    while (running) {
        assert(++frames <= 300);
        tick();
        if (local.phase == 2 || local.phase == 4)
            assert((local.labels[0].rgba & 0xffffff) == 0x808080);
    }
    assert(result == 1 && frames == 285);
    reset();
    startMissionIntro(&result);
    tick();
    assert(sprites == 2 && local.frames == 24);
    for (int i = 0; i < 24; ++i)
        tick();
    assert(local.labels[0].corners[0].x == 0x6c00 && local.labels[1].corners[0].x == 0x6c00);
    for (int i = 0; i < 122; ++i)
        tick();
    assert(!running && result);
    for (int fps : {50, 60}) {
        reset();
        gameFlags = fps == 50 ? Timing50Hz : 0;
        startRoundIntro(&result, 4);
        tick();
        assert(suspended && local.frames == fps && local.labels[0].uv[0].v == 300 * 16);
        for (int i = 0; i <= fps; ++i)
            tick();
        assert(!result && suspended);
        tick();
        assert(result && !suspended);
    }
    reset();
    startTimeUp(&result);
    tick();
    assert(rectangles == 1 && sprites == 1 && hideOverlay && suspended);
    for (int i = 0; i < 122; ++i)
        tick();
    assert(result && !running && suspended);
    reset();
    startMissionIntro(&result);
    sessionInterrupted = 1;
    tick();
    assert(!running && !result);
}

static void verdicts()
{
    for (int winner : {0, 1, 2}) {
        for (int mode : {0, 1, 2}) {
            reset();
            versusRecord.winner = winner;
            online = mode != 0;
            host = mode == 1;
            startVersusVerdict(&result);
            tick();
            assert(local.alternate == drawVersusVerdict && !sprites);
            for (int i = 0; i < 12; ++i)
                tick();
            assert(local.phase == 2 && sprites == (winner ? online ? 1 : 2 : 0));
            assert(local.labels[0].corners[0].x == (1728 + (online ? 160 : 48)) * 16);
            assert(local.labels[0].uv[0].v == (winner == (mode == 2 ? 2 : 1) ? 0 : 64 * 16));
            local.alternate(&local);
            assert(sprites == (winner ? online ? 3 : 4 : 0));
            for (int i = 0; i <= 150; ++i)
                tick();
            assert(result && !running);
        }
    }
}

static void choices(bool mission)
{
    reset();
    versusRecord.firstWins = 5;
    versusRecord.secondWins = 2;
    versusRecord.winner = 2;
    versusRecord.streak = 1;
    if (mission) {
        startMissionVerdict(&result, -1);
        for (int i = 0; i < 26; ++i)
            tick();
        assert(local.phase == 2 && rectangles == 2 && sprites == 3);
    } else {
        startVersusResults(&result);
        tick();
        tick();
        assert(texts == 5 && numbers[0] == 5 && numbers[1] == 2 && numbers[2] == 2);
        assert(numbers[3] == 5 && numbers[4] == 1 && rectangles == 1 && sprites == 4);
    }
    assert(hideOverlay && suspended && fade == FromBlack);
    tick(0, ButtonY);
    assert(local.phase == 10 && ready);
    tick(ButtonA);
    assert(local.phase == 10 && !result);
    *ready = 1;
    tick();
    tick(ButtonB);
    assert(local.phase == 12 && !result);
    *ready = 1;
    tick();
    tick(ButtonY);
    *ready = 1;
    tick();
    tick(0, ButtonA);
    assert(result == 3 && channel == 2 && local.phase == 12);
    *ready = 1;
    tick();
    tick();
    assert(bool(running) == !mission);
    if (running)
        tick();
    assert(!hideOverlay && !suspended && fade == ToBlack && channel == 1);
    reset();
    startVersusResults(&result);
    tick();
    tick(ButtonA, ButtonB | ButtonY);
    assert(result == 2 && !ready);
    tick();
    assert(!running);
}

int main()
{
    intros();
    verdicts();
    choices(false);
    choices(true);
}
