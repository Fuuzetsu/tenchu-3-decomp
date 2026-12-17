#pragma once

#include "session_packet.h"
#include "task.h"

// Platform socket services are external. The game owns one partial
// stream packet shared by the host and client paths.
struct SessionSocket {
    int handle;
    explicit SessionSocket(int socket);
    ~SessionSocket();
    int open(int type);
    int bind(SessionAddress *address);
    int connect(SessionEndpoint *address);
    int listen(int backlog);
    void select(int *readable, int *writable, int *exception);
    int control(unsigned command, unsigned *value);
    int option(int level, int option, const void *value, int bytes);
    void setNonblocking(int enabled);
    int read(void *buffer, int size);
    void close();
    int valid();
    int get();
    int accept(SessionEndpoint *peer);
    int readFrom(void *buffer, int size, SessionEndpoint *peer);
    int writeTo(const void *buffer, int size, SessionEndpoint *peer);
    int write(const void *buffer, int size);
};

struct SocketStartupData { unsigned char data[400]; };
extern "C" {
int __stdcall XNetStartup(void *parameters);
int __stdcall XNetCleanup();
int __stdcall WSACleanup();
int __stdcall WSAStartup(unsigned short version, SocketStartupData *data);
int __stdcall XOnlineStartup(void *parameters);
int __stdcall closesocket(int socket);
int __stdcall recv(int socket, char *data, int size, int flags);
int __stdcall send(int socket, const char *data, int size, int flags);
int __stdcall WSAGetLastError();
unsigned short __stdcall htons(unsigned short port);
}

enum { WouldBlock = 10035, StreamFailure = (int)0x80004005 };

extern SessionSocket discoverySocket, datagramSocket, streamSocket;
extern SessionPacket streamPacket;
extern SessionTimer acceptTimer;
extern SessionEndpoint guestEndpoint;
extern int guestSocket, streamBytes, streamConnected, guestAccepted, allowSending;

int receiveDatagram(SessionPacket *packet, SessionEndpoint *from);
int receiveStream(SessionPacket *packet, SessionEndpoint *from);
int readStreamPacket(int socket);
void acceptAdditionalPeer(int socket, SessionEndpoint peer);

struct StatusMessage {
    int status;
    SessionUser sender, other;
};
struct VoiceMessage {
    unsigned short count;
    SessionRecord records[(1248 - sizeof(unsigned short)) / sizeof(SessionRecord)];
};
#pragma pack(push, 4)
struct LobbyAttribute {
    unsigned short id, reserved;
    unsigned type;
    union {
        int value;
        long long points;
    };
};
#pragma pack(pop)
struct LobbyMessage {
    LobbyAttribute fields[9];
};
struct LobbyAttributes {
    LobbyAttribute fields[9];
    LobbyAttributes();
    void reset();
    int wins();
    int losses();
    int rank();
    long long points();
    int winStreak();
    int lossStreak();
    int longestWinStreak();
    int longestLossStreak();
    void setWins(int count);
    void setLosses(int count);
    void setRank(int level);
    void setPoints(long long score);
    void setWinStreak(int count);
    void setLossStreak(int count);
    void setLongestWinStreak(int count);
    void setLongestLossStreak(int count);
    void clearLossRecord(int count);
    LobbyAttribute *data();
    void copy(LobbyMessage *message);
    int complete();
};

extern int sessionStatus;
extern SessionUser peerUser;
enum { LocalPlayerStats, RemotePlayerStats };
extern LobbyAttributes lobbyStats[2];
void receiveStatus(StatusMessage *message);
void receiveVoice(VoiceMessage *message);
int receiveLobbyUpdate(LobbyMessage message);
void receiveCursorPacket(short cursor);
void receiveHeartbeat();


extern int socketsOpen, sessionDisconnected;
int startSessionNetwork();
int openSessionSockets();
void closeSessionSockets();

struct BusyPeer : Task {
    int unknown20, phase, wait, socket;
    SessionEndpoint peer;
};
BusyPeer *rejectPeer(int socket, SessionEndpoint peer);
void updateBusyPeer(void *data);
