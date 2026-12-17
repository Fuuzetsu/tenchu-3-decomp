#pragma once

#include "voice_chat.h"

#pragma pack(push, 1)
struct FriendEntry {
    SessionUser user;
    char name[16];
    unsigned state;
    unsigned char details[8];
    NetworkSessionId session;
    unsigned invitedTitle;
    unsigned char extra[34];
};
#pragma pack(pop)

struct RecentPlayer {
    SessionUser user;
    char name[16];
};

struct AcceptedInvite {
    FriendEntry sender;
    unsigned short reserved;
    SessionUser recipient;
};

enum FriendState {
    FriendOnline = 1, FriendPlaying = 2, FriendVoice = 8, FriendJoinable = 16,
    InviteSent = 0x04000000, InviteReceived = 0x08000000,
    InviteAnswered = 0x30000000, RequestSent = 0x40000000, RequestReceived = 0x80000000
};
enum PlayerIcon {
    IncomingRequest, OutgoingRequest, IncomingInvite, OutgoingInvite, OnlineFriend,
    VoiceHeadset, VoiceMuted, VoiceSpeakers, NoPlayerIcon
};

extern FriendEntry friends[100];
extern RecentPlayer recentPlayers[10];
extern AcceptedInvite acceptedInvite;
extern int friendCount, joiningInvite;
extern int recentCount;

int friendIcon(int index);
int friendVoiceIcon(int index);
int findInviteSender(SessionUser user);
int hasOutgoingInvite();
int hasIncomingInvite();
int hasFriendRequest();
unsigned acceptedInviteFlags();
int recentIcon(int index);
int recentVoiceIcon(int index);
int recentFriendIndex(int index);
void rememberPeer();
int sameSession(NetworkSessionId first, NetworkSessionId second);
int inviteFriend(int index);
int cancelInvite(int index);
int acceptGameInvite(int index);
int declineGameInvite(int index);
int requestFriend(int index);
int acceptFriend(int index);
int declineFriend(int index);
int blockFriend(int index);
int removeFriend(int index);

extern "C" {
int __stdcall XOnlineFriendsGameInvite(unsigned port, NetworkSessionId session,
                                      int count, FriendEntry *list);
int __stdcall XOnlineFriendsRevokeGameInvite(unsigned port, NetworkSessionId session,
                                            int count, FriendEntry *list);
int __stdcall XOnlineFriendsAnswerGameInvite(unsigned port, FriendEntry *entry, int answer);
int __stdcall XOnlineFriendsRequest(unsigned port, SessionUser user);
int __stdcall XOnlineFriendsAnswerRequest(unsigned port, FriendEntry *entry, int answer);
int __stdcall XOnlineFriendsRemove(unsigned port, FriendEntry *entry);
}

extern int invitePending;
extern char inviteAccountName[16], lastInviteTitle[1000];
extern int haveInviteTitle;
extern SessionUser selectedFriend;

void queryOnlineState();
int accountNoticePending();
void findAccountName();
void drawAccountName(int x, int y);
void getInviteTitle(char *out);
void friendLabel(int index, char *out);
void friendVoiceLabel(int index, char *out);
void recentLabel(int index, char *out);
void recentVoiceLabel(int index, char *out);

extern "C" {
int __stdcall XOnlineFriendsGetAcceptedGameInvite(AcceptedInvite *invite);
int __stdcall XOnlineCleanup();
int __stdcall XOnlineGetUsers(SessionAccount *users, int *count);
int __stdcall XGetDeviceEnumerationStatus();
int __stdcall XOnlineGetTitleName(unsigned title, int language, int size, unsigned short *out);
}
extern unsigned char storageDeviceType;

int submitPlayerFeedback(int index, int category, void **handle);
