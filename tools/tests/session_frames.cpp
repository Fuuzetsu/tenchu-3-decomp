#include "actor_events.h"
#include "audio.h"
#include "controller.h"
#include "health_display.h"
#include "hud_frames.h"
#include "model_draw.h"
#include "recorded_frame.h"
#include "scene_actor.h"
#include "session_frames.h"
#include "session_packet.h"
#include "sound_frame.h"
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>

static_assert(sizeof(PadPacket) == 22 && sizeof(SessionPad) == 18);
static_assert(sizeof(LoadoutFrame) == 19 && sizeof(ObjectiveFrame) == 5);
static_assert(sizeof(SoundFrame) == 65 && sizeof(SessionMarkers) == 28);

int sessionHost, jointLeader, jointPlayback, remotePlayback, playersPlayed;
int playbackFrame, viewPlaybackFrame, recordingFrame, effectWriteFrame, effectReadFrame;
int sessionSuspended, onlineEnabled, ignoreSessionTimeout, sessionClosing, playerPort[2];
unsigned lastMessageTime, renderFrame;
short currentStage;
HealthFrame healthFrames[PlaybackFrames];
PlayerAlertFrame alertFrames[PlaybackFrames];
PadPacket padPackets[4];
Actor *playerActors[2];
StageActors stageActors;
AnimationChange playerAnimationChanges[2];
ItemList extraItems[2];

static Actor players[2];
static CollisionBody prop;
static int soundCount, played[8], sources[8], polls, beats, received, pending, closed;
static int packed, batches, health, effects, resets;
static unsigned now, sent;
static Vec4 at[8];

int onlineSessionActive() { return onlineEnabled; }
int isSessionHost() { return sessionHost; }
int playEffect(unsigned short id, unsigned char source)
{
    assert(!source);
    played[soundCount] = id;
    sources[soundCount++] = -1;
    return 1;
}
void playActorSound(unsigned short id, CollisionBody *actor)
{
    assert(actor);
    if (actor != playerActors[0] && actor != playerActors[1])
        assert(actor->category == 5);
    at[soundCount].x = actor->position.x;
    at[soundCount].y = actor->position.y;
    at[soundCount].z = actor->position.z;
    played[soundCount] = id;
    sources[soundCount++] = actor == playerActors[0] ? 0 : actor == playerActors[1] ? 1 : 2;
}

void pollLinkStatus() { ++polls; }
unsigned sessionMilliseconds() { return now; }
int sendHeartbeat() { return ++beats; }
void closeSession() { ++closed; }
int receiveSessionPacket()
{
    ++received;
    if (!pending)
        return 0;
    --pending;
    return 1;
}
int sendSessionPacket(SessionPacket *packet, SessionAddress *address)
{
    assert(!address && packet->kind() == SessionSignals);
    sent |= *(unsigned *)packet->data();
    return 1;
}
void resetJointPlaybackMist() { ++resets; }
void playHealthDisplays() { ++health; }
void playRecordedEffects() { assert(health == effects + 1); ++effects; }
int packPlayerFrames() { assert(!packed); packed = 1; return 1; }
int packEnemyFrames() { assert(packed == 1); packed = 2; return 1; }
int sendWorldFrames() { assert(packed == 2); packed = 0; ++batches; return 1; }

static void sounds()
{
    recordingFrame = viewPlaybackFrame = 199;
    SoundFrame &frame = soundFrames[199];
    recordEffect(10, 1);
    onlineEnabled = 1;
    recordEffect(11, 1);
    sessionHost = 1;
    recordEffect(12, 0);
    assert(!frame.count);
    recordEffect(13, 1);
    assert(frame.count == 1 && frame.id[0] == 0xc00d && !frame.x[0]);
    jointPlayback = 1;
    playerActors[0] = &players[0];
    playerActors[1] = &players[1];
    players[1].stagePosition = {-2.7f, 22.5f, 123.1f, 0};
    recordEffect(14, 0);
    assert(frame.count == 2 && frame.x[1] == -2 && frame.y[1] == 22 && frame.z[1] == 123);
    players[0].position.x = 20;
    players[1].position.x = 22;
    prop.position = {-555.5f, 80.25f, 31.9f, 0};
    assert(uintptr_t(&players[1]) <= UINT32_MAX && uintptr_t(&prop) <= UINT32_MAX);
    for (int p = 0; p < 2; ++p)
        recordEffect(15 + p, (unsigned)uintptr_t(&players[p]));
    for (int i = 0; i < 8; ++i)
        recordEffect(17 + i, (unsigned)uintptr_t(&prop));
    assert(frame.count == 8 && frame.x[2] == 20 && frame.x[3] == 22);
    assert(frame.id[2] == 0x800f && frame.id[3] == 0x4010);
    players[0].position.x = 44;
    players[1].position.x = 66;
    prop.position.x = 0;
    playRecordedSounds();
    assert(soundCount == 8);
    for (int i = 0; i < 8; ++i)
        assert(played[i] == i + 13);
    assert(sources[0] == -1 && sources[1] == -1);
    assert(!sources[2] && at[2].x == 44 && sources[3] == 1 && at[3].x == 66);
    for (int i = 4; i < 8; ++i)
        assert(sources[i] == 2 && at[i].x == -555 && at[i].y == 80 && at[i].z == 31);
    frame = {};
}

static void displays()
{
    recordingFrame = viewPlaybackFrame = 73;
    ItemDisplay display = {};
    for (int player = 0; player < 2; ++player) {
        display.player = player;
        ItemList &extra = extraItems[player];
        extra.size = 1;
        extra.slots[0].item = 12;
        for (int n = 0; n <= 8; ++n) {
            for (int start = 0; start < (n ? n : 1); ++start) {
                Loadout bag = {};
                display.bag = &bag;
                bag.size = n;
                bag.lastCursor = 2;
                bag.selected = -1;
                bag.previous = 5;
                bag.cursor = start;
                for (int j = 0; j < n; ++j)
                    bag.slots[j] = {short(j - 1), (unsigned char)(j + 11), 0};
                extra.size = 1;
                extra.slots[0].blink = start;
                recordLoadout(&display);
                Loadout dest = {};
                display.bag = &dest;
                extra = {};
                int pickup = -1;
                playLoadout(&display, &pickup);
                assert(!pickup && dest.lastCursor == 2 && dest.selected == -1 && dest.previous == 5);
                assert(dest.size == n && !dest.cursor);
                assert(extra.size == !(start % 2) && extra.slots[0].item == 12);
                for (int j = 0; j < n && j < 7; ++j) {
                    int slot = (start + j) % n;
                    assert(dest.slots[j].item == slot - 1 && dest.slots[j].count == slot + 11);
                }
                assert(!dest.slots[7].count);
            }
        }
        for (int timer = -1; timer <= 1; ++timer) {
            for (int status = 0; status <= 1; ++status) {
                Loadout bag = {};
                bag.pickupTimer = timer;
                bag.pickupStatus = status;
                display.bag = &bag;
                recordLoadout(&display);
                int pickup;
                playLoadout(&display, &pickup);
                assert(pickup == (timer > 0 && !status));
            }
        }
    }
    for (currentStage = 0; currentStage <= 30; ++currentStage) {
        ClearEvent host = {}, guest = {};
        host.timeLeft = 36000;
        host.firstCount = 4;
        if (currentStage == 22)
            host.coopScore = 245;
        else
            host.secondCount = 2;
        guest.flashTime = 32;
        recordObjective(&host);
        playObjective(&guest);
        assert(guest.timeLeft == (currentStage == 20 || currentStage == 23 ? 36000 : 0));
        assert(guest.firstCount == (currentStage == 23 ? 6 : 0));
        if (currentStage == 22)
            assert(guest.coopScore == 245);
        else
            assert(!guest.secondCount);
        assert(guest.flashTime == (currentStage == 22 || currentStage == 23 ? 0 : 32));
    }
    for (int result = 0; result <= 4; ++result)
        sendObjectiveSignal(result);
    assert(queuedSignals == 0xe000);
    sendSessionSignals();
    assert(!queuedSignals && sent == 0xe000);
    receiveSessionSignals(sent | 8);
    for (int result = 1; result <= 3; ++result)
        assert(readObjectiveSignal() == result);
    assert(!readObjectiveSignal() && sessionSignals() == 8);
    clearSessionSignal(8);
}

static void reset()
{
    std::memset(playerAnimationChanges, 0x55, sizeof(playerAnimationChanges));
    stageActors.count = 7;
    sessionSeed = 2003;
    std::srand(sessionSeed);
    int first = std::rand();
    now = 123;
    alertFrames[199].alert = 9;
    playerInputFrames[57].recent = 5;
    sessionMarkers.count = 6;
    sessionMarkers.points[5].x = 26;
    inputSequence = worldSequence = 18;
    lastEnemyFrame = 99;
    savedWriteFrames = {15, 16, 17, 18};
    ignoreSessionTimeout = remotePlayback = playbackPaused = 1;
    playerFramesReady = playerFrameSteps = playerReadStalls = 11;
    healthFrames[40].count = 1;
    resetSessionFrames();
    assert(std::rand() == first && framesPerEnemy == 8 && lastMessageTime == now);
    assert(!recordingFrame && !viewPlaybackFrame && !playbackFrame && lastEnemyFrame == 99);
    assert(!jointPlayback && !remotePlayback && !playbackPaused && !ignoreSessionTimeout);
    assert(!playerFramesReady && !playerFrameSteps && !playerReadStalls);
    assert(!sessionMarkers.count && !sessionMarkers.points[5].x && !playerInputFrames[57].recent);
    assert(!alertFrames[199].alert && !objectiveFrames[73].value && !loadoutFrames[73].extra);
    assert(!worldSequence && !inputSequence && sessionFrame == 1 && resets == 1);
    assert(!savedWriteFrames.player && !savedWriteFrames.enemy &&
           !savedWriteFrames.effects && !savedWriteFrames.events);
    for (const AnimationChange &c : playerAnimationChanges)
        assert(c.animation == 255 && c.source == 255 && !c.blendFrames && !c.actorIndex && !c.unknown04);
    assert(healthFrames[40].count == 1);
    stageActors.count = 0;
    resetSessionFrames();
    assert(!framesPerEnemy && resets == 2);
}

static void session()
{
    onlineEnabled = 0;
    sessionHost = 0;
    advanceRecording();
    assert(!recordingFrame);
    assert(updateGameSession() && polls == 1 && !beats && !received);
    sessionSuspended = onlineEnabled = 1;
    assert(updateGameSession() && polls == 2 && !beats && !received);
    sessionSuspended = 0;
    playbackPaused = 1;
    pending = 3;
    now += 8000;
    assert(!updateGameSession() && beats == 1 && received == 4 && !closed);
    setSessionSignal(4);
    assert(updateGameSession() && !playbackPaused && sessionFrame == 1);
    clearSessionSignal(4);
    ++now;
    playbackPaused = 1;
    assert(updateGameSession() && closed == 1 && !playbackPaused && received == 5);
    sessionClosing = 1;
    assert(updateGameSession() && closed == 1);
    sessionClosing = 0;
    lastMessageTime = now;
    ignoreSessionTimeout = 1;
    assert(updateGameSession() && sessionFrame == 1);
    ignoreSessionTimeout = 0;
    peerReady = 1;
    assert(updateGameSession() && sessionFrame == 1);
    peerReady = 0;
    assert(updateGameSession() && sessionFrame == 2 && renderFrame == 1);
    sessionHost = 1;
    playerPort[0] = 3;
    padPackets[3].pad.rightY = -220;
    padPackets[3].pad.buttons = 0x1234;
    assert(!updateGameSession() && hostPadWrite == 1 && !hostPadRead);
    assert(hostPadFrames[0].rightY == -220 && hostPadFrames[0].buttons == 0x1234);
    remotePlayback = 1;
    assert(!updateGameSession() && hostPadWrite == 2 && hostPadRead == 1);
    playerFramesReady = 1;
    hostPadRead = 3;
    assert(updateGameSession() && hostPadWrite == 3 && hostPadRead == 3);
    assert(sessionFrame == 3 && renderFrame == 1);
    for (int i = 1; i <= PlaybackFrames; ++i) {
        playerFrameSteps = 1;
        int next = i % PlaybackFrames;
        healthFrames[next].count = 4;
        soundFrames[next].count = 8;
        assert(updateGameSession() && !playerFrameSteps);
        assert(!healthFrames[next].count && !soundFrames[next].count);
        assert(recordingFrame == next && effectWriteFrame == next && eventWriteFrame == next);
        assert(batches == i / 4 && viewPlaybackFrame == next / 4 * 4);
        assert(effectReadFrame == viewPlaybackFrame && eventReadFrame == viewPlaybackFrame);
        assert(hostPadWrite == (i + 3) % PlaybackFrames);
    }
    assert(sessionFrame == 203 && !packed);
}

static int advance(int start, int end)
{
    int next = (start + 1) % PlaybackFrames;
    return next == end && next ? next - 1 : next;
}

static void client()
{
    sessionHost = 0;
    resetSessionFrames();
    remotePlayback = 1;
    playersPlayed = 1;
    playerFramesReady = 12;
    recordingFrame = 8;
    assert(updateGameSession() && !viewPlaybackFrame && !effects && playerFramesReady == 12);
    int served = 0;
    for (int start = 0; start < PlaybackFrames; ++start) {
        for (int gap = 0; gap < PlaybackFrames; ++gap) {
            int end = (start + gap) % PlaybackFrames;
            viewPlaybackFrame = playbackFrame = start;
            eventReadFrame = effectReadFrame = (start + 40) % PlaybackFrames;
            recordingFrame = enemyWriteFrame = end;
            effectWriteFrame = eventWriteFrame = (end + 40) % PlaybackFrames;
            playersPlayed = 2;
            playerFramesReady = 200;
            unsigned frame = sessionFrame;
            assert(updateGameSession() && sessionFrame == frame + 1 && renderFrame == frame);
            int skip = gap > 60 ? 4 : gap > 8 ? 1 : 0;
            int pose = (start + skip) % PlaybackFrames;
            assert(lastEnemyFrame == pose && playbackFrame == advance(pose, end));
            if (!gap) {
                assert(viewPlaybackFrame == start - 1 && playerReadStalls == start + 1);
                assert(playersPlayed == 2 && playerFramesReady == 200);
            } else {
                ++served;
                assert(viewPlaybackFrame == advance(pose, end));
                int other = (start + (skip ? skip * 2 : 40)) % PlaybackFrames;
                assert(effectReadFrame == advance(other, effectWriteFrame) && eventReadFrame == effectReadFrame);
                assert(!playersPlayed && playerFramesReady == 199 - skip);
            }
            assert(health == served && effects == served);
        }
    }
}

int main()
{
    sounds();
    displays();
    reset();
    session();
    client();
}
