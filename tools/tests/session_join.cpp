#include "session_join.h"
#include "voice_chat.h"
#include "session_frames.h"
#include "save.h"
#include "character.h"
#include "controller.h"
#include "multiplayer_menu.h"
#include <cassert>
#include <cstring>
#include <cstddef>

static_assert(sizeof(SessionAccount) == 112 && sizeof(NetworkAddress) == 36);
static_assert(sizeof(JoinMessage) == 48 && sizeof(JoinReply) == 49);
static_assert(offsetof(SessionAccount, passcode) == 32 && offsetof(SessionAccount, logonResult) == 108);
static_assert(offsetof(InvitedMatch, privateFree) == 72);
static_assert(sizeof(void *) != 4 || (sizeof(InvitedMatch) == 80 && offsetof(InvitedMatch, quality) == 76));
static_assert(sizeof(ConnectionInfo) == 24);
static_assert(sizeof(LobbyAttributes) == 144 && sizeof(LobbyAttribute) == 16);

unsigned hostAddress = 10, guestAddress, sessionSeed;
unsigned sessionRosterMask;
signed char sessionStageRanks[6], sessionCharacterFlags;
int playerPort[2] = {2, 0}, sessionHost;
GameProgress progress;
SaveBuffer gameSave;
static SessionPacket wire(0);
static int datagrams, reads, writes, restarts, failAddress;
static bool udp;
void testVoiceChat();
int voiceMessages[16], voiceMessageCount;

SessionAddress::SessionAddress(const SessionEndpoint &source) : SessionEndpoint(source) {}
SessionAddress::SessionAddress(const unsigned &ip, unsigned short number)
{
    address = ip;
    port = number;
}
SessionIP SessionAddress::ip() { return {address}; }
SessionAddress *SessionAddress::get() { return this; }
SessionTimer::SessionTimer() {}
void SessionTimer::restart() { assert(this == &recordTimer); ++restarts; }

int XNetInAddrToXnAddr(SessionIP ip, NetworkAddress *out, void *key)
{
    assert(ip.value == 27 && !key);
    std::memset(out, 83, sizeof(*out));
    return failAddress ? -1 : 0;
}

int QueryPerformanceCounter(long long *time)
{
    *time = 0x123456789abcdef0LL;
    return 1;
}

unsigned short savedSkills(short player)
{
    assert(player == 0 || player == 1);
    return 0x1234 + player;
}

int sendSessionPacket(SessionPacket *packet, SessionAddress *to)
{
    ++writes;
    if (packet->kind() == SessionStatus) {
        assert(voiceMessageCount < 16);
        voiceMessages[voiceMessageCount++] = ((StatusMessage *)packet->data())->status;
    }
    if (packet->kind() == SessionRecordList)
        assert(to && to->address == hostAddress && to->port == 1000);
    else
        assert(!to);
    std::memcpy(&wire, packet, packet->size());
    return packet->size();
}

static int deliver(SessionPacket *packet, SessionEndpoint *from)
{
    *from = {2, 1000, 27, {}};
    std::memcpy(packet, &wire, wire.size());
    return wire.size();
}

int receiveDatagram(SessionPacket *packet, SessionEndpoint *from)
{
    ++datagrams;
    return udp ? deliver(packet, from) : 0;
}

int receiveStream(SessionPacket *packet, SessionEndpoint *from)
{
    ++reads;
    return deliver(packet, from);
}

static ConnectionInfo probe = {0, 0, 10, 10, 0, 0, 25, 120, 16000, 170001};

static void quality()
{
    LobbyResult entry = {};
    entry.quality = &probe;
    selectedLobby = entry;
    assert(connectionQuality(&entry) == 0);
    assert(connectionQuality(nullptr) == 0);
    probe.medianDelay = 121;
    assert(connectionQuality(&entry) == 1);
    probe.medianDelay = 250;
    assert(connectionQuality(&entry) == 1);
    probe.received = 9;
    assert(connectionQuality(&entry) == 2);
    probe.received = 10;
    probe.medianDelay = 120;
    probe.downstream = 170000;
    assert(connectionQuality(&entry) == 1);
    probe.downstream = 100000;
    assert(connectionQuality(&entry) == 1);
    probe.downstream = 99999;
    assert(connectionQuality(&entry) == 2);
    probe.downstream = 170001;
    probe.upstream = 15999;
    assert(connectionQuality(&entry) == 2);
    ConnectionInfo hosting = probe;
    hosting.upstream = 16000;
    hostingLobby = 1;
    InvitedMatch result = {};
    result.quality = &hosting;
    result.publicFree = 1;
    invitedLobby = result;
    assert(!connectionQuality(nullptr) && connectionQuality(&entry) == 2);
    hostingLobby = 0;
    invitedLobby = {};
}

static void join()
{
    LobbyAttributes &local = lobbyStats[LocalPlayerStats];
    assert(local.complete() && !local.points() && !local.wins() && !local.losses());
    for (int i = 0; i < 7; ++i)
        assert(local.fields[i].id == i && local.fields[i].type == 1);
    assert(local.fields[7].id == 0xfffe && local.fields[7].type == 2);
    assert(local.fields[8].id == 0xffff && local.fields[8].type == 1);
    local.fields[8].value = 76;
    local.fields[2].type = 0;
    assert(!local.complete());
    local.reset();
    assert(local.complete() && local.fields[8].value == 76);
    local.setRank(3);
    local.setPoints(0x100001055LL);
    std::strcpy(localAccount.name, "Guest");
    localAccount.user = {6, 12, 2};
    for (int i = 0; i < 8; ++i)
        gameSave.data.controls[2][i] = 7 - i;
    assert(sendJoinRequest() && wire.size() == 52 && writes == 1);
    udp = true;
    failAddress = 1;
    assert(receiveJoinPacket() == JoinRequest && !guestAddress && !guestName[0]);
    assert(!peerUser.low && !guestNetworkAddress.bytes[0]);
    failAddress = 0;
    assert(receiveJoinPacket() == JoinRequest && guestAddress == 27);
    assert(!reads && datagrams == 2 && !std::strcmp(guestName, "Guest"));
    assert(guestNetworkAddress.bytes[35] == 83 && guestRank == 3 && guestPoints == 0x1055);
    assert(sessionQuality == 2 && !std::memcmp(&peerUser, &localAccount.user, 12));
    assert(!std::memcmp(guestControls, gameSave.data.controls[2], 8));
    udp = false;
    assert(cancelJoin() && wire.size() == 4 && receiveJoinPacket() == CancelJoin);
    assert(joinCancelled && reads == 1);
    assert(sendJoinReply(0, 1) && wire.size() == 4 && receiveJoinPacket() == JoinDeclined);
    assert(!sessionSeed && !hostName[0]);

    std::strcpy(localAccount.name, "Host");
    localAccount.user = {12, 14, 1};
    progress.flags[1] = 53;
    progress.unlocks = 0x87654321;
    for (int i = 0; i < 6; ++i)
        progress.extra[i].rank[0] = i - 1;
    gameSave.data.settings[0] = 1;
    assert(sendJoinReply(1, 1) && wire.size() == 53);
    assert(sessionCharacterFlags == 53 && sessionRosterMask == 0x87654321);
    assert(sessionSeed == 0x9abcdef0 && onlineSkills[0] == 0x1234 && onlineSkills[1] == 0x1235);
    assert(sessionStageRanks[0] == -1 && sessionStageRanks[5] == 4);
    sessionCharacterFlags = sessionRosterMask = sessionSeed = 0;
    onlineSkills[0] = onlineSkills[1] = 0;
    std::memset(sessionStageRanks, 0, 6);
    gameSave.data.settings[0] = 2;
    assert(receiveJoinPacket() == JoinAccepted && sessionMode == 1);
    assert(!std::strcmp(hostName, "Host") && !std::memcmp(&peerUser, &localAccount.user, 12));
    assert(sessionCharacterFlags == 53 && sessionRosterMask == 0x87654321);
    for (int i = 0; i < 6; ++i)
        assert(sessionStageRanks[i] == i - 1);
    assert(onlineSkills[0] == 0x1234 && onlineSkills[1] == 0x1235);
    assert(sessionSeed == 0x9abcdef0 && savedStealthKills == 2 && gameSave.data.settings[0] == 1);
    wire = SessionPacket(SessionBusy);
    assert(receiveJoinPacket() == SessionBusy && sessionBusy);
    wire = SessionPacket(SessionSignals);
    *(unsigned *)wire.data() = 9;
    assert(receiveJoinPacket() == SessionSignals && peerReady && sessionSignals() == 9);
    wire = SessionPacket(Heartbeat);
    assert(!receiveJoinPacket());
}

static void voice()
{
    unsigned char samples[10] = {};
    int before = writes;
    voiceDisabled = 1;
    assert(voiceCallbacks.queueVoice(0, sizeof(samples), samples) == 0 && !sessionRecords.recordCount);
    voiceDisabled = 0;
    for (int i = 0; i < 5; ++i) {
        assert(sessionRecords.recordCount == i && writes == before);
        samples[0] = i;
        assert(!voiceCallbacks.queueVoice(0, sizeof(samples), samples));
    }
    assert(writes == before + 1 && !sessionRecords.recordCount && restarts == 1);
    assert(wire.kind() == SessionRecordList && wire.size() == 116);
    auto *batch = (VoiceMessage *)wire.data();
    assert(batch->count == 5);
    for (int i = 0; i < 5; ++i) {
        assert(!std::memcmp(&batch->records[i].user, &localAccount.user, 12));
        assert(batch->records[i].data[0] == i);
    }
    sendVoiceStatus(7);
    assert(wire.kind() == SessionStatus && writes == before + 2);
    auto *status = (StatusMessage *)wire.data();
    assert(status->status == 7 && !std::memcmp(&status->sender, &localAccount.user, 12));
    assert(!status->other.low && !status->other.high && !status->other.flags);
}

int main()
{
    quality();
    join();
    voice();
    testVoiceChat();
}
