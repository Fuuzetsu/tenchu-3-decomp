#include "effect_render.h"
#include "kim_to.h"
#include "model_motion.h"
#include "recorded_frame.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>

extern bool kimDustPass;
extern unsigned splitPacketCalls;
extern int online, effectRoll;
extern float roll;
void setTestSessionHost(bool value);
static Actor player;
static JointPose joints[34];

static void tick(int mode = 0)
{
    resetEffectQueue();
    runTasks(mode);
}

static const EffectWord *packet(unsigned view, unsigned index)
{
    assert(index < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
}

static void checkLayers()
{
    recordedEffectMask = 7;
    setTestSessionHost(true);
    clearRecordedEffects();
    auto *parent = static_cast<KimTo *>(createKimTo(&player.lighting));
    auto *trail = static_cast<Tornado *>(taskHead->next);
    assert(taskCount == 7 && parent->id == 3 && recordedEffectMask == 15);
    assert(trail->source == &player.lighting.position && trail->stop == &parent->stop);
    assert(shortEffectCount == 1 && shortEffects[0].type == 87 && !shortEffects[0].option);
    assert(shortEffects[0].value[0] == 3);
    gameFlags = SplitScreen;
    kimDustPass = true;
    splitPacketCalls = 0;
    tick();
    assert(splitPacketCalls == 2 && parent->ring.delay == 30 && parent->dust.alpha[0] == 20);
    assert(parent->ribbons.tip[0][5].x == 15.5f && parent->ribbons.inner[1][5].x == 18);
    assert(trail->life[0] == 15 && trail->halfLife[0] == 7 && trail->spin[0] == 0.4f);
    assert(trail->outer[0][0].y == -180 && trail->height[0] == 35);
    for (int i = 0; i < 2; ++i) {
        assert(effectCount[i] == 70);
        assert(packet(i, 0)[1].bits == EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
        assert(packet(i, 47)[21 + 44 * 6].bits == 44 && packet(i, 0)[24].bits == 0xaaaaaa);
        assert(packet(i, 48)[21 + 60 * 6].bits == 60 && packet(i, 49)[24].bits == 0xffc08080);
        assert(packet(i, 50)[25].bits == 0x14202020);
    }
    tick(1);
    assert(splitPacketCalls == 4 && trail->life[0] == 15 && !trail->alpha[0]);
    gameFlags = 0;
    kimDustPass = false;
    tick();
    assert(trail->growth[0] == 0.2f && trail->outer[0][1].y == -180);
    assert(trail->inner[0][0].y == -149 && trail->life[0] == 14 && trail->timer == 30);
    tick();
    assert(trail->alpha[0] == 9 && packet(0, 0)[24].bits == 0x0daaaaaa);
    for (int i = 3; i < 31; ++i)
        tick();
    assert(parent->ring.phase == 1 && !parent->ring.delay);
    player.lighting.position.x = 42;
    tick();
    assert(parent->ring.phase == 2 && parent->ring.center.y == -5 && parent->ring.center.x == 42);
    assert(packet(0, 50)[25].bits == 0x14ffffff);
    tick();
    assert(parent->ring.radius == 120 && parent->ring.alpha == 15);
    stopKimTo(parent);
    assert(recordedEffectMask == 7 && shortEffectCount == 2);
    assert(shortEffects[1].type == 88 && shortEffects[1].value[0] == 3);
    tick();
    assert(!effectCount[0] && !effectCount[1]);
    tick();
    assert(taskCount == 2);
    clearRecordedEffects();
    recordedEffectMask = ~0u;
    parent = static_cast<KimTo *>(createKimTo(&player.lighting));
    assert(parent->id == 255 && !shortEffectCount);
    stopKimTo(parent);
    assert(!shortEffectCount && recordedEffectMask == ~0u);
    tick();
    tick();
    assert(taskCount == 2);
    setTestSessionHost(false);
}

static void checkReplay()
{
    recordedEffectId = 7;
    recordedTimers[7] = 1;
    auto *parent = static_cast<KimTo *>(createKimTo(&player.lighting));
    assert(parent->id == 7 && !shortEffectCount);
    tick();
    assert(!parent->stop);
    recordedTimers[7] = 0;
    tick();
    assert(parent->stop && parent->ring.delay == 29 && effectCount[0] == 70);
    tick();
    assert(!effectCount[0] && !shortEffectCount);
    tick();
    assert(taskCount == 2);
    online = 0;
    createKimTo(&player.lighting);
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

void checkKimTo()
{
    auto view = firstViewMatrix, projection = firstProjection;
    auto view2 = secondViewMatrix, projection2 = secondProjection;
    auto *savedPlayer = playerActors[0];
    auto savedRoll = roll;
    auto mask = recordedEffectMask, calls = splitPacketCalls;
    auto id = recordedEffectId;
    int savedEffectRoll = effectRoll, savedOnline = online, timer = recordedTimers[7];
    playerActors[0] = &player;
    player.lighting.joints = joints;
    player.lighting.jointCount = 34;
    player.lighting.position = {0, 0, 200, 1};
    for (int i = 0; i < 34; ++i)
        joints[i].world.rows[3] = {float(i), -10, 200, 1};
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 15000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00004f;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    online = 1;
    effectRoll = -1;
    roll = 0.5f;
    checkLayers();
    checkReplay();
    firstViewMatrix = view;
    firstProjection = projection;
    secondViewMatrix = view2;
    secondProjection = projection2;
    recordedEffectMask = mask;
    recordedEffectId = id;
    recordedTimers[7] = timer;
    playerActors[0] = savedPlayer;
    splitPacketCalls = calls;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
    online = savedOnline;
}
