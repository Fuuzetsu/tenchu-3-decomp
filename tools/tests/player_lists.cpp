#include "fixture_voice_service.h"
#include "fixture_online_tasks.h"
#include "friend_menu.h"
#include "input.h"
#include "packet_api.h"
#include "debug_text.h"
#include <cassert>
#include <cstring>

unsigned onlinePort, localPressedButtons, localMenuButtons;
int menuRepeatBlocked = 1, sessionStatus;
SessionUser peerUser;
OnlineTasks onlineTasks;
VoiceService voiceService;
PacketCursor *packetCursor;
static FriendList friendList;
static RecentList recentList;
static Task *running;
static int selected, sent, built, rows;
static bool online;
static const char *names[3], *detail;
static char voice[128];
static const SpriteLayout *layouts[16];

int onlineSessionActive() { return online; }
int OnlineTasks::isMuted(unsigned port, SessionUser user)
{
    assert(port == onlinePort);
    return user.low == 101;
}
int VoiceService::isAudible(SessionUser user, unsigned port)
{
    assert(port == onlinePort && peerUser.id == user.id);
    return online;
}
extern "C" int XOnlineGetTitleName(unsigned, int, int, unsigned short *) { return 0; }
extern "C" unsigned testConvertTitle(char *out, const unsigned short *, unsigned)
{
    *out = 0;
    return 0;
}
FriendActions *openFriendActions(int *result, int index)
{
    assert(result == &friendList.answer && !*result);
    selected = index;
    return nullptr;
}
RecentActions *openRecentActions(int *result, int index)
{
    assert(result == &recentList.answer && !*result);
    selected = index;
    return nullptr;
}
Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(!running && priority == 30003 && !std::strcmp(name, "LMain"));
    if (callback == updateFriendList) {
        assert(size == sizeof(friendList));
        friendList = {};
        running = &friendList;
    } else {
        assert(callback == updateRecentList && size == sizeof(recentList));
        recentList = {};
        running = &recentList;
    }
    running->update = callback;
    return running;
}
void destroyTask(Task *task)
{
    assert(task == running);
    running = nullptr;
}
void openDialog(DialogBox *box, const SpriteLayout *layout, unsigned depth, int frames)
{
    assert(depth == 0xffffff && frames == 10 && box == lobbyDialogs + 2);
    assert(layout == lobbyDialogLayouts + 2);
}
int drawDialog(DialogBox *box)
{
    assert(box == lobbyDialogs + 2);
    return 1;
}
int drawColoredPixelText(int x, int y, const char *text, int size, unsigned color)
{
    assert(x == 314 && y == 64 && size == 7 && color == 0x80326480);
    detail = text;
    return 0;
}
int drawColoredText(int x, int y, const char *text, int size, unsigned color)
{
    assert(size == 7);
    if (x == 198) {
        assert(rows < 3 && y == 124 + 18 * rows);
        assert(color == (detail == text ? 0x80326480 : 0x40326480));
        names[rows++] = text;
    } else {
        assert(x == 314 && (y == 73 || y == 82));
        if (y == 82)
            std::strcpy(voice, text);
    }
    return 0;
}
void buildSprite(SpritePacket *out, const SpriteLayout *layout)
{
    assert(built < 16);
    layouts[built++] = layout;
    *out = {};
    out->texture = layout->texture;
    out->rgba = layout->rgba;
}
PacketCursor *setPacketTexture(PacketCursor *cursor, int slot) { return cursor; }
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha)
{
    assert(alpha == 68);
    return cursor;
}
PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *)
{
    ++sent;
    return cursor;
}
static void frame(unsigned move = 0, unsigned press = 0)
{
    built = sent = rows = 0;
    detail = nullptr;
    localMenuButtons = move;
    localPressedButtons = press;
    running->update(running);
}
static void testFriends()
{
    int result = 0;
    assert(openFriendList(&result) == &friendList);
    frame();
    frame();
    frame(Down, ButtonA);
    assert(!rows && !detail && !friendList.cursor && friendList.phase == 10);
    friendCount = 6;
    frame(Down);
    assert(layouts[0] == friendMenuArt + FriendsHeading && detail == friends[0].name);
    assert(rows == 3 && names[2] == friends[2].name && !friendList.count);
    assert(friendList.sprites[2].corners[0].x == 368 * 16);
    assert(friendList.sprites[3].corners[0].x == 414 * 16);
    assert(friendList.sprites[7].corners[0].y == 158 * 16);

    // The two indices refer to different users. Only the recent player is muted.
    peerUser = friends[1].user;
    peerUser.flags |= 4;
    online = true;
    frame();
    assert(detail == friends[1].name && !std::strcmp(voice, "Voice:Mute  "));
    assert(layouts[6] == friendMenuArt + FirstPlayerIcon + VoiceMuted);
    online = false;
    frame(Down);
    assert(!std::strcmp(voice, "Voice:On  "));
    assert(friendList.cursor == 2 && friendList.firstRow == 1);
    for (int i = 0; i < 5; ++i)
        frame(Down);
    assert(friendList.cursor == 5 && friendList.firstRow == 3 && detail == friends[5].name);
    frame(Up);
    frame(Up);
    assert(friendList.firstRow == 2 && friendList.cursor == 3);

    frame(0, ButtonA);
    assert(selected == 3 && friendList.phase == 11 && friendList.count == 12);
    frame();
    assert(!built && sent == 13);
    friendList.answer = 10;
    frame();
    assert(friendList.phase == 10 && !friendList.count && !result);
    frame(0, ButtonA);
    friendList.answer = 15;
    frame();
    assert(result == 15 && friendList.phase == 12 && sent == 1);
    menuRepeatBlocked = 0;
    frame();
    assert(!running && result == 15);

    menuRepeatBlocked = 1;
    result = 0;
    openFriendList(&result);
    frame();
    frame();
    frame(0, ButtonA);
    friendList.answer = 11;
    menuRepeatBlocked = 0;
    frame();
    assert(!running && result == 11);
}
static void testRecent()
{
    int result = 0;
    menuRepeatBlocked = 1;
    recentCount = 5;
    peerUser = recentPlayers[4].user;
    assert(openRecentList(&result) == &recentList);
    frame();
    frame();
    frame();
    assert(layouts[0] == friendMenuArt + RecentHeading && rows == 3);
    assert(names[0] == recentPlayers[4].name && names[2] == recentPlayers[2].name);
    online = true;
    frame(Down);
    assert(layouts[0] == friendMenuArt + PeerHeading);
    assert(recentList.sprites[2].rgba == 0x804f4f80);
    assert(recentList.sprites[3].rgba == 0x40808080);
    assert(recentList.sprites[4].rgba == 0x40808080);
    frame(Down);
    assert(recentList.cursor == 2 && recentList.firstRow == 1);
    frame(0, ButtonA);
    assert(selected == 2 && recentList.phase == 11 && recentList.count);
    assert(detail == recentPlayers[2].name && names[0] == recentPlayers[3].name);
    recentList.answer = 10;
    frame();
    assert(recentList.phase == 10 && !recentList.count);
    frame(0, ButtonB);
    frame();
    assert(!running && result == 10);
}
int main()
{
    for (int i = 0; i < 6; ++i) {
        friends[i].user.low = i + 1;
        friends[i].state = FriendOnline | FriendVoice;
        recentPlayers[i].user.low = 100 + i;
    }
    testFriends();
    testRecent();
}
