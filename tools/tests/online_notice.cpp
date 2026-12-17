#include "application.h"
#include "debug_text.h"
#include "draw_queue.h"
#include "fixture_queue.h"
#include "friends.h"
#include "input.h"
#include "lobby_display.h"
#include "lobby_results.h"
#include "packet_api.h"
#include "save_task.h"
#include <cassert>
#include <cstring>

unsigned launchType, onlinePort = 2, pressedButtons[2];
int menuRepeatBlocked, provisionalLoss;
ControllerPort controllerPorts[4];
FileQueue fileQueue;
DrawQueue drawQueue;
PacketCursor *packetCursor;
char guestName[16], hostName[16];

static int sequence, launches, reason, titleUpdates, updateReason;
static int sprites, submissions, titles, dialogs, polls, flushes, frames;
static int undos, uploads, discFrames, discDraws;
static bool online, connected, host, pressA, pressB, warning;
static LobbyNoticeTask message;
static DisconnectTask disconnect;
static Task *running;
static const SpriteLayout *layouts[12];

PlatformApplication::PlatformApplication() : ports(controllerPorts) {}
int PlatformApplication::initialize() { return 0; }
int PlatformApplication::update() { return 0; }
int PlatformApplication::render() { return 0; }
int PlatformApplication::cleanup() { return 0; }

int releaseStartupResources() { assert(sequence == 0); sequence = 1; return 1; }
void closeMovie() { assert(sequence == 1); sequence = 2; }
void FileQueue::shutdown() { assert(sequence == 2); sequence = 3; }
extern "C" unsigned XLaunchNewImage(const char *path, LaunchData *data)
{
    assert(!path && sequence == 3);
    reason = data->reason;
    LaunchData expected = {};
    expected.reason = reason;
    if (reason == 2) {
        expected.target = 'U';
        expected.parameter = 3;
    }
    assert(!std::memcmp(data, &expected, sizeof(expected)));
    ++launches;
    return 0;
}
extern "C" unsigned XGetLaunchInfo(unsigned *type, LaunchData *data)
{
    *type = 11;
    data->reason = 52;
    return 0;
}
extern "C" int requestTitleUpdate(unsigned action)
{
    ++titleUpdates;
    updateReason = action;
    return 0;
}

static void dashboard()
{
    for (launchType = 0; launchType < 6; ++launchType) {
        sequence = launches = 0;
        assert(launchDashboard(2) == (int)0x80004005);
        assert(sequence == 3);
        assert(launches == (launchType == 0 || (launchType >= 2 && launchType <= 4)));
    }
    sequence = launches = launchType = 0;
}

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(!running && priority == 30010 && !std::strcmp(name, "LMain"));
    if (callback == updateLobbyNotice) {
        assert(size == sizeof(message));
        message = {};
        running = &message;
    } else {
        assert(callback == updateDisconnectNotice && size == sizeof(disconnect));
        disconnect = {};
        running = &disconnect;
    }
    running->update = callback;
    return running;
}
void destroyTask(Task *task)
{
    assert(task == running);
    running = nullptr;
}
int isSessionHost() { return host; }
int onlineSessionActive() { return online; }
int linkActive() { return connected; }
void pollLinkStatus() { ++polls; }
void undoProvisionalLoss() { ++undos; provisionalLoss = 0; }
LobbyUpdateTask *beginLobbyUpdate(int broadcast)
{
    assert(!broadcast && !provisionalLoss);
    ++uploads;
    return nullptr;
}

void getInviteTitle(char *out) { std::strcpy(out, "Title"); }
int drawColoredText(int x, int y, const char *text, int size, unsigned color)
{
    assert(x == 80 && y == 69 && !std::strcmp(text, "Title"));
    assert(size == 7 && color == 0x80326480);
    ++titles;
    return 0;
}
void openDialog(DialogBox *box, const SpriteLayout *layout, unsigned depth, int frames)
{
    assert(box == lobbyDialogs + (running == &message ? 5 : 0));
    assert(layout == lobbyDialogLayouts && depth == 0xffffff && frames == 10);
    dialogs = 0;
}
int drawDialog(DialogBox *box)
{
    assert(box == lobbyDialogs + (running == &message ? 5 : 0));
    return ++dialogs > 1;
}
void buildSprite(SpritePacket *out, const SpriteLayout *layout)
{
    assert(sprites < 12);
    layouts[sprites++] = layout;
    out->texture = layout->texture;
}
PacketCursor *setPacketTexture(PacketCursor *cursor, int slot)
{
    assert(slot && cursor == packetCursor);
    return cursor;
}
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha)
{
    assert(alpha == 68);
    return cursor;
}
PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *packet)
{
    assert(packet->texture);
    ++submissions;
    return cursor;
}

static void notice(unsigned code, unsigned buttons, int expected, int dashboardReason = 0)
{
    menuRepeatBlocked = 1;
    localPressedButtons = code == 0x8000 ? buttons : 0;
    pressedButtons[0] = code == 0x8000 ? 0 : buttons;
    sequence = launches = titleUpdates = titles = sprites = submissions = 0;
    int result = 0;
    assert(openLobbyNotice(&result, {code, 10, 0, -1, 2}) == &message);
    assert(menuRepeatBlocked == (code == 0x8000) && holdFade && running);
    updateLobbyNotice(&message);
    assert(message.phase == 1 && !sprites);
    updateLobbyNotice(&message);
    assert(message.phase == 10 && message.count == (code == 0x8004 ? 4 : 3));
    assert(sprites == message.count && submissions == sprites);
    assert(layouts[0] == lobbyDialogLayouts + 10 && layouts[sprites - 1] == lobbyPrompts + 2);
    if (code == 0x8004)
        assert(layouts[1] == lobbyDialogLayouts + 60);
    updateLobbyNotice(&message);
    assert(result == expected && submissions == 2 * sprites);
    assert(launches == !!dashboardReason && (!launches || reason == dashboardReason));
    assert(titles == (code >= 0x8002 && code <= 0x8004));
    assert(titleUpdates == (code == 0x80151002 && (buttons & ButtonA)));
    if (titleUpdates)
        assert(updateReason == 52);
    if (!expected)
        result = 1;
    updateLobbyNotice(&message);
    assert(!running && result == (expected ? expected : 1));
}

static void notices()
{
    for (unsigned code = 0x8000; code <= 0x8007; ++code) {
        notice(code, ButtonA, code == 0x8002 ? 0 : 11);
        notice(code, ButtonB, code == 0x8006 ? 0 : 10);
    }
    notice(0x8000, ButtonA | ButtonB, 11);
    notice(0x8008, ButtonA, 0, 6);
    notice(0x80151000, ButtonB, 110);
    notice(0x80151001, ButtonA, 0, 6);
    notice(0x80151002, ButtonA, 0);
    notice(0x80151002, ButtonB, 111);
    notice(0x80151003, ButtonA, 112);
    notice(0x80151004, ButtonB, 110);
    notice(0x80151005, ButtonA, 111);
    notice(0x80151006, ButtonA, 0, 8);
    notice(0x1512f0, ButtonB, 115);
    notice(0x80151200, ButtonA, 0, 8);
    notice(0x80155100, ButtonA, 300);
}

struct EndWarningFrames {};
void setWarning(int error)
{
    assert(error == DiscWarning);
    warning = true;
}
void pollControllerPorts(ControllerPort *ports)
{
    assert(ports == controllerPorts);
    if (!warning) {
        assert(polls <= 3);
        ports[2].analogPrevious[0] = polls == 3 && pressA;
        ports[2].analogPrevious[1] = polls == 3 && pressB;
    } else {
        ++discFrames;
        assert(discFrames <= 3);
        ports[0].handle = &ports[0];
        ports[1].handle = &ports[1];
        ports[0].buttons = ButtonA;
        ports[1].buttons = ButtonX;
        ports[0].normalizedRightX = 0.25f;
        ports[1].normalizedRightX = 0.5f;
        ports[0].leftX = 7864;
        ports[1].leftX = -7865;
        ports[0].rightY = -8000;
        ports[1].rightY = 8200;
        ports[0].analog[2] = 32;
        ports[1].analog[2] = 128;
        ports[3].leftX = 16000;
    }
}
void drawWarning()
{
    const ControllerPort &pad = activeApplication->combined;
    assert(warning && pad.leftX == -7865 && pad.rightY == 200);
    assert(pad.buttons == (ButtonA | ButtonX) && pad.analog[2] == 160);
    assert(pad.normalizedRightX == 0.75f);
    ++discDraws;
}
DrawQueue::DrawQueue() {}
void DrawQueue::flush() { ++flushes; }
extern "C" int Present(void *source, void *dest, void *window, void *dirty)
{
    assert(!source && !dest && !window && !dirty && flushes == frames + 1);
    ++frames;
    if (warning && frames == 3)
        throw EndWarningFrames{};
    return 0;
}

static void lostConnection(bool asHost, bool link, bool a, bool b)
{
    sessionClosing = holdFade = sequence = launches = frames = flushes = 0;
    polls = uploads = undos = sprites = submissions = 0;
    provisionalLoss = menuRepeatBlocked = 1;
    connected = link;
    host = asHost;
    online = !asHost;
    pressA = a;
    pressB = b;
    int result = 0;
    assert(openDisconnectNotice(&result) == &disconnect);
    assert(holdFade && sessionClosing && !menuRepeatBlocked);
    assert(disconnect.linkLost == (!online && !link));
    updateDisconnectNotice(&disconnect);
    assert(disconnect.phase == 1 && !frames);
    updateDisconnectNotice(&disconnect);
    assert(frames == 2 && polls == 3 && submissions == (link && host ? 2 : 1));
    assert(layouts[0] == lobbyDialogLayouts + (link ? host ? 56 : 57 : 33));
    if (link && host)
        assert(layouts[1] == lobbyPrompts + 1);
    if (!link && a && !b) {
        assert(launches == 1 && reason == 6 && !result && running && !uploads);
        destroyTask(running);
    } else {
        assert(!launches && result == 10 && !running && uploads == 1 && undos == 1);
    }
}

int main()
{
    dashboard();
    notices();
    lostConnection(true, true, true, false);
    lostConnection(false, true, true, false);
    lostConnection(true, false, false, true);
    lostConnection(false, false, true, false);
    lostConnection(false, false, true, true);
    PlatformApplication app;
    activeApplication = &app;
    frames = flushes = 0;
    try {
        showDiscError(DiscWarning);
        assert(false);
    } catch (EndWarningFrames &) {
        assert(discFrames == 3 && discDraws == 3 && frames == 3);
    }
}
