#include "lobby_results.h"
#include <cstring>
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
static int online, host, result, suspended, sprites, rectangles, channel, numbers[7], texts;
static int *ready;
static FadeMode fade;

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
PacketCursor *setPacketTexture(PacketCursor *p, int id) { assert((id >= 112 && id <= 114) || (online && !id)); return p; }
PacketCursor *passPacket(PacketCursor *p, unsigned value) { assert(!value); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned value) { assert(value == 1); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *) { ++sprites; return p; }
PacketCursor *submitRectangle(PacketCursor *p, const RectPacket *r)
{
    if (r == &remote.cursor[0] || r == &remote.cursor[1]) {
        assert((r->rgba & 0xffffff) == 0x800000 && r->flags == EnableBlend);
        ++rectangles;
        return p;
    }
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

int sessionHost, holdFade, menuRepeatBlocked;
unsigned hostAddress = 1, guestAddress = 2, menuButtons[2];
static int blocked, exitRequested, rollback, pointsUpdates, sentCursor, lastNotice;
static unsigned sentFlags;

int menuInputBlocked() { return blocked; }
int sessionExitRequested() { return exitRequested; }
void setSessionExit(int value) { exitRequested = value; }
void undoProvisionalLoss() { ++rollback; }
void updateLobbyPoints() { ++pointsUpdates; }

SessionAddress::SessionAddress(const unsigned &ip, unsigned short portNumber)
{
    address = ip;
    port = portNumber;
}
SessionAddress *SessionAddress::get() { return this; }

int sendSessionPacket(SessionPacket *packet, SessionAddress *to)
{
    if (packet->kind() == MenuCursor) {
        assert(packet->size() == 6 && to && to->port == 1000);
        assert(to->address == (sessionHost ? guestAddress : hostAddress));
        short choice;
        std::memcpy(&choice, packet->data(), sizeof(choice));
        sentCursor = choice;
    } else {
        assert(packet->kind() == SessionSignals && packet->size() == 8 && !to);
        std::memcpy(&sentFlags, packet->data(), sizeof(sentFlags));
    }
    return 1;
}

LobbyNoticeTask *openLobbyNotice(int *answer, LobbyNotice notice)
{
    assert(answer == &remote.noticeResult && !*answer);
    assert(notice.code == 0x8007 && notice.layout == 51);
    assert(!notice.firstPrompt && notice.secondPrompt == 9 && notice.thirdPrompt == -1);
    ++lastNotice;
    return nullptr;
}

void drawSessionName(int x, int y, unsigned depth, int size, unsigned color, int isHost)
{
    assert(y == 64 && depth == 0xffff10 && !size && color == 0x80326480);
    assert(x == (isHost == sessionHost ? 50 : 344));
}

int drawTextAtDepth(int x, int y, unsigned depth, const char *message, int size, unsigned color)
{
    assert(depth == 0xffff10 && size == 3 && color == 0x60606060);
    assert(texts < 7);
    if (y == 99)
        assert(x == (sessionHost ? 210 : 532));
    numbers[texts++] = std::atoi(message);
    return 0;
}

static void startOnline(bool mission, bool hosting)
{
    reset();
    sessionHost = host = hosting;
    online = 1;
    versusRecord.winner = HostWin;
    lobbyStats[0].setWins(1234567);
    lobbyStats[0].setLosses(15);
    lobbyStats[0].setWinStreak(1234567);
    lobbyStats[0].setRank(4);
    lobbyStats[0].setPoints(2000000);
    lobbyStats[1].setWins(27);
    lobbyStats[1].setLosses(2000000);
    lobbyStats[1].setWinStreak(2000000);
    lobbyStats[1].setRank(1);
    lobbyStats[1].setPoints(42);
    sessionFrame = 5;
    remoteSignals = 8 | 16 | 32;
    queuedSignals = sentFlags = 0;
    lastNotice = pointsUpdates = rollback = exitRequested = blocked = 0;
    menuButtons[0] = 0;
    sentCursor = -1;
    if (mission) {
        startMissionVerdict(&result, 1);
        for (int i = 0; i < 26; ++i)
            tick();
        assert(remote.phase == 2 && sprites == 5 && rectangles == 4 && !rollback);
    } else {
        startVersusResults(&result);
        tick();
        assert(pointsUpdates == 1 && rollback == 1 && !remote.phase);
        tick();
        assert(texts == 7 && sprites == 6 && rectangles == 3);
        assert(numbers[0] == 999999 && numbers[1] == 15 && numbers[2] == 27 && numbers[3] == 999999);
        assert(numbers[4] == (hosting ? 1234567 : 2000000));
        assert(numbers[5] == 999999 && numbers[6] == 42);
        assert(remote.labels[4].corners[0].x == (1728 + 210) * 16);
        assert(remote.labels[5].corners[0].x == (1728 + 532) * 16);
        assert(remote.labels[4].uv[0].u == 430 * 16 && remote.labels[5].uv[0].u == 500 * 16);
    }
    assert(!remoteSignals && !queuedSignals && !result && hideOverlay && suspended);
}

static void onlineChoices(bool mission)
{
    for (bool hosting : {true, false}) {
        startOnline(mission, hosting);
        blocked = 1;
        receiveMenuCursor(1);
        menuButtons[0] = Down;
        tick(ButtonA);
        assert(!remote.choice && !sentCursor && remote.remoteChoice == 1);
        assert(remote.cursor[1].corners[0].y == 0x83f0);
        blocked = 0;
        tick(ButtonA);
        assert(remote.phase == 100 && sentCursor == 1);
        tick();
        assert(lastNotice == 1 && remote.phase == 101);
        remote.noticeResult = DismissNotice;
        receiveSessionSignals(8);
        tick();
        assert(!remote.confirmed && remote.remoteConfirmed && !remote.remoteChoice);
        assert(remote.phase == (mission ? 2 : 0));
        menuButtons[0] = Up;
        tick(ButtonA);
        sendSessionSignals();
        assert(sentFlags == (8 | 32) && !result && !sentCursor);
        assert(remote.cursor[0].rgba == 0x80800000 && remote.cursor[1].rgba == 0x80800000);
        receiveSessionSignals(32);
        tick();
        assert(result == 2 && (gameFlags & 0x1000000) && !sessionSignals());
        tick();
        assert(!running && !suspended && !hideOverlay);

        for (bool peerQuits : {false, true}) {
            startOnline(mission, hosting);
            menuButtons[0] = Down;
            tick(ButtonA);
            tick();
            assert(remote.phase == 101);
            if (peerQuits)
                receiveSessionSignals(16 | 32);
            else
                remote.noticeResult = ConfirmNotice;
            tick();
            assert(result == 3 && remote.noticeResult == 1 && !sessionSignals());
            assert(queuedSignals == (peerQuits ? 0u : 16u | 32u));
            tick();
            assert(!running && !suspended);
        }
        startOnline(mission, hosting);
        exitRequested = 1;
        tick();
        assert(result == 3 && !running && !exitRequested);
    }
}

int main()
{
    intros();
    verdicts();
    choices(false);
    choices(true);
    onlineChoices(false);
    onlineChoices(true);
}
