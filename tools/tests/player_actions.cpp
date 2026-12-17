#include "fixture_voice_service.h"
#include "fixture_online_tasks.h"
#include "hosted_match.h"
#include "friend_menu.h"
#include "input.h"
#include "packet_api.h"
#include "debug_text.h"
#include <cassert>
#include <cstring>

unsigned onlinePort = 2, localPressedButtons, localMenuButtons;
int menuRepeatBlocked, hostingLobby, holdFade;
SessionUser peerUser, selectedFriend;
OnlineTasks onlineTasks;
VoiceService voiceService;
PacketCursor *packetCursor;
static FriendActions direct;
static RecentActions recent;
static Task *running;
static bool host, online, muted;
static int serviceMute, voiceUpdates, voice, result, operation, row, dialogRow, sent, feedback;
static const char *nameShown;

int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
int voiceState() { return voice; }
void updateVoiceChat() { ++voiceUpdates; }
int OnlineTasks::isMuted(unsigned port, SessionUser user) { return muted; }
int OnlineTasks::mute(unsigned port, SessionUser user)
{
    assert(port == onlinePort && user.id == peerUser.id && !muted);
    muted = true;
    return 0;
}
int OnlineTasks::unmute(unsigned port, SessionUser user)
{
    assert(port == onlinePort && user.id == peerUser.id && muted);
    muted = false;
    return 0;
}
int VoiceService::setMuted(SessionUser user, unsigned port, int value)
{
    assert(port == onlinePort && user.id == peerUser.id && value == muted);
    serviceMute = value;
    return 0;
}
static int record(int action, FriendEntry *entry)
{
    assert(operation == -1);
    operation = action;
    row = entry - friends;
    return 0;
}
extern "C" int XOnlineFriendsGameInvite(unsigned port, NetworkSessionId id, int count, FriendEntry *entry)
{
    assert(port == onlinePort && id.high == 13 && count == 1);
    return record(InviteToGame, entry);
}
extern "C" int XOnlineFriendsRevokeGameInvite(unsigned, NetworkSessionId, int, FriendEntry *entry)
{
    return record(CancelGameInvite, entry);
}
extern "C" int XOnlineFriendsAnswerGameInvite(unsigned, FriendEntry *entry, int answer)
{
    assert(answer == 0);
    return record(DeclineGameInvite, entry);
}
extern "C" int XOnlineFriendsRequest(unsigned port, SessionUser user)
{
    assert(port == onlinePort && user.id == recentPlayers[1].user.id);
    operation = SendFriendRequest;
    return 0;
}
extern "C" int XOnlineFriendsAnswerRequest(unsigned, FriendEntry *entry, int answer)
{
    return record(answer == 2 ? BlockFriendRequest : answer ? AcceptFriendRequest : DeclineFriendRequest,
                  entry);
}
extern "C" int XOnlineFriendsRemove(unsigned, FriendEntry *entry)
{
    return record(DeleteFriend, entry);
}
LobbyPanelTask *confirmRemoveFriend(int *answer, int index)
{
    assert(!*answer);
    dialogRow = index;
    return nullptr;
}
LobbyPanelTask *confirmBlockFriend(int *answer, int index)
{
    assert(!*answer);
    dialogRow = index;
    return nullptr;
}
LobbyPanelTask *openFeedback(int *answer, int index)
{
    assert(answer == &recent.answer && !*answer);
    feedback = index;
    return nullptr;
}

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(!running && priority == 30004 && !std::strcmp(name, "LMain"));
    if (callback == updateFriendActions) {
        assert(size == sizeof(direct));
        direct = {};
        running = &direct;
    } else {
        assert(callback == updateRecentActions && size == sizeof(recent));
        recent = {};
        running = &recent;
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
    assert(depth == 0xffffff && frames == 10);
    assert(box == lobbyDialogs + 3 ? layout == lobbyDialogLayouts + 3 :
           box == lobbyDialogs + 4 && layout == lobbyDialogLayouts);
}
int drawDialog(DialogBox *box) { return 1; }
int drawColoredPixelText(int x, int y, const char *text, int size, unsigned color)
{
    assert(x == 160 && y == 91 && size == 7 && color == 0x80326480);
    nameShown = text;
    return 0;
}
void buildSprite(SpritePacket *out, const SpriteLayout *layout)
{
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
    sent = 0;
    localMenuButtons = move;
    localPressedButtons = press;
    running->update(running);
}
static void openMenu(unsigned state, bool history = false)
{
    operation = row = dialogRow = feedback = -1;
    menuRepeatBlocked = 1;
    hostingLobby = host;
    joiningFriend = inviteCancelled = result = 0;
    friendCount = 3;
    recentCount = 2;
    friends[0].user.low = 5;
    friends[1].user.low = 6;
    friends[2].user.low = 7;
    friends[2].state = state;
    if (history)
        openRecentActions(&result, 1);
    else
        openFriendActions(&result, 2);
    frame();
    frame();
    frame();
    assert(nameShown == (history ? recentPlayers[1].name : friends[2].name));
}
static void closed()
{
    frame();
    assert(!running && result == 10);
}

static void invitations()
{
    host = true;
    openMenu(FriendOnline);
    assert(direct.actionCount == 2 && direct.actions[0] == InviteToGame);
    assert(direct.sprites[1].corners[0].y == 115 * 16);
    frame(0, ButtonA);
    assert(operation == InviteToGame && row == 2 && selectedFriend.low == 7);
    closed();

    host = false;
    choosingInvite = 1;
    openMenu(FriendOnline);
    frame(0, ButtonA);
    frame();
    assert(!running && result == 11 && !menuRepeatBlocked && operation == -1);
    choosingInvite = 0;

    openMenu(InviteSent);
    frame(0, ButtonA);
    assert(direct.phase == 20);
    frame(0, ButtonB);
    assert(direct.phase == 10 && operation == -1);
    frame(0, ButtonA);
    holdFade = 1;
    frame(0, ButtonA);
    assert(!holdFade && inviteCancelled && operation == CancelGameInvite && sent == 3);
    closed();

    openMenu(InviteReceived);
    assert(direct.actions[0] == AcceptGameInvite && direct.actions[1] == DeclineGameInvite);
    frame(0, ButtonA);
    assert(joiningFriend && byInvitation && acceptedInvite.sender.user.low == 7);
    closed();
    openMenu(InviteReceived);
    frame(Down, ButtonA);
    assert(operation == DeclineGameInvite);
    closed();
    openMenu(FriendJoinable);
    frame(0, ButtonA);
    assert(joiningFriend && !byInvitation && acceptedInvite.sender.state == FriendJoinable);
    closed();
}

static void friendChanges()
{
    openMenu(FriendOnline);
    assert(direct.actionCount == 1 && direct.actions[0] == DeleteFriend);
    friends[0] = friends[2];
    friends[2].user.low = 9;
    frame(0, ButtonA);
    assert(direct.phase == 12 && dialogRow == 0);
    direct.answer = 1;
    frame();
    assert(direct.phase == 10 && operation == -1);
    frame(0, ButtonA);
    direct.answer = 2;
    frame();
    assert(operation == DeleteFriend && row == 0);
    closed();

    openMenu(RequestReceived);
    assert(direct.actionCount == 3 && direct.actions[2] == BlockFriendRequest);
    frame(Down);
    frame(Down, ButtonA);
    assert(direct.phase == 13 && dialogRow == 2);
    direct.answer = 2;
    frame();
    assert(operation == BlockFriendRequest && row == 2);
    closed();

    openMenu(RequestSent);
    frame(0, ButtonA);
    assert(operation == DeleteFriend && direct.phase == 13 && !result);
    --friendCount;
    closed();
}

static void historyActions()
{
    recentPlayers[1].user.low = 12;
    openMenu(0, true);
    assert(recent.actionCount == 3 && recent.actions[0] == SendFriendRequest);
    frame(0, ButtonA);
    assert(operation == SendFriendRequest);
    closed();

    recentPlayers[1].user.low = 7;
    openMenu(RequestReceived, true);
    assert(recent.actionCount == 5 && recent.actions[3] == RequestFeedback);
    frame(Down);
    frame(Down, ButtonA);
    assert(dialogRow == 2 && recent.phase == 13);
    recent.answer = 2;
    frame();
    // The confirmed friend is in row two. Retail acts on row one.
    assert(operation == BlockFriendRequest && row == 1);
    closed();

    openMenu(RequestReceived, true);
    frame(0, ButtonA);
    assert(operation == AcceptFriendRequest && row == 2);
    closed();
    openMenu(RequestReceived, true);
    frame(Down, ButtonA);
    assert(operation == DeclineFriendRequest && row == 2);
    closed();
    openMenu(RequestSent, true);
    frame(Down, ButtonA);
    assert(operation == DeleteFriend && row == 2);
    closed();

    openMenu(FriendOnline, true);
    frame(0, ButtonA);
    assert(recent.phase == 12 && feedback == 1);
    recent.answer = 10;
    frame();
    assert(recent.phase == 10);
    recentPlayers[0] = recentPlayers[1];
    recentPlayers[1].user.low = 12;
    frame();
    assert(recent.player == 1 && recent.actions[0] == SendFriendRequest);
    recentPlayers[0].user.low = 0;
    closed();
}

static void muteChanges()
{
    online = true;
    voice = VoiceHasHeadset;
    recentPlayers[1].user.low = 7;
    peerUser = recentPlayers[1].user;
    openMenu(FriendOnline, true);
    frame(Down, ButtonA);
    assert(recent.phase == 11 && recent.actions[1] == EditMute);
    frame(Right);
    assert(recent.muteChoice && !muted && sent == 8);
    frame(0, ButtonB);
    assert(!recent.muteChoice && recent.phase == 10);
    frame(0, ButtonA);
    frame(Left, ButtonA);
    assert(muted && serviceMute == 1 && voiceUpdates == 1);
    voice = VoiceRestricted;
    frame(0, ButtonA);
    frame(Right, ButtonA);
    assert(!muted && serviceMute == 1 && voiceUpdates == 2);
    frame(0, ButtonB);
    closed();
}

int main()
{
    hostedMatch.id = {2, 13};
    invitations();
    friendChanges();
    historyActions();
    muteChanges();
}
