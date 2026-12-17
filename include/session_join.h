#pragma once

#include "session_transport.h"

struct SessionAccount {
    SessionUser user;
    char name[16];
    unsigned options;
    unsigned char passcode[4], details[72];
    int logonResult;
};

struct NetworkAddress {
    unsigned char bytes[36];
};

struct JoinMessage {
    char name[16];
    SessionUser user;
    int rank, points, quality;
    signed char controls[8];
};

// The host's reply puts the mode byte between the name and the user ID.
#pragma pack(push, 1)
struct JoinReply {
    char name[16];
    signed char mode;
    SessionUser user;
    signed char characterFlags;
    unsigned rosterMask;
    signed char stageRanks[6];
    unsigned short skills[2];
    signed char stealthKills;
    unsigned seed;
};
#pragma pack(pop)

struct NetworkSessionId {
    union {
        struct { unsigned low, high; };
        unsigned char bytes[8];
    };
};

struct MatchKey {
    unsigned char bytes[16];
};

struct ConnectionInfo {
    unsigned char flags, reserved;
    unsigned short sent, received, size;
    unsigned data;
    unsigned short minDelay, medianDelay;
    unsigned upstream, downstream;
};

struct InvitedMatch {
    NetworkSessionId id;
    MatchKey key;
    NetworkAddress address;
    unsigned publicUsed, publicFree, privateUsed, privateFree;
    ConnectionInfo *quality;
};

#pragma pack(push, 1)
struct LobbyResult {
    long long mode;
    unsigned short name[17];
    long long rank;
    NetworkSessionId id;
    MatchKey key;
    NetworkAddress address;
    unsigned publicUsed, publicFree, privateUsed, privateFree;
    ConnectionInfo *quality;
};
#pragma pack(pop)

extern "C" {
int __stdcall XNetInAddrToXnAddr(SessionIP ip, NetworkAddress *address, void *key);
int __stdcall QueryPerformanceCounter(long long *time);
}

extern SessionAccount localAccount;
extern NetworkAddress guestNetworkAddress;
extern char guestName[16], hostName[16];
extern signed char guestControls[8], savedStealthKills;
extern unsigned short onlineSkills[2];
extern int guestRank, guestPoints, sessionMode, sessionQuality;
extern int joinCancelled, sessionBusy, voiceDisabled;
extern LobbyResult selectedLobby;
extern InvitedMatch invitedLobby;
extern int hostingLobby;

int connectionQuality(LobbyResult *entry);
int receiveJoinPacket();
int sendJoinRequest();
int receiveJoinRequest(JoinMessage message, SessionAddress *sender);
int cancelJoin();
int receiveCancellation(SessionAddress *sender);
int sendJoinReply(int accepted, int mode);
int receiveJoinReply(JoinReply reply, SessionAddress *sender);
int receiveDecline(SessionAddress *sender);
void receiveBusy();

void sendVoiceStatus(int status);
