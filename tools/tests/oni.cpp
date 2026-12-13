#include "actor_events.h"
#include "effect_render.h"
#include "gero.h"
#include "model_draw.h"
#include "model_motion.h"
#include "oni_effect.h"
#include "screen.h"
#include "screen_capture.h"
#include "stage_resources.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll;
extern float roll;
static ModelLighting model;
static JointPose joints[34];

static void tick(int mode = 0)
{
    resetEffectQueue();
    runTasks(mode);
}

static const EffectWord *packet(int view, unsigned index)
{
    assert(index < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
}

static void finish()
{
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

static void checkVisibility()
{
    float health = 0;
    stageLayout = 1;
    currentStage = 8;
    model.submittedFrame = renderFrame - 1;
    createOniEffects(&model, &health);
    auto *fire = static_cast<OniFire *>(taskHead->next);
    auto *mist = static_cast<OniMirror *>(fire->next);
    auto *drop = static_cast<OniDrop *>(mist->next);
    auto *band = static_cast<OniBand *>(drop->next);
    assert(taskCount == 15 && band->offset == -18);
    tick();
    assert(!effectCount[0] && !drop->phase && !fire->phase[0] && !band->phase);
    model.submittedFrame = renderFrame;
    gameFlags = SplitScreen;
    tick();
    assert(drop->phase && drop->height == -10 && drop->delay == 90);
    assert(mist->life[9] == 15 && fire->life[19] == 15 && fire->alpha[19] == 120);
    assert(band->phase && band->tile == 2 && band->period == 5.5f);
    for (int i = 0; i < 2; ++i) {
        assert(effectCount[i] == 41);
        assert(packet(i, 0)[25].bits == 0x0c8358a5);
        assert(packet(i, 20)[1].bits == EFFECT_ADDRESS(drawCaptureQuad));
        assert(packet(i, 30)[25].bits == 0x80800000);
        auto *strip = packet(i, 31);
        assert(strip[1].bits == EFFECT_ADDRESS((drawTextureMesh<TriangleStrip, InverseSourceAlpha>)));
        assert(strip[22 + 6 * 12].bits == 12 && strip[25].bits == 0x7c0b070a);
        assert(strip[26].scalar == 128.5f / 256 && strip[27].scalar == 160.5f / 256);
    }
    float u = packet(0, 20)[25].scalar;
    assert(std::fabs(packet(1, 20)[25].scalar - u - captureWidth / 2) < 0.001f);
    online = 1;
    tick(1);
    assert(packet(0, 20)[25].scalar == packet(1, 20)[25].scalar && fire->life[0] == 15);
    online = gameFlags = 0;
    currentStage = 9;
    health = 100;
    tick();
    assert(!effectCount[0] && !effectCount[1] && fire->life[0] == 15);
    stageLayout = 0;
    health = 0.99f;
    tick();
    assert(!effectCount[0] && band->time == 2.5f);
    health = 1;
    Wind wind = {};
    wind.velocity.x = 1;
    stageWind = &wind;
    float x = fire->position[0].x;
    tick();
    assert(fire->position[0].x == x + 1 && fire->alpha[0] == 112);
    assert(mist->radius[0] == 19.6f && drop->height == -9.5f);
    stageWind = nullptr;
    for (int i = 1; i < 8; ++i)
        tick();
    assert(band->tile == 3 && !band->tileTimer && fire->tile[0] == 3);
    assert(drop->splashed && drop->delay == 87 && taskCount == 16);
    assert(taskHead->next->update == updateOniMist);
    mist->stop = fire->stop = 1;
    tick();
    assert(!(mist->taskFlags & TaskActive) && !(fire->taskFlags & TaskActive));
    finish();
}

static void checkRibbons()
{
    ModelLighting second = {}, third = {};
    second.joints = joints;
    second.jointCount = 34;
    auto *a = createOniAura(&model);
    auto *b = createOniAura(&second);
    assert(a && b && a->slot == 0 && b->slot == 1 && !createOniAura(&third));
    setModelEffect(&second, 0, 1);
    setModelEffect(&model, 1, 0);
    gameFlags = SplitScreen;
    tick();
    assert(a->tip[0][7].x == 30 && a->inner[1][7].x == 23 && b->subdivisions == 6);
    for (int view = 0; view < 2; ++view) {
        assert(effectCount[view] == 2);
        auto *strip = packet(view, 0);
        assert(strip[1].bits == EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
        assert(strip[21 + 6 * 84].bits == 84 && strip[24].bits == 0xa6e0e0e0);
        assert(std::fabs(strip[21].scalar - 25) < 0.001f);
        assert(std::fabs(packet(view, 1)[21].scalar - 30) < 0.001f);
    }
    setModelEffect(&second, 0, 0);
    setModelEffect(&model, 1, 1);
    joints[30].world.rows[3].x = 42;
    tick();
    assert(a->tip[0][0].x == 42 && a->tip[0][1].x == 42 && a->tip[0][2].x == 30);
    assert(effectCount[0] == 2 && effectCount[1] == 2);
    assert(packet(0, 0)[25].scalar == packet(0, 0)[37].scalar);
    assert(std::fabs(packet(1, 0)[25].scalar - packet(0, 0)[25].scalar - captureWidth / 2) < 0.001f);
    second.renderFlags |= 0x400;
    tick();
    assert(oniAuras[0] == a && !oniAuras[1]);
    tick();
    gameFlags = 0;
    finish();
    assert(!oniAuras[0] && !oniAuras[1]);
}

void checkOni()
{
    auto view = firstViewMatrix, projection = firstProjection;
    auto view2 = secondViewMatrix, projection2 = secondProjection;
    auto layout = stageLayout;
    auto stage = currentStage;
    auto savedRoll = roll;
    int savedEffectRoll = effectRoll, savedOnline = online;
    model.joints = joints;
    model.jointCount = 34;
    for (int i = 0; i < 34; ++i) {
        joints[i].world = identity;
        joints[i].world.rows[3] = {float(i), -10, 200, 1};
    }
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 15000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00004f;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    online = gameFlags = 0;
    effectRoll = -1;
    roll = 0.5f;
    checkVisibility();
    checkRibbons();
    firstViewMatrix = view;
    firstProjection = projection;
    secondViewMatrix = view2;
    secondProjection = projection2;
    stageLayout = layout;
    currentStage = stage;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
    online = savedOnline;
}
