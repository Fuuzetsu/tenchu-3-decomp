#include "actor_profiles.h"
#include "character.h"
#include "enemy.h"
#include "model_frame.h"
#include "model_motion.h"
#include "player_frame.h"
#include "player_load.h"
#include "revival.h"
#include "scene_actor.h"
#include "session_packet.h"
#include "stage_control.h"
#include <cassert>

static_assert(sizeof(ActorFrame) == 22);
StageActors stageActors;
Actor *playerActors[2];
AnimationChange playerAnimationChanges[2];
int recordingFrame, viewPlaybackFrame, jointPlayback, remotePlayback, sessionHost;
unsigned controlLocks, stickButtons[2], recentStickButtons[2], stickPressed[2];
unsigned pressedButtons[2], menuButtons[2], repeatButtons[2];
StickAxes sticks[2];
short stickSpeed[2];
float stickHeading[2], healthBeforeChange[2], healthAfterChange[2];

static Actor players[2], joint, enemy;
static ActorType types[2];
static ActorAttachment attachment;
static ActorAnimation other;
static int meshId, marker, motion, shared, blend, updates, moves, timers;
static int request, stages, draws, rendered, modelMode, suppressed, batches;
static unsigned signals;

Actor *jointPlayer(int index) { return index ? &joint : nullptr; }
int legacyFileIndex(const LegacyModel *) { return meshId; }
void playActorAnimation(Actor *, int id, int duration) { motion = id; blend = duration; }
void playSharedAnimation(Actor *, int id, int duration) { shared = id; blend = duration; }
void drawAimMarker(int visible, int valid, int index)
{
    assert(visible == 1);
    marker = 2 * index + valid;
}
void requestMode12Action(Actor *) {}
unsigned remapButtons(unsigned buttons, int pad) { assert(!pad); return buttons; }
int suppressMenuRepeat() { return suppressed; }
unsigned sessionSignals() { return signals; }
void clearSessionSignal(unsigned flags) { signals &= ~flags; }
void requestActorAction(Actor *, short flags) { request = flags; }
void updateActorAnimation(Actor *) { ++updates; }
void updateActorPosition(Actor *) { ++moves; }
int updateActorTimers(Actor *) { return ++timers; }
void updateActorLights(Actor *) {}
int drawActorModel(ModelLighting *, int mode) { modelMode = mode; return ++draws; }
void queueRemoteEffect(ModelLighting *, int id) { rendered = id; }
void updateStage(Actor *actor) { assert(actor == &players[0]); ++stages; }
int sendPlayerInput() { return ++batches; }

static void recordAndPlay()
{
    for (int p = 0; p < 2; ++p) {
        Actor &actor = players[p];
        playerActors[p] = &actor;
        actor.playerIndex = p;
        actor.type = &types[p];
        types[p].character = p;
        types[p].animations = &other;
        actor.animations = &other;
        actor.lighting.rotation = {-0.6789f, 1.2349f, 0, 0};
        actor.health = 85.99f;
        actor.previousHealth = 90.5f;
        actor.attachment = &attachment;
    }
    meshId = 88;
    attachment.lighting.legacy = reinterpret_cast<LegacyModel *>(&attachment);
    players[0].animations = rikimaruAlternateAnimations;
    players[1].lighting.motionFlags = HoldFinalFrame;
    players[0].lighting.renderFlags = 0x100000;
    players[1].lighting.renderFlags = 0x80000000;
    recordPlayerFrames();
    assert(playerFrames[0][0].health == 0);
    sessionHost = 1;
    for (int f = 0; f < PlaybackFrames; ++f) {
        recordingFrame = f;
        for (int p = 0; p < 2; ++p) {
            float x = f + 300 * p + 0.75f;
            players[p].lighting.position = {x, -x, 123.25f, 1};
            playerAnimationChanges[p] = {(unsigned char)f, -2, 4, 0x60, 0};
        }
        recordPlayerFrames();
        for (int p = 0; p < 2; ++p) {
            ActorFrame &frame = playerFrames[p][f];
            assert(frame.x == f + 300 * p && frame.y == -frame.x && frame.z == 123);
            assert(frame.pitch == -678 && frame.heading == 1234);
            assert(frame.change.animation == f && frame.change.alternate == !p);
            assert(frame.change.actorIndex == (p ? 0xe0 : 0x60));
            assert(frame.attachment == (p ? 88 : (short)0x8058));
            assert(playerAnimationChanges[p].animation == 255 && !playerAnimationChanges[p].actorIndex);
        }
    }
    sessionHost = 0;
    playerFramesReady = 1;
    for (int f = PlaybackFrames - 1; f >= 0; --f) {
        viewPlaybackFrame = f;
        for (int p = 0; p < 2; ++p) {
            Actor &actor = players[p];
            playPlayerFrame(p);
            assert(actor.position.x == f + 300 * p && actor.position.y == -actor.position.x);
            assert(actor.position.z == 123 && actor.lighting.rotation.y == 1.234f);
            assert(actor.lighting.rotation.x == -0.678f && healthAfterChange[p] == 85 && healthBeforeChange[p] == 90);
            assert(actor.animations == (p ? &other : rikimaruAlternateAnimations));
            assert(actor.anchorA.x == actor.position.x && actor.anchorB.y == actor.position.y);
            assert(marker == p * 2 + 1 && motion == f && blend == -2);
            assert(!!(actor.lighting.motionFlags & HoldFinalFrame) == p);
        }
    }
    assert(playersPlayed == 2 * PlaybackFrames);
}

static void sharedMotions()
{
    playerFramesReady = playersPlayed = 0;
    Actor &actor = players[1];
    ActorFrame &frame = playerFrames[1][0];
    joint = actor;
    joint.health = 12;
    jointPlayback = sessionHost = 1;
    recordingFrame = 0;
    meshId = 15;
    recordPlayerFrames();
    assert(playerFrames[0][0].health == 85 && frame.health == 12);
    assert(playerFrames[0][0].attachment == 15);
    players[0].attachment = nullptr;
    attachment.lighting.legacy = nullptr;
    recordPlayerFrames();
    assert(playerFrames[0][0].attachment == 15 && !frame.attachment);
    jointPlayback = sessionHost = 0;
    frame.change.source = 0;
    frame.change.animation = 42;
    frame.change.blendFrames = -1;
    frame.change.alternate = 1;
    frame.change.actorIndex = 0x40;
    playPlayerFrame(1);
    assert(actor.animations == ayameAlternateAnimations && actor.actionBlends == ayameAlternateBlends);
    assert(actor.sharedAnimations == players[0].animations && shared == 42 && blend == -1 && marker == 2);
    stageActors.actors[3] = &enemy;
    enemy.animations = &other;
    frame.change.source = 2;
    frame.change.actorIndex = 0x83;
    types[1].character = Tesshu;
    playPlayerFrame(1);
    assert(actor.animations == tesshuAlternateAnimations && actor.actionBlends == tesshuAlternateBlends);
    assert(actor.sharedAnimations == &other && (actor.lighting.motionFlags & HoldFinalFrame));
    frame.change.source = 4;
    frame.change.animation = 0xff;
    actor.stagePosition.x = 2000;
    types[1].character = FirstEquipmentType;
    playPlayerFrame(1);
    assert(actor.animations == alternateEquipmentAnimations[0] && actor.actionBlends == alternateEquipmentBlends[0]);
    assert(actor.stagePosition.x == 2000 && playersPlayed == 0);
}

static void clientFrames()
{
    Actor &actor = players[1];
    stickButtons[0] = ButtonX;
    recentStickButtons[0] = ButtonB;
    stickPressed[0] = ButtonA;
    stickSpeed[0] = 20;
    sticks[0].all = 0x12345678;
    signals = 0xc0;
    actor.lighting.flags = 0x20000;
    playerFrames[1][0].attachment = (short)0x8059;
    updateClientPlayer(&actor);
    assert(actor.buttons == ButtonX && actor.recentButtons == ButtonB && actor.pressedButtons == ButtonA);
    assert(actor.stickSpeed == 20 && actor.stickAxes.all == 0x12345678);
    assert(signals == 0x40 && request == 4 && modelMode == 0x3002 && rendered == 89 && !stages);
    suppressed = 1;
    pressedButtons[0] = menuButtons[0] = ButtonA;
    updateClientPlayer(&actor);
    assert(!actor.buttons && actor.stickAxes.all == 0x04040404 && !pressedButtons[0] && !menuButtons[0]);
    remotePlayback = playerFramesReady = controlLocks = 1;
    for (int i = 0; i < InputBatchSize; ++i)
        updateClientPlayer(&actor);
    assert(batches == 1 && playerWriteIndex == 4 && playersPlayed == 8);
    assert(playerInputFrames[0].sticks.all == 0x04040404 && !playerInputFrames[0].buttons);
    actor.flags |= ActorRemoved;
    updateClientPlayer(&actor);
    assert(draws == 6 && updates == 7 && moves == 7 && timers == 7);
    controlLocks = remotePlayback = 0;
    updateClientPlayer(&players[0]);
    assert(signals == 0 && stages == 1 && modelMode == 2 && players[0].buttons == ButtonX);
    redrawClientPlayer(&players[0]);
    assert(stages == 2 && draws == 8 && updates == 8);
}

int main()
{
    recordAndPlay();
    sharedMotions();
    clientFrames();
}
