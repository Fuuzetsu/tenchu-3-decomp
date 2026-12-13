#include "effect_render.h"
#include "block_pool.h"
#include "screen.h"
#include "stage_layers.h"
#include "stage_splash.h"
#include "tracked_effects.h"
#include "stage3_dust.h"
#include "stage17_effects.h"
#include "view.h"
#include <cassert>
#include <cmath>

extern int effectRoll;
static bool visible, beams;
static int queries;

signed char areaIsActive(const Vec4 *position, int *layer)
{
    assert(!layer);
    ++queries;
    if (position == &stage17Beams[0].position)
        return beams;
    return visible;
}

static void tick(int mode = 0)
{
    resetEffectQueue();
    queries = 0;
    runTasks(mode);
    assert(!effectCount[1]);
}

static const EffectWord *packet(unsigned index)
{
    assert(index < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[index];
}

static void checkDust()
{
    createStage3Dust();
    auto *dust = static_cast<Stage3Dust *>(taskHead->next);
    assert(dust->groups && !dust->groups[0].puffTimer && !dust->groups[1].pointTimer);
    tick();
    assert(queries == 4 && !effectCount[0] && !dust->groups[0].pointTimer);
    // Supply a puff in the first active pass. The points reuse its depth.
    dust->groups[0].puffTimer = dust->groups[1].puffTimer = 60;
    visible = true;
    tick();
    assert(effectCount[0] == 4 && queries == 4);
    assert(dust->groups[0].life[0] == 179 && !dust->groups[0].puffTimer);
    assert(packet(0)[25].bits == 0x01050505 && packet(0)[22].scalar == -50.5f);
    assert(packet(1)[1].bits == EFFECT_ADDRESS((drawSolidList<PointList, InverseSourceAlpha>)));
    assert(!packet(1)[21].bits && packet(1)[2].scalar == packet(0)[2].scalar);
    for (int i = 1; i < 11; ++i)
        tick();
    assert(dust->groups[0].pointLife[0] == 59 && dust->groups[1].pointLife[0] == 59);
    assert(packet(1)[24].bits == 0x01808020 && packet(1)[25].bits == 1);
    tick(1);
    assert(queries == 2 && dust->groups[1].pointLife[0] == 59);
    visible = false;
    tick();
    assert(dust->groups[0].puffTimer == 10 && !effectCount[0]);
    visible = true;
    for (int i = 11; i < 30; ++i)
        tick();
    assert(packet(1)[24].bits == 0x3c808020);
    for (int i = 30; i < 90; ++i)
        tick();
    assert(packet(0)[25].bits == 0x5a050505 && dust->groups[0].life[1] == 151);
    tick();
    assert(packet(0)[25].bits == 0x59050505);
    visible = false;
    stageSignals = EndStage;
    tick(1);
    assert(!dust->groups && !(dust->taskFlags & TaskActive));
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

static void checkStage17()
{
    createStage17Effect();
    auto *effect = static_cast<Stage17Effect *>(taskHead->next);
    float yaw = effect->beams[0].yaw, reverse = effect->beams[1].yaw;
    assert(yaw == 0.78539819f && effect->beams[1].pitch < -1);
    visible = true;
    tick();
    assert(effect->timer == 1 && effect->beams[0].yaw == yaw);
    assert(queries == 27 && effectCount[0] == 25);
    assert(packet(0)[25].bits == 0x3b800000 && packet(1)[25].bits == 0x01800000);
    for (int i = 1; i < 61; ++i)
        tick();
    assert(!effect->timer && effect->phase == 1);
    assert(packet(0)[25].bits == 0x00800000 && packet(1)[25].bits == 0x3c800000);
    visible = false;
    beams = true;
    tick();
    assert(queries == 27 && effectCount[0] == 18 * 4);
    assert(std::abs(effect->beams[0].yaw - wrapAngle(yaw + 0.0087266462f)) < 1e-5f);
    assert(std::abs(effect->beams[1].yaw - wrapAngle(reverse - 0.0087266462f)) < 1e-5f);
    assert(packet(0)[22].scalar == 100 && packet(0)[24].scalar == -3000);
    assert(packet(0)[25].bits == 0x10800080 && packet(0)[37].bits == 0x10808000);
    assert(packet(3)[22].scalar == 100 && packet(3)[23].scalar == 100);
    visible = true;
    tick(1);
    assert(queries == 26 && effectCount[0] == 97 && effect->timer == 1);
    stageSignals = EndStage;
    tick();
    assert(!effect->beams && !(effect->taskFlags & TaskActive));
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
    visible = beams = false;
}

static void checkSplashes();

void checkSceneryParticles()
{
    auto savedView = firstViewMatrix, savedProjection = firstProjection;
    auto savedRoll = effectRoll;
    effectRoll = -1;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 15000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00004f;
    checkDust();
    checkStage17();
    checkSplashes();
    firstViewMatrix = savedView;
    firstProjection = savedProjection;
    effectRoll = savedRoll;
}

static int allocations()
{
    int n = 0;
    for (auto &entry : resourceEntries)
        n += entry.handle != nullptr;
    return n;
}

static void finishSplashes(int before)
{
    visible = false;
    stageSignals = EndStage;
    tick(1);
    tick();
    stageSignals = 0;
    assert(taskCount == 2 && allocations() == before);
}

static void checkStageLayers()
{
    auto stage = currentStage;
    currentStage = 5;
    stageLayerState.offset[0] = stageLayerState.offset[1] = 1;
    stageLayerState.phase[0] = stageLayerState.phase[1] = 3;
    resetStageLayers();
    assert(stageLayerState.preset == 29 && !stageLayerState.explicitPreset);
    assert(!stageLayerState.offset[0] && !stageLayerState.phase[1]);
    currentStage = 6;
    resetStageLayers();
    assert(stageLayerState.preset == 30);
    currentStage = 7;
    resetStageLayers();
    assert(stageLayerState.preset == 6);
    selectStageLayers(28);
    assert(stageLayerState.explicitPreset && stageLayerState.preset == 28);
    assert(!stageLayerState.offset[1] && !stageLayerState.phase[0]);
    currentStage = stage;
}

static void checkSplashes()
{
    auto flags = gameFlags;
    auto view = effectViewIndex;
    auto camera = primaryCamera;
    Camera local = {};
    primaryCamera = &local;
    gameFlags = 0;
    firstViewMatrix.rows[3].z = 23000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00003f;
    int before = allocations();
    createStage0Splash();
    auto *group = (Stage0Splash *)taskHead->next;
    assert(allocations() == before + 6);
    tick();
    assert(queries == 10 && !group->pools[0][0].delay);
    visible = true;
    for (int i = 0; i < 16; ++i)
        tick();
    assert(!effectCount[0] && group->pools[0][0].delay == 16);
    tick();
    assert(effectCount[0] == 34 && queries == 10);
    auto &first = group->pools[0][0];
    assert(first.life[0] == 59 && first.tile[0] == 2 && first.position[0].x < 900);
    assert(packet(0)[25].bits == 0x09101010 && packet(0)[26].scalar == 64.5f / 256);
    assert(packet(0)[22].scalar == -31 && packet(10)[22].scalar == -41.5f);
    for (int i = 0; i < 7; ++i)
        tick();
    assert(packet(0)[25].bits == 0x4e101010 && first.life[0] == 52);
    gameFlags = SplitScreen;
    tick(1);
    assert(first.life[0] == 52 && queries == 5 && effectCount[0] == 68 && effectViewIndex == 1);
    gameFlags = 0;
    finishSplashes(before);

    createStage1Splash();
    createStage3Splash();
    visible = true;
    for (int i = 0; i < 17; ++i)
        tick();
    assert(effectCount[0] == 20 && queries == 4);
    finishSplashes(before);

    createStage4Splash();
    auto *pool = (Stage4Splash *)taskHead->next;
    assert(allocations() == before + 3);
    local.eye.x = 2701;
    tick();
    assert(!effectCount[0] && !pool->pool[0].delay);
    local.eye.x = 2702;
    tick();
    auto &burst = pool->bursts[0];
    assert(effectCount[0] == 24 && burst.life == 239 && burst.surfaceLife[0] == -1);
    assert(burst.position[0].x == 11668 && burst.velocity[0].y == -20);
    assert(packet(0)[22].scalar == -50 && packet(0)[25].bits == 0x80202020);
    tick();
    assert(effectCount[0] == 48 && burst.surfaceLife[0] == 120 && burst.size[0] == 53);
    assert(packet(1)[25].bits == 0x78202020 && packet(1)[23].scalar == 3260);
    // The next vertical face retains the previous surface's Z coordinates.
    assert(packet(2)[24].scalar == -53);
    local.eye.x = 10314;
    tick();
    assert(!effectCount[0] && pool->pool[0].delay == 2);
    local.eye.x = 5000;
    local.eye.z = -7258;
    tick();
    local.eye.z = 5000;
    tick();
    assert(!effectCount[0] && burst.life == 238);
    visible = true;
    local.eye.z = 4999;
    for (auto &site : pool->bursts)
        site.life = 1;
    pool->pool[0].delay = pool->stream[0].delay = 16;
    tick();
    assert(!pool->pool[0].velocity[0].z && pool->pool[0].life[0] == 39);
    assert(pool->stream[0].life[0] == 59 && !burst.life);
    gameFlags = SplitScreen;
    resetEffectQueue();
    runTasks(0);
    assert(effectCount[0] == 28 && effectCount[1] == 24 && burst.life == 239);
    finishSplashes(before);
    gameFlags = flags;
    effectViewIndex = view;
    primaryCamera = camera;
    checkStageLayers();
}
