#include "fixture_online_tasks.h"
#include "hosted_match.h"
#include <cstdarg>
#include "friends.h"
#include "lobby_display.h"
#include "debug_text.h"
#include <cassert>
#include <cstring>

static_assert(sizeof(FriendEntry) == 86 && sizeof(RecentPlayer) == 28);
static_assert(sizeof(AcceptedInvite) == 100 && sizeof(NetworkSessionId) == 8);

OnlineTasks onlineTasks;
SessionUser peerUser;
unsigned onlinePort = 3;
int sessionStatus;
char hostName[16] = "Host", guestName[16] = "Guest";
unsigned char storageDeviceType;

static bool host, online, muted, started, loaded;
static int status, polls, textDraws, lastY, requests;
static unsigned lastTitle;
static const char *lastText;
static const char *title = "Game";
static const SessionUser recipient = {1, 2, 3};
static const SpriteLayout *built[6];
static int spriteCount;

int isSessionHost() { return host; }
int onlineSessionActive() { return online; }
int OnlineTasks::isMuted(unsigned port, SessionUser user)
{
    assert(port == onlinePort);
    return muted;
}
int XOnlineStartup(void *params)
{
    assert(!started && !params);
    started = true;
    return 0;
}
int XOnlineCleanup()
{
    assert(started);
    started = false;
    return 0;
}
int XOnlineFriendsGetAcceptedGameInvite(AcceptedInvite *invite)
{
    assert(started && invite == &acceptedInvite);
    invite->sender.state = InviteReceived | FriendVoice;
    invite->recipient = recipient;
    return status;
}
unsigned XGetDevices(void *type)
{
    assert(started && type == &storageDeviceType);
    return 1;
}
int XGetDeviceEnumerationStatus() { return ++polls < 3; }
int XOnlineGetUsers(SessionAccount *accounts, int *count)
{
    assert(started && polls >= 3);
    *count = loaded ? 3 : 2;
    accounts[0].user = {1, 2, 0};
    accounts[1].user = {1, 9, 3};
    accounts[2].user = {1, 2, 0x10003};
    std::strcpy(accounts[0].name, "Wrong flags");
    std::strcpy(accounts[1].name, "Wrong ID");
    std::strcpy(accounts[2].name, "Account");
    return 0;
}
int XOnlineGetTitleName(unsigned id, int language, int size, unsigned short *out)
{
    assert(language == 1 && (size == 16 || size == 1000));
    lastTitle = id;
    int i = 0;
    while (title[i]) {
        out[i] = title[i];
        ++i;
    }
    out[i] = 0;
    return 0;
}
extern "C" unsigned testConvertTitle(char *out, const unsigned short *in, unsigned size)
{
    unsigned i = 0;
    for (; i < size && in[i]; ++i)
        out[i] = (char)in[i];
    assert(i < size);
    out[i] = 0;
    return i;
}
int drawTextAtDepth(int x, int y, unsigned depth, const char *text, int size, unsigned color)
{
    assert(x == 84 && size == 3 && color == 0x80326480 && depth == 0x8ffffff);
    ++textDraws;
    lastY = y;
    lastText = text;
    return 1;
}
void openDialog(DialogBox *box, const SpriteLayout *layout, unsigned depth, int frames)
{
    assert(box == &lobbyDialogs[2] && layout == &lobbyDialogLayouts[9]);
    assert(depth == 0xffffff && frames == 10);
    box->layout = layout;
}
int drawDialog(DialogBox *box) { return box->layout == &lobbyDialogLayouts[9]; }
void buildSprite(SpritePacket *packet, const SpriteLayout *layout)
{
    assert(spriteCount < 6);
    built[spriteCount++] = layout;
    *packet = {};
    packet->corners[1].x = layout->width << 4;
    packet->corners[1].y = layout->height << 4;
}

static void display()
{
    status = 1;
    queryOnlineState();
    assert(!started && !accountNoticePending());
    status = 0;
    queryOnlineState();
    assert(accountNoticePending() && acceptedInviteFlags() == InviteReceived);
    loaded = true;
    findAccountName();
    assert(!started && polls == 3 && !std::strcmp(inviteAccountName, "Account"));
    drawAccountName(84, 213);
    assert(textDraws == 1 && lastY == 106 && lastText == inviteAccountName);
    loaded = false;
    findAccountName();
    assert(!inviteAccountName[0]);
    drawSessionName(84, -17, 0x8ffffff, 3, 0x80326480, 1);
    assert(lastY == -8 && lastText == hostName);
    drawSessionName(84, 212, 0x8ffffff, 3, 0x80326480, 0);
    assert(lastY == 106 && lastText == guestName);
    openLobbyDialog(9, 2);
    assert(drawLobbyDialog(2) && !drawLobbyDialog(1));

    SpritePacket sprites[6];
    assert(buildLobbyNumber(sprites, 0, 200, 80) == 1 && built[0] == lobbyDigits);
    spriteCount = 0;
    assert(buildLobbyNumber(sprites, 1000000, 200, 80) == 6);
    for (int i = 0; i < 6; ++i) {
        assert(built[i] == lobbyDigits + 9 && sprites[i].corners[0].x == (200 - 16 * i) * 16);
        assert(sprites[i].corners[1].y == 104 * 16);
    }
    spriteCount = 0;
    assert(buildSmallLobbyNumber(sprites, 42, 200, 80, 0x80808080) == 2);
    assert(built[0] == lobbyDigits + 12 && built[1] == lobbyDigits + 14);
    assert(sprites[0].corners[1].x == (1728 + 200) * 16);
    assert(sprites[1].corners[0].x == (1728 + 184) * 16);
    assert(sprites[1].corners[1].y == (1936 + 92) * 16);
    spriteCount = 0;
    assert(buildSmallLobbyNumber(sprites, 12, 200, 80, 0xff112233) == 2);
    assert(built[0] == lobbyDigits + 2 && built[1] == lobbyDigits + 1);
    assert(sprites[0].rgba == 0xff112233);
}

static void history()
{
    assert(findInviteSender(recipient) == -1);
    for (unsigned i = 0; i < 11; ++i) {
        host = (i & 1) != 0;
        peerUser = {i, 77, 2};
        rememberPeer();
    }
    assert(recentCount == 10 && recentPlayers[0].user.low == 1);
    assert(!std::strcmp(recentPlayers[0].name, guestName));
    assert(!std::strcmp(recentPlayers[9].name, hostName));
    peerUser = {5, 77, 0x40002};
    rememberPeer();
    assert(recentCount == 10 && recentPlayers[4].user.low == 6 && recentPlayers[9].user.low == 5);
    assert(recentFriendIndex(9) == -1 && recentIcon(9) == NoPlayerIcon);
    friendCount = 3;
    friends[0].user = {5, 77, 3};
    friends[1].user = {5, 77, 2};
    friends[1].invitedTitle = 84;
    friends[2].invitedTitle = 45;
    assert(findInviteSender(peerUser) == 1 && recentFriendIndex(9) == 1);
    assert(findInviteSender(recipient) == 2 && recentFriendIndex(8) == -1);
    assert(recentIcon(9) == OnlineFriend && friendIcon(1) == NoPlayerIcon);

    char text[128];
    selectedFriend = recipient;
    getInviteTitle(text);
    assert(lastTitle == 45 && !std::strcmp(text, "Game"));
    title = "";
    selectedFriend = peerUser;
    getInviteTitle(text);
    assert(lastTitle == 84 && !std::strcmp(text, "Game"));

    friends[1].state = FriendOnline | FriendVoice | InviteReceived;
    assert(friendVoiceIcon(1) == VoiceHeadset && friendIcon(1) == IncomingInvite);
    assert(hasIncomingInvite() && !hasOutgoingInvite());
    friendLabel(1, text);
    assert(!std::strcmp(text, "Wants to play "));
    title = "Game";
    friendLabel(1, text);
    assert(!std::strcmp(text, "Wants to play Game."));
    joiningInvite = 1;
    assert(friendIcon(1) == OnlineFriend);
    friendLabel(1, text);
    assert(!std::strcmp(text, "Online"));
    joiningInvite = 0;
    friends[1].state = FriendOnline | FriendVoice | InviteSent;
    assert(hasOutgoingInvite() && friendIcon(1) == OutgoingInvite);
    friendVoiceLabel(1, text);
    assert(!std::strcmp(text, "Voice:On  Invited to play"));
    friends[1].state |= InviteAnswered;
    assert(!hasOutgoingInvite() && friendIcon(1) == OnlineFriend);
    friends[1].state |= RequestReceived | RequestSent;
    assert(hasFriendRequest() && recentIcon(9) == IncomingRequest);
    recentLabel(9, text);
    assert(!std::strcmp(text, "Wants to be your friend"));
    friendVoiceLabel(1, text);
    assert(!std::strcmp(text, "You asked to be friend"));
    assert(recentVoiceIcon(9) == NoPlayerIcon);
    online = true;
    const int icons[] = {VoiceHeadset, VoiceSpeakers, NoPlayerIcon, NoPlayerIcon,
                         VoiceSpeakers, VoiceHeadset, NoPlayerIcon};
    for (sessionStatus = 0; sessionStatus <= 6; ++sessionStatus)
        assert(recentVoiceIcon(9) == icons[sessionStatus]);
    muted = true;
    assert(friendVoiceIcon(1) == VoiceMuted && recentVoiceIcon(9) == VoiceMuted);
    recentVoiceLabel(9, text);
    assert(!std::strcmp(text, "Voice:Mute  "));
    sessionStatus = 4;
    recentVoiceLabel(9, text);
    assert(!std::strcmp(text, "Voice through TV  "));
}

static void check(unsigned port, FriendEntry *entry)
{
    assert(port == 3 && entry == friends + 1);
    ++requests;
}
int XOnlineFriendsGameInvite(unsigned port, NetworkSessionId id, int count, FriendEntry *entry)
{
    check(port, entry);
    assert(count == 1 && sameSession(id, hostedMatch.id));
    return 10;
}
int XOnlineFriendsRevokeGameInvite(unsigned port, NetworkSessionId id, int count, FriendEntry *entry)
{
    check(port, entry);
    assert(count == 1 && sameSession(id, hostedMatch.id));
    return 11;
}
int XOnlineFriendsAnswerGameInvite(unsigned port, FriendEntry *entry, int answer)
{
    check(port, entry);
    return 12 + answer;
}
int XOnlineFriendsAnswerRequest(unsigned port, FriendEntry *entry, int answer)
{
    check(port, entry);
    return 14 + answer;
}
int XOnlineFriendsRemove(unsigned port, FriendEntry *entry)
{
    check(port, entry);
    return 17;
}
int XOnlineFriendsRequest(unsigned port, SessionUser user)
{
    assert(port == 3 && !std::memcmp(&user, &peerUser, sizeof(user)));
    ++requests;
    return 18;
}

extern "C" int testFormatName(wchar_t *out, const wchar_t *format, ...)
{
    assert(format[0] == '%' && format[1] == 'S' && !format[2]);
    va_list args;
    va_start(args, format);
    const char *name = va_arg(args, char *);
    assert(!std::strcmp(name, "Host"));
    int n = 0;
    while (*name)
        out[n++] = *name++;
    out[n] = 0;
    va_end(args);
    return n;
}
extern "C" int XOnlineFeedbackSubmit(unsigned port, SessionUser user, int category,
                                     wchar_t **name, void *event, void **handle)
{
    assert(port == 3 && !std::memcmp(&user, &peerUser, sizeof(user)));
    assert(!event && (*name)[0] == L'H' && (*name)[3] == L't' && !(*name)[4]);
    *handle = &host;
    return category;
}

int main()
{
    hostedMatch.id = {22, 99};
    display();
    history();
    int expected[] = {5, 6, 0, 1, 3, 4, 2};
    for (int i = 0; i < 7; ++i) {
        void *handle = nullptr;
        assert(submitPlayerFeedback(9, i, &handle) == expected[i]);
        assert(handle == &host);
    }
    friends[1].session = hostedMatch.id;
    assert(!inviteFriend(1) && !requests);
    for (int i = 0; i < 8; ++i) {
        ++friends[1].session.bytes[i];
        assert(inviteFriend(1) == 10);
        --friends[1].session.bytes[i];
    }
    assert(cancelInvite(1) == 11);
    assert(acceptGameInvite(1) == 13 && declineGameInvite(1) == 12);
    assert(acceptFriend(1) == 15 && declineFriend(1) == 14 && blockFriend(1) == 16);
    assert(removeFriend(1) == 17 && requestFriend(9) == 18 && requests == 16);
}
