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
    union {
        struct { unsigned low, high; };
        unsigned long long id;
    };
    unsigned flags;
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
    void reset();
    int isRunning();
    float seconds();
    void restart();
    void stop();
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

struct VoiceConfig;
struct VoiceMask;
struct VoiceCallbacks;
struct RemoteTalker {
    SessionUser user;
    unsigned priority[4];
    int muted[4], blocked[4];
};

struct VoiceService {
    enum { SpeakerPort = 4, Silent = -1 };
    void *device, *engine;
    unsigned capacity, used;
    RemoteTalker *talkers;
    int registered[4], speakers[4];

    VoiceService();
    ~VoiceService();
    int pump();
    int start(void *soundDevice, VoiceConfig *config, VoiceCallbacks *callbacks);
    int enable(int value);
    int stop();
    int unregisterRemotes();
    int registerLocal(unsigned port);
    int registerRemote(SessionUser user);
    int findRemote(SessionUser user, unsigned *index);
    int updateRouting(RemoteTalker *talker);
    int setPriority(SessionUser user, unsigned port, int priority);
    int unregisterLocal(unsigned port);
    int routeToSpeakers(unsigned port, int enabled);
    int headsetStatus(unsigned port, unsigned *state);
    int setMode(unsigned port, void *mode);
    int setMask(unsigned port, VoiceMask *mask);
    int isAudible(SessionUser user, unsigned port);
    int setMuted(SessionUser user, unsigned port, int muted);
    int receive(SessionUser user, unsigned char *data, int size);
};

struct MutedUser {
    SessionUser user;
    unsigned reserved;
};

struct OnlineTasks {
    enum { Idle, Loading, Ready };
    enum { Limit = 250, Discard = 25 };

    void *mainTask;
    int state[4];
    void *task[4];
    MutedUser *users[4];
    unsigned count[4];

    OnlineTasks();
    ~OnlineTasks();
    int pump();
    int start();
    int startMuteList(unsigned port);
    int stopMuteList(unsigned port);
    int stopMuteLists();
    void stop();
    unsigned findMuted(unsigned port, SessionUser user);
    int isMuted(unsigned port, SessionUser user);
    int mute(unsigned port, SessionUser user);
    int unmute(unsigned port, SessionUser user);
    int ready();
};

extern VoiceService voiceService;
extern OnlineTasks onlineTasks;
extern int voiceActive, onlineTasksActive, sessionConnected;
unsigned sessionMilliseconds();
int receiveSessionPacket();
void closeSession();
int updateGameSession();
