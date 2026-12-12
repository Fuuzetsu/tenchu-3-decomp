#include "continue.h"
#include "audio.h"
#include "block_pool.h"
#include "body_list.h"
#include "camera_control.h"
#include "fade.h"
#include "pause.h"
#include "results.h"
#include "screen.h"
#include "texture_cache.h"
#include <cassert>
#include <cmath>
#include <initializer_list>

unsigned repeatButtons[2], pressedButtons[2], confirmButton = ButtonA, cancelButton = ButtonB;
CameraController *cameraControllers[2];
unsigned displayFlags;
static Actor player;
static int fadeTicks, track, fadeRequests, closeRequests, cameraResets, eventsEnded;
void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
void startFade(int frames, FadeMode mode)
{
    assert(mode == ToHalfBlack && frames == 30);
    fadeTicks = frames;
}
int fadeComplete() { return !fadeTicks; }
int musicState() { return track; }
int fadeMusic(unsigned short rate) { assert(rate == 550); return ++fadeRequests > 1; }
int closeMusic() { return ++closeRequests > 1; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(id == (pressedButtons[0] & ButtonA ? 39 : 38));
    assert(channel == 2 && left == MaxVolume && right == MaxVolume);
    return 1;
}
void endCameraEvent(int index) { assert(index == 0); ++eventsEnded; }
void resetCameraController(CameraController *cam, const Vec4 *pos, float heading, int mode)
{
    assert(!mode && pos == &player.lighting.position && pos->x == 45 && heading == 1);
    ++cameraResets;
}
void playActorAnimation(Actor *actor, int animation, int blendFrames)
{
    assert(actor == &player && animation == 0 && blendFrames == 0);
}
void drawDebugBounds(const Vec4 *, const Vec4 *, unsigned, int) { assert(false); }
void drawCylinder(const Vec4 *, float, float, unsigned, int) { assert(false); }

static void checkBodies()
{
    static Actor bodies[48];
    initBodyLists();
    assert(actorBodyCapacity == 16 && !actorBodyCount && !secondaryBodyCount);
    assert(stageContact.category == 25000 && stageContact.radius == 10 && stageContact.height == 100);
    assert(playerContactRange == 300 && actorContactRange == 200);
    setContactRanges(50, 51);
    assert(playerContactRange == 300 && actorContactRange == 51);
    for (int i = 0; i < 48; ++i) {
        Actor *a = &bodies[i];
        a->position.z = (float)(48 - i);
        a->category = (short)(i + 1);
        a->height = -20;
        a->radius = 1;
        a->playerIndex = 2;
        assert(registerActor(a) && registerSecondaryBody(a));
        if (i == 2) {
            sortActorBodies();
            assert(actorBodies[0] == &bodies[1] && actorBodies[1] == &bodies[2]);
        }
        assert(actorBodyCapacity == (i + 1) / 16 * 16 + 16);
        assert(actorBodyCapacity == secondaryBodyCapacity);
        assert(!actorBodies[i + 1] && !secondaryBodies[i + 1]);
    }
    sortActorBodies();
    for (int i = 0; i < 48; ++i) {
        assert(actorBodies[i] == &bodies[47 - i]);
        assert(secondaryBodies[i] == actorBodies[i]);
    }
    detachActor(&bodies[12]);
    detachActor(&bodies[12]);
    assert(actorBodyCount == 47 && !actorBodies[47] && actorBodies[35] == &bodies[11]);
    reattachActor(&bodies[12]);
    reattachActor(&bodies[12]);
    assert(actorBodyCount == 48 && actorBodies[47] == &bodies[12]);
    sortActorBodies();

    short category = 0;
    assert(findContact(&bodies[47], &category) == &bodies[47] && category == 48);
    assert(findOtherContact(&bodies[47], &category) == &bodies[46] && category == 47);
    assert(contactQuery == &bodies[47] && otherContactQuery == contactQuery);
    registerPlayer(&bodies[47], 1);
    playerActors[1] = &bodies[47];
    assert(contactPlayerTwo(&bodies[46], &category) == &bodies[47] && category == 48);
    playerActors[1]->stateFlags |= 0x200000;
    assert(!contactPlayerTwo(&bodies[46], &category) && category == 48);
    unregisterPlayer(1);
    assert(!contactPlayerTwo(&bodies[46], &category));
    for (Actor &a : bodies) {
        unregisterActor(&a);
        unregisterSecondaryBody(&a);
    }
    assert(!actorBodyCount && !secondaryBodyCount && !actorBodies[0] && !secondaryBodies[0]);
    assert(!findContact(&bodies[47], &category) && !contactQuery);
    releaseBodyLists();
    assert(!actorBodies && !secondaryBodies);
}

static void checkOverlap()
{
    Vec4 a = {0, 0, 0, 1}, b = {3, 0, 4, 1}, c = {-3, -20, -4, 1};
    assert(cylindersOverlap(&a, -10, 3, &b, -10, 4));
    b.x = 4;
    assert(!cylindersOverlap(&a, -10, 3, &b, -10, 4));
    assert(sphereOverlapsBody(&a, -10, 3, &b, 0, 4));
    assert(segmentBoundsOverlap(&a, -10, 1, &b, &c, 0));
    b.y = 1;
    assert(!segmentBoundsOverlap(&a, -10, 1, &b, &b, 100));
    b.y = 4;
    assert(sphereOverlapsBody(&a, -10, 3, &b, 0, 4));
    b.y = 5;
    assert(!sphereOverlapsBody(&a, -10, 3, &b, 0, 4));

    CompoundBody group = {};
    CollisionBody test = {}, part = {};
    group.parts[2] = &part;
    part.collisionFlags = 1;
    assert(checkBodyParts(&test, &group));
    assert(test.source == &part && test.contactType == 1 && !part.contact);
    part.collisionFlags = 0;
    assert(checkBodyParts(&test, &group) && part.contact == &test);
}

static void tick(unsigned keys = 0)
{
    drawQueue.first = nullptr;
    drawQueue.count = 0;
    pressedButtons[0] = keys;
    if (fadeTicks)
        --fadeTicks;
    runTasks(0);
}

static void checkContinue(int action, int music, bool accept)
{
    playerActors[0] = &player;
    player.action = action;
    player.phaseFrame = 5;
    track = music;
    controlLocks = 0x20;
    timerFlags = 0x80;
    fadeRequests = closeRequests = 0;
    int result = 0;
    ContinuePrompt *prompt = startContinue(&result);
    assert(taskCount == 3 && controlLocks == 0x28);
    tick();
    assert(fadeTicks == 30 && timerFlags == 0x81 && controlLocks == 0x2f);
    for (int i = 0; i < 29; ++i) {
        tick();
        assert(!drawQueue.count);
    }
    tick();
    assert(prompt->step == 1 && drawQueue.count == 1);
    if (action == 23 || action == 24) {
        tick(ButtonA);
        assert(prompt->step == 1 && drawQueue.commands[0].textured[0].color == 0x808080);
        player.phaseFrame = 6;
    }
    for (unsigned i = 1; i <= 15; ++i) {
        tick(ButtonA);
        assert(drawQueue.count == 1 && drawQueue.commands[0].texture == 14);
        assert(drawQueue.commands[0].textured[0].color >> 24 == (i == 15 ? 255 : 16 * i));
    }
    assert(prompt->step == 3 && !result);
    tick(accept ? ButtonA | ButtonB : ButtonB);
    if (!accept) {
        assert(prompt->step == 100);
        tick();
        if (track == MusicPlaying) {
            assert(prompt->step == 101 && fadeRequests == 1);
            tick();
            tick();
            assert(prompt->step == 103 && fadeRequests == 2);
            tick();
            assert(prompt->step == 103);
            track = MusicStopped;
            tick();
            assert(prompt->step == 104);
        } else
            assert(prompt->step == 110 && !fadeRequests);
        tick();
        tick();
        if (music != MusicPlaying)
            tick();
        assert(closeRequests == 2);
    } else
        assert(!closeRequests && !fadeRequests);
    assert(prompt->step == 120 && !result);
    tick();
    assert(!drawQueue.count && result == (accept ? 1 : 2));
    assert(timerFlags == 0x80 && controlLocks == 0x28);
    tick();
    assert(taskCount == 2);
}

static void checkRestore()
{
    initBodyLists();
    ActorAction actions[1] = {};
    ActorType type = {};
    type.actions = actions;
    player.type = &type;
    player.lighting.position = {45, -20, 8, 1};
    player.lighting.rotation.y = 1;
    player.areaLayer = 3;
    requestCheckpoint();
    saveCheckpoint();
    player.areaLayer = 9;
    player.lighting.position = {0, 0, 0, 1};
    player.lighting.rotation.y = 2;
    player.flags = ActorDetached | ActorInEvent;
    player.lighting.motionFlags = 33;
    player.lighting.renderFlags = 0x400;
    player.collisionFlags = 2;
    player.effectFlags = 3;
    player.effectTimer = player.appearanceTimer = 5;
    stageActors.playerEventFlags = 5;
    stageEffectFlags = 0xffffffff;
    healthAfterChange[0] = 12;
    missionStats[0].stealthGauge = missionStats[0].displayedGauge = 57;
    setPlayerControlLock(1);
    assert((controlLocks & 9) == 9 && stageActors.playerLockFlags == 1);
    restorePlayer(&player);
    assert(player.previousHealth == 12 && healthBeforeChange[0] == 100 && healthAfterChange[0] == 100);
    assert(player.health == 100 && player.areaLayer == 3 && player.position.x == 45);
    assert(!player.action && !player.phaseFrame && !player.flags && !player.collisionFlags);
    assert(playerBodies[0] == &player && player.bodyType == 2);
    assert(!player.effectFlags && !player.effectTimer && !player.appearanceTimer);
    assert(!player.lighting.motionFlags && !player.lighting.renderFlags);
    assert(stageActors.playerEventFlags == 1 && !stageActors.playerLockFlags);
    assert(!missionStats[0].stealthGauge && !missionStats[0].displayedGauge);
    assert(cameraResets == 1 && eventsEnded == 1 && controlLocks == 0x20);
    assert(stageEffectFlags == 0x87ffffff);
    releaseBodyLists();
}

void checkContactTask();

int main()
{
    alignas(16) static unsigned char memory[1024 * 1024], bitmap[512];
    static Allocation records[64];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 64);
    initTasks();
    checkBodies();
    checkOverlap();
    checkContactTask();
    checkContinue(23, MusicPlaying, true);
    checkContinue(24, MusicPlaying, false);
    checkContinue(0, MusicIdle, false);
    checkRestore();
}
