#include "fixture_voice_service.h"
#include "fixture_online_tasks.h"
#include "online_lobby.h"
#include "audio.h"
#include "debug_text.h"
#include "fade.h"
#include "friend_menu.h"
#include "game_state.h"
#include "input.h"
#include "leaderboard.h"
#include "loading.h"
#include "match_search.h"
#include "mission.h"
#include "packet_api.h"
#include "save.h"
#include "save_task.h"
#include "scene_actor.h"
#include "texture_cache.h"
#include <cassert>
#include <cstdio>
#include <cstring>

using namespace LobbyPhase;

unsigned menuButtons[2], pressedButtons[2], gameFlags, onlinePort = 2;
unsigned microphonePorts, headphonePorts, hostAddress;
unsigned char storageDeviceType, microphoneType, headphoneType;
int menuRepeatBlocked, loadingScreenActive, jointPlayback, lobbySpinner;
int signedIn, holdFade, returningToLobby, resumeLobby, leaderboardActive;
int sessionHost, sessionConnected, sessionExit, sessionInterrupted, sessionMode;
int sessionQuality, sessionBusy, sessionClosing, sessionDisconnected, sessionStatus;
int onlineEnabled, onlineTasksActive, socketsOpen, streamConnected, guestAccepted;
int voiceMode, speakerOutput, voiceActive, voiceRegistered, voiceDisabled;
int voiceMaskIndex, headsetReady, showPresence, updatingLobby, advertisingSession;
int joiningFriend, choosingInvite, byInvitation, invitePending, joinCancelled;
int guestRank, guestPoints;
signed char savedStealthKills;
char guestName[16], hostName[16];
PacketCursor *packetCursor;
SessionAccount localAccount;
SessionUser selectedFriend, peerUser;
NetworkSessionId joinedSession;
StatRequest statRequests[2];
OnlineTasks onlineTasks;
SessionTimer recordTimer;
SessionSocket streamSocket(1);
VoiceService voiceService;
TextureCache textureCache;
SaveBuffer gameSave;
void *idleVoiceMode, *friendEnumeration;

static LobbyTask lobby;
static unsigned result, now, signals, sent;
static int submitted, panels, pressed, destroyed, sessions, notices, disconnects;
static int connected, failure, packet, lastReply, cancels, joins, losses, updates, inviteCount;
static int music, dashboard, alert, active, deviceChange, totalAccounts, logonResult;
static int logon, startup, enumeration, reading, match, searching;
static void *pending;
static int statsRead, polls, cleaned, retired, voices;
static bool link = true;
static SessionAccount users[4];
static LobbyNotice notice;
static long long low, high;
static MatchResult row, *rows[] = {&row};
static ProbeBatch probes;
static unsigned available;
static float elapsed;
static const SpriteLayout *indicator;

SessionTimer::SessionTimer() {}
void SessionTimer::restart() { assert(this == &lobby.notificationTimer); elapsed = 0; }
void SessionTimer::stop() { assert(this == &recordTimer); }
float SessionTimer::seconds() { return elapsed; }
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
void TextureCache::releaseGroup(const char *file) { assert(!std::strcmp(file, "live_E.con")); }
SessionSocket::SessionSocket(int fd) : handle(fd) {}
SessionSocket::~SessionSocket() {}
int SessionSocket::listen(int backlog) { assert(backlog == 0x7fffffff); return 0; }
int SessionSocket::connect(SessionEndpoint *to)
{
    assert(to->family == 2 && to->port == htons(1002) && to->address == hostAddress);
    return 0;
}
void SessionSocket::select(int *read, int *write, int *error)
{
    assert(!read);
    *write = connected;
    *error = failure;
}

void openDialog(DialogBox *box, const SpriteLayout *layout, unsigned depth, int frames)
{
    assert(box == lobbyDialogs && depth == 0xffffff && frames == 10);
    box->layout = layout;
}
int drawDialog(DialogBox *box) { assert(box == lobbyDialogs); ++panels; return 1; }
void buildSprite(SpritePacket *sprite, const SpriteLayout *layout)
{
    *sprite = {};
    sprite->texture = layout->texture;
    sprite->rgba = layout->rgba;
    if (sprite == &lobby.indicator)
        indicator = layout;
}
void prepareSprite(SpritePacket *, int count) { assert(count == 2); }
void setTextDepth(unsigned depth) { assert(depth == 0xffffff); }
int setTextMode(unsigned short mode) { assert(mode == 1); return 1; }
int drawColoredPixelText(int, int, const char *text, int, unsigned)
{
    assert(std::strlen(text) < 32);
    return 0;
}
void drawLobbySpinner(int enabled) { assert(enabled == lobbySpinner); }
PacketCursor *setPacketTexture(PacketCursor *out, int) { return out; }
PacketCursor *setPacketBlend(PacketCursor *out, unsigned mode) { assert(mode == 68); return out; }
PacketCursor *submitSprite(PacketCursor *out, const SpritePacket *) { ++submitted; return out; }

unsigned short changeGameMode(unsigned short mode) { assert(mode == TitleScreen); return mode; }
unsigned short getGameMode() { return TitleScreen; }
int playChannelEffect(unsigned short id, unsigned char, unsigned short, unsigned short)
{
    assert(id == 39);
    return ++pressed;
}
int playMusic(unsigned short track) { assert(track == 10); music = MusicPlaying; return 1; }
int loadLoopingMusic(unsigned short track) { assert(track == 10); return 1; }
int musicState() { return music; }
int closeMusic() { music = MusicIdle; return 1; }
int fadeMusic(unsigned short rate) { assert(rate == 550); music = MusicStopped; return 1; }
void startFade(int frames, FadeMode mode) { assert(frames == 30 && mode == ToBlack); }
int fadeComplete() { return 1; }
void destroyTask(Task *task) { assert(task == &lobby); ++destroyed; }
int launchDashboard(int reason) { dashboard = reason; return 1; }

int startSessionNetwork() { return 0; }
int openSessionSockets() { ++sessions; return 1; }
void closeSessionSockets() { streamConnected = 0; }
unsigned sessionMilliseconds() { return now; }
void pollLinkStatus() {}
int linkActive() { return link; }
int isSessionHost() { return sessionHost; }
int onlineSessionActive() { return active; }
void sendSessionSignals() {}
unsigned sessionSignals() { return signals; }
void clearSessionSignal(unsigned bits) { signals &= ~bits; }
void queueSessionSignal(unsigned bits) { sent |= bits; }
int receiveJoinPacket() { int message = packet; packet = 0; return message; }
int cancelJoin() { return ++cancels; }
int sendJoinRequest() { return ++joins; }
int sendJoinReply(int accepted, int mode) { assert(!accepted || mode == sessionMode); return lastReply = accepted; }
void applyProvisionalLoss() { ++losses; }
LobbyUpdateTask *beginLobbyUpdate(int send) { assert(!send); ++updates; return nullptr; }

int startVoiceChat() { ++voices; voiceActive = 1; return 1; }
int voiceState() { return VoiceHasHeadset; }
void beginVoiceSession() {}
unsigned presenceFlags() { return onlineEnabled && sessionConnected ? Playing : Online; }
int VoiceService::registerRemote(SessionUser who) { assert(who.id == peerUser.id); return 0; }
int VoiceService::setPriority(SessionUser who, unsigned port, int priority)
{
    assert(who.id == peerUser.id && port == onlinePort && priority >= 0 && priority < 10);
    return 0;
}
int VoiceService::unregisterRemotes() { return 0; }
int VoiceService::stop() { return 0; }
int VoiceService::unregisterLocal(unsigned) { return 0; }
int VoiceService::setMode(unsigned, void *) { return 0; }
int VoiceService::setMuted(SessionUser, unsigned, int) { return 0; }
int OnlineTasks::start() { return 0; }
int OnlineTasks::startMuteList(unsigned port) { assert(port == onlinePort); return 0; }
int OnlineTasks::stopMuteLists() { return 0; }
void OnlineTasks::stop() {}
int OnlineTasks::isMuted(unsigned, SessionUser) { return 0; }

int startFriendEnumeration() { friendEnumeration = &enumeration; return 1; }
void stopFriendEnumeration() { friendEnumeration = nullptr; }
int acceptFriend(int index) { assert(index == 0); return 0; }
int acceptGameInvite(int index) { assert(index == 0); return 0; }
int declineGameInvite(int index) { assert(index == 0); return 0; }
int cancelInvite(int index) { assert(index == 0); friends[index].state = 0; return 0; }
int inviteFriend(int index) { assert(index == 0); ++inviteCount; friends[index].state = InviteSent; return 0; }
FriendMenu *openFriendMenu(int *answer)
{
    assert(answer == &lobby.friendResult);
    menuRepeatBlocked = 1;
    return nullptr;
}
FriendList *openFriendList(int *answer) { assert(answer == &lobby.friendResult); return nullptr; }
Leaderboard *openLeaderboard(int *answer) { assert(answer == &lobby.noticeResult); return nullptr; }
LobbyNoticeTask *openLobbyNotice(int *answer, LobbyNotice info)
{
    assert(answer == &lobby.noticeResult && !*answer);
    notice = info;
    ++notices;
    holdFade = 1;
    return nullptr;
}
DisconnectTask *openDisconnectNotice(int *answer)
{
    assert(answer == &lobby.noticeResult && !*answer);
    ++disconnects;
    sessionClosing = 1;
    return nullptr;
}

unsigned XGetDevices(void *) { return 1u << onlinePort; }
int XGetDeviceEnumerationStatus() { return 0; }
int XGetDeviceChanges(void *device, unsigned *, unsigned *)
{
    assert(device == &storageDeviceType);
    int changed = deviceChange;
    deviceChange = 0;
    return changed;
}
int XOnlineGetUsers(SessionAccount *out, int *count)
{
    *count = totalAccounts;
    for (int i = 0; i < *count; ++i) {
        out[i] = {};
        std::strcpy(out[i].name, "Tester");
        out[i].user.low = 100 + i;
        out[i].options = 1;
        std::memcpy(out[i].passcode, "\5\6\11\12", 4);
    }
    return 0;
}
int XOnlineLogon(SessionAccount *in, unsigned *services, unsigned count, void *event, void **handle)
{
    assert(!event && !*handle && count == 4);
    assert(services[0] == 6 && services[1] == 8 && services[2] == 7 && services[3] == 2);
    for (int i = 0; i < 4; ++i)
        assert(in[i].user.id == (unsigned(i) == onlinePort ? localAccount.user.id : 0));
    std::memcpy(users, in, sizeof(users));
    *handle = &logon;
    return 0;
}
int XOnlineLogonTaskGetResults(void *handle) { assert(handle == &logon); return logonResult; }
SessionAccount *XOnlineGetLogonUsers() { return users; }
int XOnlineGetServiceInfo(unsigned id, LobbyServiceInfo *info) { info->id = id; return 0; }
int XOnlineNotificationSetState(unsigned port, unsigned, NetworkSessionId, unsigned, void *)
{
    assert(port == onlinePort && signedIn);
    return 0;
}
int XOnlineNotificationIsPending(unsigned port, int type)
{
    assert(port == onlinePort);
    return alert & (1 << type);
}
int XOnlineFriendsStartup(void *, void **handle) { *handle = &startup; return 0; }
int XOnlineFriendsEnumerate(unsigned, void *, void **handle) { *handle = &enumeration; return 0; }
int XOnlineFriendsGetLatest(unsigned, int capacity, FriendEntry *out)
{
    assert(capacity == 100 && out == friends);
    return 1;
}
int compatibleTitle(unsigned) { return 1; }
int joinFriendGame(unsigned, FriendEntry *) { return 0; }
int XOnlineStatRead(int count, StatRequest *requests, void *, void **handle)
{
    assert(requests == statRequests && !*handle);
    for (int i = 0; i < count; ++i) {
        assert(requests[i].board == 1 && requests[i].count == 9);
        assert(requests[i].fields == lobbyStats[i].data());
    }
    statsRead = count;
    *handle = &reading;
    return 0;
}
int XOnlineStatReadGetResult(void *handle, int count, StatRequest *, void *, void *)
{
    assert(handle == &reading && statsRead == count);
    return 0;
}
int XOnlineTaskContinue(void *handle)
{
    assert(handle);
    ++polls;
    if (handle == pending)
        return 0;
    if (handle == &enumeration)
        return 0x1500f1;
    return 1;
}
int XOnlineTaskClose(void *handle) { assert(handle); return 0; }
int XNetCleanup() { assert(++cleaned == 1); return 0; }
int WSACleanup() { assert(++cleaned == 2); return 0; }
int XOnlineCleanup() { assert(++cleaned == 3); return 0; }

extern "C" unsigned lobbyToWide(unsigned short *out, const char *name, unsigned size)
{
    unsigned i = 0;
    while (i < size && (out[i] = name[i]) != 0)
        ++i;
    return i;
}
extern "C" unsigned lobbyToNarrow(char *out, const unsigned short *name, unsigned size)
{
    unsigned i = 0;
    while (i < size && (out[i] = char(name[i])) != 0)
        ++i;
    return i;
}
extern "C" unsigned short *copyMatchName(unsigned short *out, const unsigned short *in)
{
    unsigned short *p = out;
    while ((*p++ = *in++)) {}
    return out;
}
unsigned short htons(unsigned short port) { return (port << 8) | (port >> 8); }
int WSAGetLastError() { return failure; }
int XNetRegisterKey(const NetworkSessionId *, const MatchKey *) { return 0; }
int XNetUnregisterKey(const NetworkSessionId *) { return 0; }
int XNetXnAddrToInAddr(NetworkAddress *address, NetworkSessionId *id, unsigned *ip)
{
    assert(address->bytes[0] == 7 && id->low == 43 && joinedKey.bytes[0] == 23);
    *ip = 10;
    return 0;
}
unsigned XOnlineMatchSearchGetBufferSize(unsigned limit, unsigned, const MatchColumn *) { return limit * 128; }
int XOnlineMatchSearch(int query, int limit, int count, MatchProperty *fields, unsigned, void *, void **handle)
{
    if (query == 3) {
        assert(count == 5 && limit == 25);
        low = fields[3].number;
        high = fields[4].number;
    } else {
        assert(query == 2 && limit == 1 && count == 1 && fields[0].session.low == 43);
    }
    *handle = &searching;
    return 0;
}
int XOnlineMatchSearchGetResults(void *handle, MatchResult ***out, unsigned *count)
{
    assert(handle == &searching);
    row.id.low = 43;
    row.key.bytes[0] = 23;
    row.address.bytes[0] = 7;
    *out = rows;
    *count = available;
    return 0;
}
int XOnlineMatchSearchParse(MatchResult *, unsigned, const MatchColumn *, void *out)
{
    lobbyToWide(static_cast<LobbyResult *>(out)->name, "Visitor", 17);
    return 0;
}
int XNetQosLookup(unsigned count, NetworkAddress **, NetworkSessionId **, MatchKey **, unsigned,
                  void *, void *, unsigned, unsigned, unsigned, void *, ProbeBatch **out)
{
    assert(count == 1);
    *out = &probes;
    probes.replies[0] = {3, 0, 8, 8, 0, 0, 12, 40, 1000000, 1000000};
    return 0;
}
int XNetQosRelease(ProbeBatch *batch) { assert(batch == &probes); return 0; }
int XOnlineMatchSessionCreate(unsigned, unsigned, unsigned, unsigned, int count, MatchProperty *fields,
                              void *, void **handle)
{
    assert(count == 5 && fields[0].number == sessionMode && fields[1].text[0] == 'T');
    *handle = &match;
    return 0;
}
int XOnlineMatchSessionUpdate(NetworkSessionId, unsigned, unsigned, unsigned, unsigned, int,
                              MatchProperty *, void *, void **handle)
{
    *handle = &match;
    return 0;
}
int XOnlineMatchSessionGetInfo(void *handle, NetworkSessionId *id, MatchKey *)
{
    assert(handle == &match);
    id->low = 6;
    return 0;
}
int XOnlineMatchSessionDelete(NetworkSessionId, void *, void **handle)
{
    ++retired;
    *handle = &match;
    return 0;
}
int XNetQosListen(const NetworkSessionId *, void *, unsigned, unsigned, unsigned) { return 0; }

static void tick(int next, unsigned buttons = 0)
{
    menuButtons[0] = pressedButtons[0] = buttons;
    submitted = 0;
    int previous = lobby.phase;
    runLobby(&lobby);
    if (lobby.phase != next || lobby.count || submitted > 56)
        std::fprintf(stderr, "Phase %d moved to %d, expected %d (sprites %d, queued %d)\n",
                     previous, lobby.phase, next, submitted, lobby.count);
    assert(lobby.phase == next && lobby.count == 0 && submitted <= 56);
}

static void signIn()
{
    lobby.result = &result;
    lobby.title = -1;
    tick(StartLobbyMusic);
    tick(ResetSignIn);
    tick(CheckStorage);
    tick(NoAccounts);
    tick(AccountDashboard, ButtonA);
    tick(AccountDashboard, ButtonA);
    assert(dashboard == 7);
    tick(ReadAccounts, ButtonB);
    tick(NoAccounts);
    totalAccounts = 7;
    deviceChange = 1;
    tick(ReadAccounts);
    tick(PickAccount);
    for (int i = 0; i < 5; ++i)
        tick(PickAccount, Down);
    assert(lobby.top == 2 && lobby.cursor == 5);
    tick(EnterPasscode, ButtonA);
    assert(localAccount.user.id == 105);
    tick(EnterPasscode, Up);
    tick(EnterPasscode, ButtonA);
    assert(lobby.incorrect && !lobby.cursor && pressed == 1);
    tick(EnterPasscode, ButtonX | ButtonY);
    tick(EnterPasscode, ButtonY);
    tick(EnterPasscode, LeftTrigger);
    tick(EnterPasscode, RightTrigger);
    tick(ConfirmSignIn, ButtonA);
    tick(StartLogon, ButtonA);
    tick(PollLogon);
    pending = &logon;
    tick(PollLogon);
    pending = nullptr;
    logonResult = int(0x80151003);
    tick(ShowNotice);
    tick(WaitNotice);
    assert(notices == 1 && notice.layout == 36 && notice.firstPrompt == 5 && holdFade);
    lobby.noticeResult = RetryLogin;
    tick(StartLogon);
    assert(!holdFade && !logonTask);
    tick(PollLogon);
    logonResult = 0x1510f0;
    tick(SetUpFriends);
    tick(WelcomePlayer);
    assert(signedIn && headsetReady && showPresence && voiceMode == VoiceOnHeadset);
    assert(lobbyServiceInfo[2].id == 7 && lastLobbyUser.id == 105);
    alert = 3;
    tick(WelcomePlayer);
    assert(indicator == &friendMenuArt[FirstPlayerIcon + IncomingInvite]);
    alert = 1;
    elapsed = 3;
    tick(WelcomePlayer);
    assert(lobby.notification == 1);
    elapsed = 3.01f;
    tick(WelcomePlayer);
    assert(!lobby.notification);
    tick(WelcomePlayer);
    assert(indicator == &friendMenuArt[FirstPlayerIcon + IncomingRequest]);
    alert = 0;
    elapsed = 4;
    for (int i = 4; i < 59; ++i)
        tick(WelcomePlayer);
    tick(ReadLocalStats);
    tick(PollLocalStats);
    assert(statsRead == 1 && (gameFlags & 0x1000000));
    tick(ResetModes);
    tick(ChooseMode);
    assert(!holdFade && !readStatsTask && !lobby.notification && !gameFlags);
    tick(ChooseMode, Start);
    assert(lobby.friendMenuOpen && menuRepeatBlocked);
    lobby.friendResult = 10;
    tick(ChooseMode, Down);
    assert(!menuRepeatBlocked && !lobby.friendMenuOpen && !lobby.cursor);
    tick(ChooseMode, Down);
    tick(ChooseMode, Down);
    tick(ShowLeaderboard, ButtonA);
    tick(WaitLeaderboard);
    lobby.noticeResult = 10;
    tick(ResetModes);
    tick(ChooseMode);
}

static void search()
{
    const long long anyRank = 0x7fffffffffffffffLL;
    tick(ChooseMatchAction, ButtonA);
    tick(ResetSearch, ButtonA);
    tick(StartSearch);
    now = 1200;
    tick(PollSearch);
    assert(low == 0 && high == 1);
    pending = &searching;
    tick(PollSearch);
    pending = nullptr;
    tick(PollSearch);
    tick(OfferHosting);
    tick(LeaveSearch, ButtonB);
    tick(ChooseMatchAction);
    tick(ChooseMatchAction, Down);
    tick(ResetSearch, ButtonA);
    tick(EditSearch);
    lobbyStats[0].setRank(3);
    tick(EditSearch, Left);
    tick(StartSearch, ButtonA);
    tick(PollSearch);
    assert(low == anyRank && high == 3);
    tick(PollSearch);
    tick(NoMatchFound);
    now += 59999;
    tick(NoMatchFound);
    ++now;
    tick(StartSearch);
    tick(PollSearch);
    tick(LeaveSearch, ButtonB);
    tick(EditSearch);
    tick(EditSearch, Left);
    tick(StartSearch, ButtonA);
    tick(PollSearch);
    assert(low == 3 && high == anyRank);
    tick(LeaveSearch, ButtonB);
    tick(EditSearch);
    tick(EditSearch, Left);
    tick(EditSearch, Down);
    assert(lobby.cursor == 2);
    tick(EditSearch, Right);
    tick(StartSearch, ButtonA);
    tick(PollSearch);
    assert(low == 2 && high == 4);
    available = 1;
    tick(PollSearch);
    tick(PollQuality);
    probes.pending = 1;
    tick(PollQuality);
    probes.pending = 0;
    tick(ChooseHost);
    assert(lobbyDialogs[0].layout == &lobbyDialogLayouts[9]);
    tick(ConnectToHost, ButtonA);
    tick(JoinCancelledPanel, ButtonB);
    assert(cancels == 1);
    tick(JoinCancelledPanel, ButtonA);
    for (int i = 1; i < 59; ++i)
        tick(JoinCancelledPanel);
    tick(ChooseHost);
    tick(ConnectToHost, ButtonA);
    failure = WouldBlock;
    tick(ConnectToHost);
    failure = 0;
    connected = 1;
    tick(AwaitReply);
    assert(joins == 1 && streamConnected);
    packet = JoinDeclined;
    tick(JoinDeclinedPanel);
    for (int i = 0; i < 299; ++i)
        tick(JoinDeclinedPanel);
    tick(ChooseHost);
    tick(ConnectToHost, ButtonA);
    tick(AwaitReply);
    packet = JoinAccepted;
    peerUser.low = 200;
    std::strcpy(hostName, "Visitor");
    tick(AcknowledgeJoin);
    tick(AwaitHostSignal);
    assert(sent == 2);
    sent = 0;
    lobby.timer = 21;
    tick(AwaitHostSignal);
    assert(sent == 2);
    signals = 2;
    tick(PeersConnected);
    assert(!signals && !sessionHost);
}

static void versus()
{
    tick(ReadBothStats);
    tick(PollBothStats);
    assert(statsRead == 2);
    tick(SetUpVoice);
    tick(VersusSummary);
    assert(voices == 1 && recentCount == 1 && !std::strcmp(recentPlayers[0].name, "Visitor"));
    assert(!sessionConnected && !onlineEnabled);
    for (int i = 0; i < 239; ++i)
        tick(VersusSummary);
    assert(!result && !losses);
    tick(WaitForMatchEnd);
    assert(losses == 1 && result == 10);
    savedStealthKills = 3;
    returningToLobby = 1;
    tick(EndAsGuest);
    tick(ResetSession);
    assert(gameSave.data.settings[0] == 3 && !publicSearch.size());
    tick(RestoreMusic);
    tick(ResetModes);
    tick(ChooseMode);
    assert(!result && !returningToLobby);
}

static void startGuest()
{
    packet = JoinRequest;
    tick(UpdateAdvertisement);
    // Retail also decrements publicFree on a private match.
    assert(hostedMatch.publicFree == ~0u && hostedMatch.publicUsed == 1 && !hostedMatch.privateFree);
    tick(UpdateAdvertisement);
    tick(AnnounceGuest);
}

static void host()
{
    tick(ChooseMode, Down);
    tick(ChooseMatchAction, ButtonA);
    assert(sessionMode == 1);
    tick(ResetSearch, ButtonA);
    tick(StartSearch);
    tick(PollSearch);
    assert(low == 0x7fffffffffffffffLL && high == low);
    tick(LeaveSearch, ButtonB);
    tick(ChooseMatchAction);
    tick(ChooseMatchAction, Down);
    tick(ChooseMatchAction, Down);
    tick(ResetHostOptions, ButtonA);
    tick(EditHostOptions);
    tick(EditHostOptions, Right);
    assert(lobby.rule == 1 && lobby.cursor == 1);
    friends[0].user = selectedFriend = peerUser;
    tick(PickInvitee, ButtonY);
    tick(WaitInvitee);
    lobby.friendResult = 11;
    tick(AdvertiseMatch);
    tick(PollAdvertisement);
    assert(lobbySpinner && !hostedMatch.publicFree && hostedMatch.privateFree == 1);
    tick(WaitForGuest);
    assert(inviteCount == 1 && sessionHost && !lobbySpinner && advertisingSession);
    std::strcpy(guestName, "Visitor");
    startGuest();
    packet = CancelJoin;
    tick(UpdateAdvertisement);
    assert(hostedMatch.privateFree == 1 && !hostedMatch.publicUsed && !hostedMatch.publicFree);
    tick(UpdateAdvertisement);
    tick(GuestLeft);
    lobby.timer = 59;
    tick(WaitForGuest, ButtonA);

    startGuest();
    lobby.timer = 59;
    tick(ReviewGuest);
    lastReply = -1;
    tick(UpdateAdvertisement, ButtonB);
    assert(!lastReply && !friends[0].state);
    tick(UpdateAdvertisement);
    tick(GuestDeclined);
    lobby.timer = 59;
    tick(WaitForGuest);

    startGuest();
    lobby.timer = 59;
    tick(ReviewGuest);
    tick(AcceptGuest, ButtonA);
    tick(AwaitGuestSignal);
    assert(lastReply == 1);
    signals = 2;
    tick(PeersConnected);
    tick(SetUpVoice);
    tick(CoopSummary);
    assert(recentCount == 1 && voices == 2);
    for (int i = 0; i < 239; ++i)
        tick(CoopSummary);
    assert(!result);
    tick(WaitForMatchEnd);
    assert(result == 10 && losses == 1);
    returningToLobby = 1;
    tick(EndAsHost);
    tick(RetireMatch);
    tick(RetireMatch);
    tick(ResetSession);
    assert(!advertisingSession && !sessionHost && retired == 1);
    tick(RestoreMusic);
    tick(ResetModes);
    tick(ChooseMode);
}

static void invitations()
{
    acceptedInvite.sender.session.low = 43;
    acceptedInvite.sender.user = peerUser;
    acceptedInvite.sender.state = InviteReceived;
    joiningFriend = byInvitation = 1;
    tick(CheckInvitedTitle);
    tick(SearchInvitation);
    tick(PollInvitation);
    tick(PollInvitation);
    tick(MeasureInvitation);
    tick(JoinInvitation);
    tick(ConnectToHost);
    assert(invitedLobby.id.low == 43 && invitedLobby.quality == &probes.replies[0]);
    tick(AwaitReply);
    sessionBusy = 1;
    tick(SessionBusyNotice);
    tick(WaitInviteFailure);
    assert(notice.layout == 49);
    lobby.noticeResult = 11;
    tick(ResetModes);
    tick(ChooseMode);
    assert(!holdFade && !joiningInvite);

    invitePending = 1;
    lobby.phase = ConfirmStartupInvite;
    tick(WaitStartupInvite);
    assert(notice.layout == 61 && byInvitation);
    lobby.noticeResult = 11;
    tick(SearchInvitation);
    assert(!invitePending && !holdFade);
    available = 0;
    tick(PollInvitation);
    tick(PollInvitation);
    tick(InviteExpired);
    tick(WaitInviteFailure);
    lobby.noticeResult = 11;
    tick(ResetModes);
    tick(ChooseMode);
}

static void exitLobby()
{
    link = false;
    active = 1;
    tick(WaitDisconnect);
    assert(disconnects == 1 && !leaderboardActive);
    lobby.noticeResult = 10;
    tick(InterruptForError);
    tick(AwaitSessionExit);
    assert(sessionExit && sessionInterrupted);
    tick(AwaitSessionExit);
    active = sessionInterrupted = 0;
    tick(RecoverGuest);
    tick(RestoreAfterError);
    tick(ResumeMusic);
    tick(StartSignOut);
    updatingLobby = 1;
    tick(StartSignOut);
    updatingLobby = 0;
    tick(DrainFriends);
    int before = polls;
    tick(FinishSignOut);
    assert(polls >= before + 2 && !friendsTask);
    tick(ResetSignIn);
    assert(!signedIn && !logonTask && sessions && panels && updates);
    tick(CheckStorage);
    tick(PickAccount);
    tick(LeaveLobby, ButtonB);
    assert(result == 1000);
    tick(FadeExitMusic);
    tick(WaitExitFade);
    tick(PollExitMusic);
    tick(CloseExitMusic);
    tick(PrepareRelease);
    tick(ReleaseLobby);
    tick(ReleaseLobby);
    assert(cleaned == 3 && destroyed == 1 && result == 1000);
}

int main()
{
    signIn();
    search();
    versus();
    host();
    invitations();
    exitLobby();
}
