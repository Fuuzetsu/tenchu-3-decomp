#include "fixture_voice_service.h"
#include "session_transport.h"
#include "world_packet.h"
#include <cassert>
#include <cstring>

static_assert(sizeof(SessionEndpoint) == 16 && sizeof(SessionAddress) == 16);
static_assert(sizeof(StatusMessage) == 28 && sizeof(LobbyMessage) == 144);
static_assert(sizeof(SessionRecord) == 22 && sizeof(VoiceMessage) <= 1248);

int sessionHost, playerFramesReady;
unsigned lastMessageTime, hostAddress = 81;
SessionTimer acceptTimer;
SessionUser peerUser;
VoiceService voiceService;

static int startup, failAt, failOpen, opened, controls, bound, options, reads, datagrams;
static int streamReads, streamSends, packetsSent, closes, restarts, accepted, taskCountLocal;
static int error, sendResult, lastSocket, drained[3], closed[3], readLimit;
static int offset, available, voiceCount, order;
static unsigned tick;
static BusyPeer busy;
static SessionPacket udp(0), tcp(0);
static bool waiting;

static int init()
{
    ++startup;
    return startup == failAt ? 100 + startup : 0;
}
int XNetStartup(void *args) { assert(!args && !startup); return init(); }
int WSAStartup(unsigned short version, SocketStartupData *data)
{
    assert(version == 0x202 && data && startup == 1);
    return init();
}
int XOnlineStartup(void *args) { assert(!args && startup == 2); return init(); }
int WSAGetLastError() { return error; }
unsigned short htons(unsigned short value) { return (value >> 8) | (value << 8); }
unsigned sessionMilliseconds() { return ++tick; }
SessionTimer::SessionTimer() {}
void SessionTimer::restart() { assert(this == &acceptTimer); ++restarts; }
SessionAddress::SessionAddress(unsigned short kind, unsigned short number)
{
    family = kind;
    port = number;
}
SessionAddress *SessionAddress::get() { return this; }
SessionSocket::SessionSocket(int socket) { handle = socket; }
SessionSocket::~SessionSocket() {}
int SessionSocket::get() { return handle; }
int SessionSocket::valid() { return handle != -1; }
int SessionSocket::open(int type)
{
    assert(type == (this == &discoverySocket ? 0 : this == &streamSocket ? 1 : 2));
    if (++opened == failOpen)
        return 0;
    handle = type;
    return 1;
}
int SessionSocket::bind(SessionAddress *endpoint)
{
    assert(!endpoint->family && endpoint->port == (handle == 0 ? 1001 : handle == 2 ? 1000 : 1002));
    ++bound;
    return -1;
}
int SessionSocket::control(unsigned command, unsigned *value)
{
    assert(command == 0x8004667e && *value == 1);
    ++controls;
    return -1;
}
int SessionSocket::option(int level, int flag, const void *value, int size)
{
    assert(level == 0xffff && flag == 32 && size == 4 && *(const int *)value == 1);
    assert(this == &discoverySocket);
    ++options;
    return -1;
}
void SessionSocket::setNonblocking(int enabled) { assert(enabled && this != &streamSocket); }
void SessionSocket::close() { assert(valid()); ++closed[handle]; handle = -1; }
int SessionSocket::read(void *buffer, int size)
{
    assert(buffer && size == 1256 && handle != 1);
    return ++drained[handle] <= 2 ? 4 : 0;
}
int SessionSocket::accept(SessionEndpoint *peer)
{
    assert(this == &streamSocket);
    if (accepted >= 2)
        return -1;
    *peer = {};
    peer->address = 601 + accepted;
    return 10 + accepted++;
}
int SessionSocket::readFrom(void *buffer, int size, SessionEndpoint *from)
{
    assert(this == &datagramSocket && size == 1256);
    ++datagrams;
    if (!waiting)
        return -1;
    from->address = 9;
    waiting = false;
    std::memcpy(buffer, &udp, udp.size());
    return udp.size();
}
int SessionSocket::writeTo(const void *data, int size, SessionEndpoint *to)
{
    assert(this == &datagramSocket && to->port == 1000 && data && size == 4);
    ++packetsSent;
    return sendResult;
}
int SessionSocket::write(const void *data, int size)
{
    assert(this == &streamSocket && data && size == 4);
    ++streamSends;
    return sendResult;
}
int closesocket(int socket) { ++closes; lastSocket = socket; return 0; }
int send(int socket, const char *data, int size, int flags)
{
    assert(size == 4 && !flags);
    if (socket == 11)
        assert(data[2] == SessionBusy);
    else
        assert(socket == 10 && data[2] == Heartbeat);
    ++streamSends;
    lastSocket = socket;
    return sendResult;
}
int recv(int socket, char *data, int size, int flags)
{
    assert(socket == (sessionHost ? 10 : 1) && !flags && size > 0);
    ++streamReads;
    if (offset == available)
        return -1;
    if (readLimit && size > readLimit)
        size = readLimit;
    if (size > available - offset)
        size = available - offset;
    std::memcpy(data, (char *)&tcp + offset, size);
    offset += size;
    return size;
}

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(callback == updateBusyPeer && priority == 30000 && size == sizeof(BusyPeer));
    assert(!std::strcmp(name, "LMain") && !taskCountLocal);
    ++taskCountLocal;
    return &busy;
}
void destroyTask(Task *task)
{
    assert(task == &busy && taskCountLocal == 1);
    --taskCountLocal;
}

int VoiceService::receive(SessionUser user, unsigned char *data, int size)
{
    assert(this == &voiceService && size == 10);
    assert(user.low == 90u + voiceCount && data[9] == 120 + voiceCount);
    ++voiceCount;
    return 0;
}
void receivePlayerFrames(WorldUpdate world) { assert(!order && world.sequence == 321); ++order; }
void receiveEnemyFrames(WorldUpdate world) { assert(order == 1 && world.sequence == 321); ++order; }
void receiveWorldEvents(WorldUpdate world) { assert(order == 2 && world.records[1031] == 25); ++order; }
void receivePlayerInput(PlayerInputBatch batch) { assert(batch.sequence == 445); ++reads; }

static void setup()
{
    for (int i = 1; i <= 4; ++i) {
        failAt = i;
        startup = 0;
        assert(startSessionNetwork() == (i < 4 ? 100 + i : 0));
        assert(startup == (i < 4 ? i : 3));
    }
    assert(!datagramSocket.valid() && !streamSocket.valid() && !discoverySocket.valid());
    assert(!receiveSessionPacket());
    for (int i = 1; i <= 4; ++i) {
        failOpen = i;
        opened = bound = controls = options = 0;
        assert(openSessionSockets() == (i == 4));
        assert(opened == (i < 4 ? i : 3));
        assert(bound == i - 1 && controls == bound && options == (i > 1));
    }
    assert(allowSending && !guestAccepted && socketsOpen && !streamBytes);
}

template <class T> static void dispatch(int type, const T &body)
{
    udp = SessionPacket(type);
    std::memcpy(udp.data(), &body, sizeof(body));
    waiting = true;
    int count = datagrams;
    unsigned before = tick;
    assert(receiveSessionPacket() == type);
    assert(tick == before + 1 && lastMessageTime == tick);
    assert(!streamReads && datagrams == count + 1 && !waiting);
}

static void messages()
{
    udp = SessionPacket(Heartbeat);
    waiting = true;
    assert(receiveSessionPacket() == Heartbeat);
    assert(lastMessageTime == tick && tick == 1);
    WorldUpdate world = {};
    world.sequence = 321;
    world.records[1031] = 25;
    dispatch(WorldFrames, world);
    assert(order == 3);
    PlayerInputBatch batch = {};
    batch.sequence = 445;
    dispatch(PlayerInputs, batch);
    assert(reads == 1);
    dispatch(SessionSignals, 17u);
    assert(peerReady && sessionSignals() == 17);
    dispatch(MenuChoice, ChoiceMessage{22, -4});
    assert(remoteSelection == -4 && remoteActions == 22 && playerFramesReady == 1);
    dispatch(MenuPreview, PreviewMessage{0, 3, 7});
    assert(remoteSelection == 0x703);
    dispatch(MenuConfirmation, ConfirmationMessage{9, 5});
    assert(remoteSelection == 0x509 && sessionSignals() == 25);
    dispatch(MenuCursor, short(-41));
    assert(remoteSelection == -41);
    peerUser = {13, 24, 5};
    StatusMessage status = {6, {13, 24, 9}, {}};
    dispatch(SessionStatus, status);
    assert(sessionStatus == 6);
    for (int i = 0; i < 3; ++i) {
        status = {1, peerUser, {}};
        if (!i)
            ++status.sender.low;
        if (i == 1)
            ++status.sender.high;
        if (i == 2)
            ++status.sender.flags;
        dispatch(SessionStatus, status);
        assert(sessionStatus == 6);
    }
    VoiceMessage voice = {};
    voice.count = 5;
    for (int i = 0; i < 5; ++i) {
        voice.records[i].user.low = 90 + i;
        voice.records[i].data[9] = 120 + i;
    }
    dispatch(SessionRecordList, voice);
    assert(voiceCount == 5);
    LobbyMessage lobby = {};
    for (int i = 0; i < 9; ++i) {
        lobby.fields[i] = {(unsigned short)i, 0, 1, {}};
        lobby.fields[i].points = (100LL + i) << 32 | (50 + i);
    }
    dispatch(LobbyUpdate, lobby);
    assert(!std::memcmp(&lobby, lobbyStats[RemotePlayerStats].fields, sizeof(lobby)));
    udp = SessionPacket(SessionBusy);
    waiting = true;
    assert(!receiveSessionPacket() && lastMessageTime == tick && !streamReads);
}

static void client()
{
    error = WouldBlock;
    unsigned before = tick;
    assert(!receiveSessionPacket() && !streamBytes && tick == before);
    tcp = SessionPacket(MenuCursor);
    *(short *)tcp.data() = 76;
    available = tcp.size();
    readLimit = 1;
    assert(!receiveSessionPacket() && streamBytes == 1 && offset == 1);
    assert(!receiveSessionPacket() && streamBytes == 2 && offset == 2);
    assert(!receiveSessionPacket() && streamBytes == 4 && offset == 4);
    assert(!receiveSessionPacket() && streamBytes == 5 && offset == 5);
    assert(receiveSessionPacket() == MenuCursor && !streamBytes && offset == 6);
    assert(remoteSelection == 76 && tick == before + 1);
    SessionEndpoint source = {};
    SessionPacket result(0);
    for (int split = 1; split <= 5; ++split) {
        offset = readLimit = 0;
        available = split;
        assert(receiveStream(&result, &source) == 0 && streamBytes == split);
        assert(receiveStream(&result, &source) == 0 && streamBytes == split);
        available = tcp.size();
        assert(receiveStream(&result, &source) == 6 && !streamBytes);
        assert(source.family == 2 && source.address == hostAddress && source.port == htons(1002));
        assert(result.kind() == MenuCursor && *(short *)result.data() == 76);
    }
    SessionPacket heartbeat(Heartbeat);
    SessionAddress guest((unsigned short)0, 1000);
    sendResult = 4;
    assert(sendSessionPacket(&heartbeat, &guest) == 4 && packetsSent == 1);
    assert(!sendSessionPacket(&heartbeat, nullptr) && !streamSends);
    streamConnected = 1;
    assert(sendSessionPacket(&heartbeat, nullptr) == 4 && streamSends == 1);
    sendResult = -1;
    assert(sendSessionPacket(&heartbeat, nullptr) == -1 && !allowSending);
    assert(sendSessionPacket(&heartbeat, &guest) == 0 && packetsSent == 1);
    allowSending = 1;
    streamConnected = 0;
}

static void host()
{
    sessionHost = 1;
    offset = 0;
    assert(receiveSessionPacket() == MenuCursor && guestAccepted && streamConnected);
    assert(restarts == 1 && guestSocket == 10 && guestEndpoint.address == 601);
    assert(taskCountLocal == 1 && busy.socket == 11 && busy.peer.address == 602);
    updateBusyPeer(&busy);
    assert(lastSocket == 11 && busy.phase == 1 && !busy.wait);
    for (int i = 0; i < 601; ++i)
        updateBusyPeer(&busy);
    assert(busy.phase == 1 && busy.wait == 601 && !closes);
    updateBusyPeer(&busy);
    assert(busy.phase == 2 && !closes);
    updateBusyPeer(&busy);
    assert(busy.phase == 1000 && closes == 1 && lastSocket == 11);
    updateBusyPeer(&busy);
    assert(!taskCountLocal && guestSocket == 10 && guestAccepted && allowSending);
    SessionPacket heartbeat(Heartbeat);
    sendResult = 4;
    assert(sendSessionPacket(&heartbeat, nullptr) == 4 && lastSocket == 10);
    assert(!receiveSessionPacket() && !sessionDisconnected && restarts == 1);
    error = 10054;
    assert(!receiveSessionPacket() && sessionDisconnected && !socketsOpen && !allowSending);
    assert(closes == 2 && lastSocket == 10 && drained[0] == 3 && drained[2] == 3);
    assert(closed[0] == 1 && closed[1] == 1 && closed[2] == 1);
    closeSessionSockets();
    assert(closes == 2);
}

int main()
{
    setup();
    messages();
    client();
    host();
}
