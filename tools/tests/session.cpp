#include "player_frame.h"
#include "session_packet.h"
#include <cassert>
#include <cstddef>
#include <cstring>
#include <initializer_list>

static_assert(sizeof(PlayerInputFrame) == 28 && offsetof(PlayerInputFrame, heading) == 18);
static_assert(sizeof(PlayerInputBatch) == 116 && sizeof(ChoiceMessage) == 6);
static_assert(sizeof(SessionRecord) == 22 && sizeof(SessionPacket) == 1256);

Actor *playerActors[2];
int sessionHost, remotePlayback, recordingFrame, sessionClosing, onlineEnabled;
unsigned hostAddress = 1, guestAddress = 2;
SessionTimer recordTimer, heartbeatTimer, linkTimer;
SessionPacket sessionRecords(7);

static Actor player;
static int sends, received, closes;
static unsigned target, now, link;
static SessionPacket sent(0);

SessionAddress::SessionAddress(const unsigned &ip, unsigned short portNumber)
{
    address = ip;
    port = portNumber;
}
SessionAddress *SessionAddress::get() { return this; }
int SessionTimer::isRunning() { return running; }
float SessionTimer::seconds() { return accumulated / 1000.0f; }
void SessionTimer::restart() { running = 1; accumulated = 0; }

unsigned readLinkFlags() { return link; }
unsigned sessionMilliseconds() { return now; }
int receiveSessionPacket() { return ++received < 3; }
void closeSession() { ++closes; }

int sendSessionPacket(SessionPacket *packet, SessionAddress *to)
{
    assert(!to || to->port == 1000);
    target = to ? to->address : 0;
    sent.type = packet->kind();
    sent.length = packet->length;
    assert(sent.length >= 2 && sent.length <= sizeof(packet->payload));
    std::memcpy(sent.payload, packet->payload, packet->size() - 4);
    ++sends;
    return -1;
}

template <class T> static T message(unsigned kind)
{
    assert(sent.kind() == kind && sent.size() == sizeof(T) + 4);
    T body;
    std::memcpy(&body, sent.data(), sizeof(body));
    return body;
}

static void sizes()
{
    const int fixed[] = {0, 10, 146, 34, 42, 2, 30, 2, 1250, 0, 0, 118,
                         6, 8, 10, 6, 4, 2, 50, 2, 51, 2, 2, 146, 0};
    for (int i = 0; i < 25; ++i) {
        SessionPacket packet(i);
        assert(packet.capacity() == sizeof(packet) && packet.headerLength() == 3);
        assert(packet.kind() == i && packet.length == fixed[i]);
        packet.recordCount = 5;
        assert(packet.extraLength() == (i == 7 ? 112 : 0));
        assert(packet.size() == fixed[i] + packet.extraLength() + 2);
        packet.setPayloadLength(44);
        assert(packet.length == (i == 8 ? 46 : fixed[i]));
    }
}

static PlayerInputBatch record()
{
    gameMode = InMission;
    updateClientInput();
    assert(!playerWriteIndex);
    playerActors[1] = &player;
    player.playerIndex = 1;
    playerWriteIndex = playerReadIndex = 196;
    playbackPaused = 1;
    updateClientInput();
    playbackPaused = 0;
    sessionHost = 1;
    updateClientInput();
    assert(playerWriteIndex == 196);
    sessionHost = 0;
    inputSequence = 100;
    for (int i = 0; i < 4; ++i) {
        player.buttons = ButtonX | i;
        player.recentButtons = ButtonB | i;
        player.pressedButtons = ButtonA | i;
        player.stickAxes.all = 0x12345678;
        player.stickSpeed = 2;
        stickHeading[0] = i * 0.25f;
        repeatButtons[0] = ButtonY | i;
        updateClientInput();
        assert(sends == (i == 3));
    }
    assert(!playerWriteIndex && !playerReadIndex && inputSequence == 104 && target == hostAddress);
    PlayerInputBatch batch = message<PlayerInputBatch>(PlayerInputs);
    assert(batch.sequence == 100 && batch.frames[3].heading == 0.75f);
    assert(batch.frames[1].repeat == (ButtonY | 1) && batch.frames[0].speed == 2);
    sessionHost = 1;
    assert(sendPlayerInput() == 1 && target == guestAddress && sends == 2);
    return batch;
}

static void playback(PlayerInputBatch batch)
{
    playerReadIndex = playerWriteIndex = 196;
    playerFramesReady = 0;
    playbackPaused = 1;
    remotePlayback = 0;
    inputSequence = batch.sequence - 8;
    playerInputFrames[195] = batch.frames[1];
    receivePlayerInput(batch);
    assert(inputSequence == 104 && remotePlayback && !playbackPaused);
    assert(playerFramesReady == 12 && playerWriteIndex == 8);
    for (int i = 196; i < 204; ++i) {
        auto &pad = playerInputFrames[i % PlaybackFrames];
        assert(pad.buttons == (ButtonX | 1) && pad.recent == (ButtonB | 1));
        assert(!pad.pressed && pad.repeat == (ButtonY | 1) && pad.sticks.all == 0x04040404);
        assert(!pad.speed && !pad.heading);
    }
    batch.sequence = 96;
    batch.frames[0].buttons = ButtonB;
    receivePlayerInput(batch);
    assert(playerWriteIndex == 8 && playerFramesReady == 12 && inputSequence == 104);
    assert(playerInputFrames[8].buttons == ButtonB);
    gameMode = TitleScreen;
    readRemoteInput();
    assert(playerReadIndex == 196);
    gameMode = InMission;
    readRemoteInput();
    assert(playerReadIndex == 198 && playerFramesReady == 10);
    readRemoteInput();
    assert(!playerReadIndex && playerFramesReady == 8);
    for (int i = 0; i < 4; ++i)
        readRemoteInput();
    for (int i = 0; i < 4; ++i) {
        readRemoteInput();
        assert(player.buttons == unsigned(ButtonX | i) && player.recentButtons == unsigned(ButtonB | i));
        assert(player.pressedButtons == unsigned(ButtonA | i) && pressedButtons[1] == player.pressedButtons);
        assert(player.stickSpeed == 2 && sticks[1].all == 0x12345678);
        assert(stickHeading[1] == i * 0.25f && repeatButtons[1] == unsigned(ButtonY | i));
    }
    assert(!playerFramesReady && playerReadIndex == 7 && playerReadStalls == 1);
    for (int start : {0, 198}) {
        for (int gap : {8, 9, 60, 61}) {
            playerReadIndex = start;
            playerFramesReady = gap;
            playerWriteIndex = (start + gap) % PlaybackFrames;
            readRemoteInput();
            int consumed = gap > 60 ? 5 : gap > 8 ? 2 : 1;
            assert(playerReadIndex == (start + consumed) % PlaybackFrames);
            assert(playerFramesReady == gap - consumed);
        }
    }
    // The retail catch-up limit clamps the read cursor to zero on underflow.
    playerFramesReady = 1;
    playerWriteIndex = 0;
    playerReadIndex = 199;
    readRemoteInput();
    assert(!playerReadIndex && !playerFramesReady && playerReadStalls == 2);
}

static void menus()
{
    sends = 0;
    sessionFrame = 4;
    sendMenuChoice(3, 1, 0, 0);
    sendMenuCursor(4);
    sendMenuPreview(3, 4, 12);
    assert(!sends && pendingActions == 1);
    ++sessionFrame;
    sendMenuChoice(5, 0, 1, 0);
    assert(sends == 1 && !pendingActions && !sessionFrame && target == guestAddress);
    receiveMenuChoice(message<ChoiceMessage>(MenuChoice));
    assert(remoteMenuChoice() == 5 && remoteActions == 3 && playerFramesReady == 1);
    sessionFrame = 1;
    sendMenuChoice(7, 0, 1, 1);
    assert(sends == 2 && !target && pendingActions == 0x80000002);
    receiveMenuChoice(message<ChoiceMessage>(MenuChoice));
    assert(remoteMenuChoice() == 7 && sessionSignals() == 16 && playerFramesReady == 2);
    clearSessionSignal(16);
    sendMenuChoice(9, 1, 0, 1);
    receiveMenuChoice(message<ChoiceMessage>(MenuChoice));
    assert(remoteMenuChoice() == 9 && sessionSignals() == 8 && playerFramesReady == 3);
    clearSessionSignal(8);
    sessionHost = 0;
    sessionFrame = 10;
    sendMenuPreview(3, 4, 12);
    auto preview = message<PreviewMessage>(MenuPreview);
    assert(preview.flags == 12 && target == hostAddress);
    receiveMenuPreview(preview);
    assert(remoteMenuChoice() == 0x403 && !sessionSignals());
    sendMenuConfirmation(1, 2);
    assert(!target);
    receiveMenuConfirmation(message<ConfirmationMessage>(MenuConfirmation));
    assert(remoteMenuChoice() == 0x201 && sessionSignals() == 8);
    sendMenuCursor(11);
    receiveMenuCursor(message<short>(MenuCursor));
    assert(remoteMenuChoice() == 11 && target == hostAddress);
    queueSessionSignal(1);
    queueSessionSignal(4);
    sendSessionSignals();
    assert(!target && !queuedSignals);
    receiveSessionSignals(message<unsigned>(SessionSignals));
    assert(sessionSignals() == 13 && peerReady);
}

static void timers()
{
    sends = 0;
    link = 3;
    sessionSuspended = 1;
    updateMenuSession();
    assert(linkActive() && linkTimer.running && !sends);
    link = 2;
    linkTimer.accumulated = 500;
    pollLinkStatus();
    assert(linkActive());
    ++linkTimer.accumulated;
    pollLinkStatus();
    assert(!linkActive());
    sessionSuspended = 0;
    onlineEnabled = 1;
    lastMessageTime = 1;
    now = 8001;
    sessionRecords.recordCount = 2;
    heartbeatTimer.accumulated = 500;
    recordTimer.accumulated = 100;
    updateMenuSession();
    assert(!sends && received == 3 && sessionFrame == 11);
    ++heartbeatTimer.accumulated;
    ++recordTimer.accumulated;
    ++now;
    playbackPaused = 1;
    updateMenuSession();
    assert(sends == 2 && sent.kind() == 17 && !sessionRecords.recordCount);
    assert(!heartbeatTimer.accumulated && !recordTimer.accumulated);
    assert(closes == 1 && !playbackPaused && sessionFrame == 11);
    ignoreSessionTimeout = 1;
    updateMenuSession();
    assert(received == 4 && sessionFrame == 12 && closes == 1);
}

int main()
{
    sizes();
    playback(record());
    menus();
    timers();
}
