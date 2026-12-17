#include "fixture_voice_service.h"
#include "hosted_match.h"
#include "friend_menu.h"
#include "game_state.h"
#include "lobby_results.h"
#include "input.h"
#include "debug_text.h"
#include "packet_api.h"
#include <cassert>
#include <cstring>

FriendEntry friends[100];
RecentPlayer recentPlayers[10];
unsigned onlinePort = 2, localPressedButtons;
int friendCount, menuRepeatBlocked;
PacketCursor *packetCursor;

unsigned gameFlags;
int holdFade, joiningInvite;
static FriendMenu menu;
static int opened;
static bool connected, invitation, incoming;
int onlineSessionActive() { return connected; }
int hasIncomingInvite() { return invitation; }
int hasFriendRequest() { return incoming; }
FriendList *openFriendList(int *answer)
{
    assert(answer == &menu.answer && !*answer);
    opened = 1;
    return nullptr;
}
RecentList *openRecentList(int *answer)
{
    assert(answer == &menu.answer && !*answer);
    opened = 2;
    return nullptr;
}

static LobbyPanelTask panel, confirmation, request;
static const SpriteLayout *layouts[20];
static int built, sent, dates, names, layoutIndex[6];
static int closed, finished, submitting, categorySent, status;
static int enumerationToken, feedbackToken;

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (callback == updateFriendMenu) {
        assert(!menu.update && size == sizeof(menu) && priority == 30002);
        menu = {};
        menu.update = callback;
        return &menu;
    }
    assert(size == sizeof(panel) && !std::strcmp(name, "LMain"));
    LobbyPanelTask *task = &panel;
    if (callback == updateFeedbackConfirmation)
        task = &confirmation;
    if (callback == updateFeedbackRequest)
        task = &request;
    if (callback == updatePresenceMenu || callback == updateVoiceMenu)
        assert(priority == 30003);
    else
        assert(priority == (task == &panel ? 30005 : 30006));
    assert(!task->update);
    *task = {};
    task->update = callback;
    return task;
}
void destroyTask(Task *task)
{
    assert(task->update && task != &request);
    task->update = nullptr;
}
void openDialog(DialogBox *box, const SpriteLayout *layout, unsigned depth, int frames)
{
    assert(depth == 0xffffff && frames == 10);
    layoutIndex[box - lobbyDialogs] = layout - lobbyDialogLayouts;
}
int drawDialog(DialogBox *box)
{
    assert(box == lobbyDialogs + 1 || box == lobbyDialogs + 2 ||
           box == lobbyDialogs + 4 || box == lobbyDialogs + 5);
    return 1;
}
void buildSprite(SpritePacket *out, const SpriteLayout *layout)
{
    assert(built < 20);
    layouts[built++] = layout;
    *out = {};
    out->width = layout->width * 16;
    out->height = layout->height * 16;
    out->rgba = layout->rgba;
    out->texture = layout->texture;
}
PacketCursor *setPacketTexture(PacketCursor *cursor, int slot) { return cursor; }
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha)
{
    assert(alpha == 68);
    return cursor;
}
PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *sprite)
{
    ++sent;
    return cursor;
}
extern "C" void GetLocalTime(CalendarTime *time)
{
    time->year = 2004;
    time->month = 3;
    time->day = 8;
}
int drawColoredText(int x, int y, const char *text, int size, unsigned color)
{
    assert(size == 7 && color == 0x80326480);
    if (x == 366) {
        assert((y == 76 || y == 93) && !std::strcmp(text, "Date: 3/ 8/2004"));
        ++dates;
    } else {
        assert(x == 160 && !std::strcmp(text, y == 80 ? "Friend" : "Peer"));
        ++names;
    }
    return 0;
}
extern "C" int XOnlineFriendsEnumerate(unsigned port, void *event, void **handle)
{
    assert(port == 2 && !event && handle == &friendEnumeration);
    *handle = &enumerationToken;
    return 12;
}
extern "C" int XOnlineFriendsEnumerateFinish(void *handle)
{
    assert(handle == &enumerationToken && !closed);
    ++finished;
    return 0;
}
extern "C" int XOnlineTaskClose(void *handle)
{
    assert(finished == 1);
    assert(handle == (closed ? &feedbackToken : &enumerationToken));
    ++closed;
    return 0;
}
int submitPlayerFeedback(int index, int category, void **handle)
{
    assert(index == 4 && handle == &request.handle);
    *handle = &feedbackToken;
    categorySent = category;
    ++submitting;
    return -1;
}
extern "C" int XOnlineTaskContinue(void *handle)
{
    assert(handle == &feedbackToken);
    return status;
}

static void frame(LobbyPanelTask &task, unsigned move = 0, unsigned press = 0)
{
    assert(task.update);
    built = sent = names = dates = 0;
    localMenuButtons = move;
    localPressedButtons = press;
    task.update(&task);
    assert(!task.count);
}

static void friendChanges()
{
    int result = 0;
    menuRepeatBlocked = 1;
    friendCount = 3;
    friends[0].user.id = 0x100000003ULL;
    friends[0].user.flags = 5;
    std::strcpy(friends[0].name, "Friend");
    assert(confirmRemoveFriend(&result, 0) == &panel);
    frame(panel);
    assert(layoutIndex[4] == 5);
    friends[2] = friends[1] = friends[0];
    friends[0].user.high = 2;
    friends[1].user.flags = 6;
    friends[2].user.flags = 9;
    frame(panel, 0, ButtonA | ButtonB);
    assert(panel.player == 2 && names == 1 && sent == 3 && result == 1);
    assert(layouts[0] == friendMenuArt + RemovePrompt);
    frame(panel);
    assert(!panel.update && result == 1);

    result = 0;
    confirmBlockFriend(&result, 2);
    menuRepeatBlocked = 0;
    frame(panel);
    frame(panel, 0, ButtonA);
    assert(layouts[0] == friendMenuArt + BlockPrompt && result == 2);
    frame(panel);
    assert(!panel.update && result == 2);

    result = 0;
    confirmRemoveFriend(&result, 2);
    frame(panel);
    assert(!panel.update && result == 10);
    result = 0;
    menuRepeatBlocked = 1;
    confirmBlockFriend(&result, 2);
    frame(panel);
    --friendCount;
    frame(panel);
    assert(!panel.update && result == 10 && !sent);
}

static void feedback(int choice)
{
    int result = 0;
    std::strcpy(recentPlayers[4].name, "Peer");
    assert(openFeedback(&result, 4) == &panel);
    frame(panel);
    assert(sent == 1 && !built);
    frame(panel);
    assert(layoutIndex[4] == 4 && sent == 1);
    frame(panel, Up);
    assert(!panel.cursor && dates == 1 && names == 1 && built == 12 && sent == 12);
    for (int i = 0; i < choice; ++i)
        frame(panel, Down);
    if (choice == 6)
        frame(panel, Down);
    frame(panel, 0, ButtonA);
    assert(panel.cursor == choice && panel.phase == 11);
    assert(layouts[choice + 3] == friendMenuArt + FirstFeedback + choice);
    assert(panel.sprites[choice + 2].rgba == 0x80808080);
    if (choice >= 2) {
        assert(!panel.answer && confirmation.update);
        frame(confirmation);
        assert(layoutIndex[5] == 3);
        frame(confirmation, 0, ButtonB | ButtonA);
        assert(panel.answer == 1 && dates == 1 && names == 1 && sent == 6);
        assert(layouts[2] == friendMenuArt + FirstFeedback + choice);
        assert(confirmation.sprites[1].corners[0].x == 0x7740);
        assert(confirmation.sprites[1].corners[0].y == 0x8080);
        frame(confirmation);
        frame(panel);
        assert(panel.phase == 10 && !result && !request.update);
        frame(panel, 0, ButtonA);
        frame(confirmation);
        frame(confirmation, 0, ButtonA);
        frame(confirmation);
    }
    assert(!confirmation.update && panel.answer == 2);
    frame(panel);
    assert(result == 10 && request.update && !request.phase);
    frame(panel);
    assert(!panel.update);
    frame(request);
    assert(categorySent == choice && submitting == choice + 1);
    status = 0;
    frame(request);
    assert(request.phase == 1);
    status = choice % 2 ? -1 : 1;
    frame(request);
    assert(request.phase == 2 && request.handle);
    frame(request);
    frame(request);
    assert(!request.handle && closed == choice + 2);
    request = {};
}

int headsetReady, showPresence, voiceActive, voiceDisabled, voiceMode;
VoiceService voiceService;
VoiceMask voiceMasks[5];
static unsigned lastFlags;
static int notifications, rerouted, masksSet;

extern "C" int XOnlineNotificationSetState(unsigned port, unsigned flags, NetworkSessionId id,
                                            unsigned size, void *data)
{
    assert(port == 2 && size == 0 && !data);
    assert(id.low == (advertisingSession ? 5u : 0u));
    assert(id.high == (advertisingSession ? 12u : 0u));
    ++notifications;
    lastFlags = flags;
    return 0;
}
void updateVoiceChat() { ++rerouted; }
int VoiceService::setMask(unsigned port, VoiceMask *mask)
{
    assert(this == &voiceService && port == 2 && mask == voiceMasks + voiceMaskIndex);
    ++masksSet;
    return 0;
}

static void settings()
{
    menuRepeatBlocked = 1;
    hostedMatch.id.low = 5;
    hostedMatch.id.high = 12;
    for (int state = 0; state < 8; ++state) {
        int result = 0;
        advertisingSession = (state >> 1) & 1;
        headsetReady = (state >> 2) & 1;
        showPresence = !(state & 1);
        openPresenceMenu(&result);
        frame(panel);
        frame(panel);
        assert(layoutIndex[2] == 6);
        frame(panel, Down);
        frame(panel, Down);
        assert(panel.cursor == 1 && sent == 4 && layouts[0] == friendMenuArt + FirstPresenceChoice);
        frame(panel, (state & 1) ? Up : 0, ButtonA);
        assert(result == 10 && showPresence == (state & 1));
        assert(lastFlags == unsigned((state & 3) | (headsetReady ? VoiceAvailable : 0)));
        frame(panel);
        assert(!panel.update && notifications == state + 1);
    }

    int result = 0;
    openVoiceMenu(&result);
    frame(panel);
    frame(panel);
    frame(panel, 0, ButtonA);
    assert(panel.phase == 11 && sent == 6);
    frame(panel, Left);
    assert(voiceMode == VoiceOnHeadset && sent == 8);
    assert(layouts[3] == lobbyDialogLayouts + 28 && layouts[4] == lobbyDialogLayouts + 29);
    assert(panel.sprites[3].corners[0].y == 90 * 16);
    frame(panel, 0, ButtonB);
    assert(panel.phase == 10 && voiceMode == VoiceOff && notifications == 8);
    headsetReady = 0;
    for (int i = 1; i <= 3; ++i) {
        frame(panel, 0, ButtonA);
        frame(panel, Right, ButtonA);
        assert(voiceMode == i % 3 && panel.phase == 10 && notifications == 8 + i);
        assert(lastFlags == (voiceMode ? 11u : 3u));
    }
    voiceDisabled = 1;
    frame(panel, 0, ButtonA);
    frame(panel, Right, ButtonA);
    assert(voiceMode == VoiceOff && notifications == 11 && !rerouted);
    voiceDisabled = 0;
    voiceActive = 1;
    frame(panel, 0, ButtonA);
    frame(panel, Right, ButtonA);
    assert(voiceMode == VoiceOnSpeakers && rerouted == 1);
    frame(panel, Down, ButtonA);
    frame(panel, Left);
    assert(voiceMaskIndex == 4 && sent == 8);
    assert(panel.sprites[4].corners[0].y == 102 * 16);
    frame(panel, 0, ButtonB);
    assert(!voiceMaskIndex && !masksSet);
    for (int i = 1; i <= 5; ++i) {
        frame(panel, 0, ButtonA);
        frame(panel, Right, ButtonA);
        assert(masksSet == i && voiceMaskIndex == i % 5);
    }
    assert(notifications == 11 && !result);
    frame(panel, 0, ButtonB | ButtonA);
    frame(panel);
    assert(result == 10 && !panel.update);
}

static void menuFrame(unsigned move = 0, unsigned press = 0)
{
    built = sent = 0;
    localMenuButtons = move;
    localPressedButtons = press;
    assert(menu.update);
    menu.update(&menu);
}

static void mainMenu()
{
    int result = 0;
    menuRepeatBlocked = 0;
    assert(openFriendMenu(&result) == &menu && menuRepeatBlocked);
    menuFrame();
    menuFrame();
    assert(layoutIndex[1] == 1 && menu.phase == 10);
    invitation = incoming = true;
    menuFrame();
    assert(sent == 11 && built == 11 && layouts[0] == friendMenuArt + 8);
    assert(layouts[10] == friendMenuArt + FirstPlayerIcon + IncomingInvite);
    joiningInvite = 1;
    connected = true;
    holdFade = 1;
    menuFrame(Down, ButtonA);
    assert(!menu.cursor && menu.phase == 10 && layouts[0] == friendMenuArt);
    assert(layouts[10] == friendMenuArt + FirstPlayerIcon + IncomingRequest);
    holdFade = 0;
    gameFlags = 0x01000000;
    menuFrame(Down, ButtonB);
    assert(!menu.cursor && !result);
    gameFlags = 0;
    for (int choice = 0; choice < 4; ++choice) {
        menuFrame(choice ? Down : 0, ButtonA);
        assert(menu.cursor == choice && menu.phase == 20 + choice * 10);
        assert(menu.count == 9);
        menuFrame();
        assert(!built && sent == 10 && menu.phase == 21 + choice * 10);
        if (choice < 2) {
            assert(opened == choice + 1);
            menu.answer = 10;
        } else {
            assert(panel.update == (choice == 2 ? updatePresenceMenu : updateVoiceMenu));
            frame(panel);
            frame(panel);
            frame(panel, 0, ButtonB);
            frame(panel);
            assert(!panel.update && menu.answer == 10);
        }
        menuFrame();
        assert(menu.phase == 10 && !menu.count && !result);
    }
    menuFrame(Down, ButtonA);
    assert(menu.phase == 60 && !menu.count && layoutIndex[2] == 0);
    menuFrame();
    menuFrame(0, ButtonB);
    assert(menu.phase == 10 && layouts[0] == lobbyDialogLayouts + 51);
    connected = false;
    menuFrame(Down, ButtonA);
    menuFrame();
    menuFrame(0, ButtonA);
    assert(layouts[0] == lobbyDialogLayouts + 17 && menu.phase == 71);
    for (int i = 0; i < 11; ++i) {
        menuFrame();
        assert(!friendMenuExit && !result);
    }
    menuFrame();
    assert(friendMenuExit && confirmedExit && result == 100);
    menuFrame();
    assert(!menu.update && !sent && result == 100);

    result = 0;
    openFriendMenu(&result);
    menuFrame();
    menuFrame();
    menuFrame(0, ButtonA | ButtonB);
    menuFrame();
    assert(!menu.update && !friendMenuExit && result == 10);
}

int main()
{
    assert(startFriendEnumeration() == 12);
    stopFriendEnumeration();
    stopFriendEnumeration();
    assert(!friendEnumeration && finished == 1 && closed == 1);
    friendChanges();
    settings();
    mainMenu();
    for (int choice = 0; choice < 7; ++choice)
        feedback(choice);

    int result = 0;
    openFeedback(&result, 4);
    frame(panel);
    frame(panel);
    frame(panel, 0, ButtonB | ButtonA);
    assert(result == 10 && panel.phase == 1001 && !request.update);
    menuRepeatBlocked = 0;
    frame(panel);
    assert(!panel.update);
}
