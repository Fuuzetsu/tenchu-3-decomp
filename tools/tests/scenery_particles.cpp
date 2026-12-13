#include "effect_render.h"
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
    firstViewMatrix = savedView;
    firstProjection = savedProjection;
    effectRoll = savedRoll;
}
