#pragma once

#include "friends.h"
#include "lobby_display.h"

enum FriendArt {
    FriendsHeading = 1, PeerHeading = 3, RecentHeading = 9,
    PlayerStatusTitle = 11, PlayerDetailsTitle = 18,
    FeedbackHeading = 6, ConfirmFeedbackHeading = 7,
    RemovePrompt = 14, FeedbackPrompt = 15, FeedbackQuestion = 16, BlockPrompt = 17,
    VoiceModeLabel = 26, VoiceMaskLabel = 27,
    FeedbackPositive = 42, FeedbackNegative = 43, FirstFeedback = 44,
    FirstVoiceMode = 51, FirstPresenceChoice = 55, FirstMask = 57,
    ListUp = 64, ListDown = 65, FirstPlayerIcon = 66
};

extern SpriteLayout friendMenuArt[81];
extern unsigned localMenuButtons;
extern void *friendEnumeration;

int startFriendEnumeration();
void stopFriendEnumeration();

LobbyPanelTask *openFeedback(int *result, int index);
LobbyPanelTask *confirmFeedback(int *answer, int index, int category);
LobbyPanelTask *startFeedback(int index, int category);
LobbyPanelTask *confirmRemoveFriend(int *result, int index);
LobbyPanelTask *confirmBlockFriend(int *result, int index);
void updateFeedback(void *data);
void updateFeedbackConfirmation(void *data);
void updateFeedbackRequest(void *data);
void updateRemoveConfirmation(void *data);
void updateBlockConfirmation(void *data);

struct CalendarTime {
    unsigned short year, month, dayOfWeek, day, hour, minute, second, milliseconds;
};

extern "C" {
void __stdcall GetLocalTime(CalendarTime *time);
int __stdcall XOnlineFriendsEnumerate(unsigned port, void *event, void **handle);
int __stdcall XOnlineFriendsEnumerateFinish(void *handle);
}

extern int advertisingSession, voiceMaskIndex;
LobbyPanelTask *openPresenceMenu(int *result);
LobbyPanelTask *openVoiceMenu(int *result);
void updatePresenceMenu(void *data);
void updateVoiceMenu(void *data);

template<int Capacity>
struct PlayerList : Task {
    int *result;
    int phase, cursor, firstRow, answer;
    SpritePacket heading, sprites[Capacity];
    int count;
};
typedef PlayerList<16> FriendList;
typedef PlayerList<20> RecentList;

FriendList *openFriendList(int *result);
RecentList *openRecentList(int *result);
void updateFriendList(void *data);
void updateRecentList(void *data);

struct FriendActions;
struct RecentActions;
FriendActions *openFriendActions(int *result, int index);
RecentActions *openRecentActions(int *result, int index);

enum PlayerAction {
    InviteToGame, JoinFriend, CancelGameInvite, AcceptGameInvite, DeclineGameInvite,
    EditMute, DeleteFriend, SendFriendRequest, PlayerFeedback, AcceptFriendRequest,
    DeclineFriendRequest, BlockFriendRequest, RequestFeedback, CancelFriendRequest
};

enum ActionArt {
    FriendActionsHeading = 2, RecentActionsHeading = 4, RecentFriendHeading = 5,
    FirstAction = 28, FirstMuteChoice = 53
};

struct FriendActions : Task {
    int *result;
    int phase, cursor, muteChoice, timer, player;
    SessionUser user;
    int actions[8], actionCount, muted, answer;
    SpritePacket heading, sprites[20];
    int count;
};
struct RecentActions : Task {
    int *result;
    int phase, cursor, muteChoice, player;
    SessionUser user;
    int actions[8], actionCount, muted, answer;
    SpritePacket heading, sprites[20];
    int count;
};

extern int choosingInvite, inviteCancelled, joiningFriend, byInvitation;
void updateFriendActions(void *data);
void updateRecentActions(void *data);

struct FriendMenu : Task {
    int *result;
    int phase, cursor, timer, answer;
    SpritePacket heading, indicator, sprites[20];
    int count;
};

extern int friendMenuExit, confirmedExit;
FriendMenu *openFriendMenu(int *result);
void updateFriendMenu(void *data);
