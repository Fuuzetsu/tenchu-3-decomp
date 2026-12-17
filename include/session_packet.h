#pragma once

// The header is read through the type byte. The payload starts at byte four.
struct SessionPacket {
    unsigned short length;
    unsigned char type, reserved;
    union {
        unsigned char payload[1248];
        unsigned short recordCount;
    };
    int payloadLength;

    explicit SessionPacket(unsigned char kind);
    void setPayloadLength(int size);
    unsigned char kind();
    int capacity();
    int fixedLength();
    int size();
    int extraLength();
    static int headerLength();
    void *data();
};

enum SessionMessage {
    SessionStatus = 6, SessionRecordList = 7, WorldFrames = 8, PlayerInputs = 11,
    SessionSignals, MenuChoice, MenuPreview, MenuConfirmation, MenuCursor,
    Heartbeat, JoinRequest, CancelJoin, JoinAccepted, JoinDeclined, SessionBusy, LobbyUpdate
};

struct SessionEndpoint {
    unsigned short family, port;
    unsigned address;
    unsigned char padding[8];
};

struct SessionIP { unsigned value; };

struct SessionAddress : SessionEndpoint {
    explicit SessionAddress(const SessionEndpoint &source);
    SessionIP ip();
    SessionAddress(unsigned short family, unsigned short port);
    SessionAddress(const unsigned &ip, unsigned short port);
    SessionAddress *get();
};

extern int sessionHost;
extern unsigned hostAddress, guestAddress;
int sendSessionPacket(SessionPacket *packet, SessionAddress *to);

#pragma pack(push, 1)
struct SessionUser {
    unsigned low, high, flags;
};
#pragma pack(pop)
#pragma pack(push, 2)
struct SessionRecord {
    SessionUser user;
    unsigned char data[10];
};

struct ChoiceMessage {
    unsigned actions;
    short value;
};
struct PreviewMessage {
    unsigned flags;
    short first, second;
};
struct ConfirmationMessage {
    short first, second;
};
#pragma pack(pop)

extern const float recordSendInterval;
extern unsigned sessionFrame, queuedSignals, remoteSignals;
extern int peerReady;
extern short remoteSelection;
extern unsigned remoteActions, pendingActions;

void queueSessionSignal(unsigned flags);
unsigned sessionSignals();
void clearSessionSignal(unsigned flags);
void setSessionSignal(unsigned flags);
void sendSessionSignals();
void receiveSessionSignals(unsigned flags);
void sendMenuChoice(short value, int confirm, int cancel, int finalChoice);
void receiveMenuChoice(ChoiceMessage choice);
short remoteMenuChoice();
void sendMenuPreview(short first, short second, unsigned flags);
void receiveMenuPreview(PreviewMessage menu);
void sendMenuConfirmation(short first, short second);
void receiveMenuConfirmation(ConfirmationMessage choice);
void sendMenuCursor(short cursor);
void receiveMenuCursor(int cursor);

struct SessionTimer {
    float secondsPerTick;
    unsigned unused;
    long long start, accumulated;
    int running;
    SessionTimer();
    int isRunning();
    float seconds();
    void restart();
};

extern SessionTimer linkTimer, heartbeatTimer, recordTimer;
extern int cableConnected;
extern int onlineEnabled, sessionSuspended, ignoreSessionTimeout, sessionClosing;
extern unsigned lastMessageTime;
extern SessionPacket sessionRecords;
void pollLinkStatus();
int linkActive();
int sendHeartbeat();
void sendSessionRecords();
int updateMenuSession();

struct VoiceService {
    void *unknown00, *engine;
    void pump();
    void receive(SessionUser user, unsigned char *data, int size);
};

struct OnlineTasks {
    void *mainTask;
    int state[4];
    void *task[4];
    int pump();
};

extern VoiceService voiceService;
extern OnlineTasks onlineTasks;
extern int voiceActive, onlineTasksActive, sessionConnected;
unsigned sessionMilliseconds();
int receiveSessionPacket();
void closeSession();
int updateGameSession();
