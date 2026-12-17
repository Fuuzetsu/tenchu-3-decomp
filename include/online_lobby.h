#pragma once

#include "lobby_display.h"
#include "friends.h"

namespace LobbyPhase {
enum Phase {
    StartNetwork = 0, StartLobbyMusic, ResetSignIn, CheckStorage, ReadAccounts, NoAccounts,
    AccountDashboard = 6, PickAccount, EnterPasscode, ConfirmSignIn, StartLogon, PollLogon,
    SetUpFriends = 12, WelcomePlayer, ReadLocalStats, PollLocalStats, ConfirmSignOut,
    StartSignOut = 17, DrainFriends, FinishSignOut,
    ShowLeaderboard = 20, WaitLeaderboard, ResetModes, ChooseMode, ChooseMatchAction,
    ResetSearch = 25, EditSearch, StartSearch, PollSearch, OfferHosting, NoMatchFound,
    PollQuality = 31, JoinFirstMatch, ChooseHost, ConnectToHost, AwaitReply,
    JoinCancelledPanel = 36, JoinDeclinedPanel, AcknowledgeJoin, AwaitHostSignal,
    LeaveSearch = 40,
    FollowFriend = 41, ConfirmSessionChange, WaitSessionChange, InterruptSession,
    WaitInterruption = 45, CloseHostForInvite, CloseGuestForInvite, RestoreAfterInvite,
    RestartInviteMusic = 49, CheckInvitedTitle, OtherTitleNotice, WaitOtherTitle,
    SearchInvitation = 53, PollInvitation, MeasureInvitation, JoinInvitation,
    ConfirmOtherTitle = 57, WaitTitleConfirmation, ConfirmStartupInvite, WaitStartupInvite,
    InviteExpired = 61, WaitInviteFailure, SessionBusyNotice, WaitBusyNotice,
    ResetHostOptions = 65, EditHostOptions, AdvertiseMatch, PollAdvertisement, WaitForGuest,
    AnnounceGuest = 70, ReviewGuest, AcceptGuest, AwaitGuestSignal, GuestLeft,
    GuestDeclined = 75, RetireMatch, UpdateAdvertisement, ConfirmEndMatch, WaitEndMatch,
    PickInvitee = 80, WaitInvitee,
    PeersConnected = 82, ReadBothStats, PollBothStats, SetUpVoice, VersusSummary,
    CoopSummary = 87, WaitForMatchEnd, EndAsHost, EndAsGuest, ResetSession, RestoreMusic,
    LeaveLobby = 1000, CheckExitMusic, FadeExitMusic, WaitExitFade, PollExitMusic,
    CloseExitMusic = 1005, CloseStoppedMusic, WaitStoppedFade, PrepareRelease, ReleaseLobby,
    ConnectionError = 1010, ShowNotice, WaitNotice, WaitDisconnect, InterruptForError,
    AwaitSessionExit = 1015, RecoverHost, RecoverGuest, RestoreAfterError, ResumeMusic,
};
}

struct LobbyTask : Task {
    unsigned *result;
    int phase, previous, timer, pulse, ready;
    int noticeResult, friendResult, friendMenuOpen, leaving;
    int cursor, top;
    LobbyNotice notice;
    SessionAccount accounts[16];
    int accountCount;
    SessionAccount users[4];
    unsigned char passcode[4];
    int incorrect, mode, action;
    union {
        struct { int rankFilter, rule, access; };
        int options[3];
    };
    int lengths[3];
    SpritePacket indicator;
    int unusedNotification, notification;
    SessionTimer notificationTimer;
    SpritePacket background[3];
    SpritePacket heading, leftPrompt, rightPrompt, sprites[50];
    int title, count;
};

extern SpriteLayout lobbyBackground[3];
extern int unused478c, resumeLobby;
extern void *logonTask, *friendsTask, *readStatsTask;
extern int searchingLobby, lobbyVoiceStarted, privateLobby, outgoingInvite, unusedLobbyState;
extern SessionUser lastLobbyUser;
extern MatchKey joinedKey;
extern NetworkAddress hostNetworkAddress;
extern unsigned lobbyServices[4];
struct LobbyServiceInfo {
    unsigned id, address;
    unsigned short port, reserved;
};
extern LobbyServiceInfo lobbyServiceInfo[4];

extern "C" {
int __stdcall XNetXnAddrToInAddr(NetworkAddress *address, NetworkSessionId *id, unsigned *ip);
int __stdcall XOnlineNotificationIsPending(unsigned port, int type);
int __stdcall XOnlineFriendsGetLatest(unsigned port, int capacity, FriendEntry *entries);
int __stdcall XGetDeviceChanges(void *device, unsigned *added, unsigned *removed);
int __stdcall XOnlineLogon(SessionAccount *users, unsigned *services, unsigned count, void *event,
                          void **task);
int __stdcall XOnlineLogonTaskGetResults(void *task);
SessionAccount *__stdcall XOnlineGetLogonUsers();
int __stdcall XOnlineGetServiceInfo(unsigned id, LobbyServiceInfo *info);
int __stdcall XOnlineFriendsStartup(void *event, void **task);
int __stdcall compatibleTitle(unsigned title);
int __stdcall joinFriendGame(unsigned port, FriendEntry *entry);
}

LobbyTask *openLobby(unsigned *result);
void loadLobby(void *data);
void runLobby(void *data);

extern float lobbySpinAngle;
extern int lobbySpinner;
void drawLobbySpinner(int enabled);
