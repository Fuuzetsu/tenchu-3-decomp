#include "bleed.h"
#include "enemy_aura.h"
#include "effect_render.h"
#include "mission_event.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "settings.h"
#include "view.h"
#include "wind.h"
#include <cassert>

static Actor actor;
static JointPose joints[34];

static void step(unsigned count, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == count && !effectCount[1]);
}

static void cleanup()
{
    stageSignals = EndStage;
    step(0);
    step(0);
    assert(taskCount == 2);
    stageSignals = 0;
}

static void secondAura()
{
    Wind wind = {};
    stageWind = &wind;
    wind.velocity = {5, 0, 10, 0};
    actor.lighting.viewDetail[0] = 1;
    auto *aura = static_cast<SecondAura *>(createSecondAura(&actor.lighting, &actor.health));
    assert(aura->life == 40 && !aura->fading);
    step(64);
    auto *smoke = static_cast<AuraSmoke *>(taskHead->next);
    auto *bleed = static_cast<Bleed *>(smoke->next);
    assert(smoke->update == updateAuraSmoke && smoke->source == &aura->position[7] && smoke->life == 150);
    assert(bleed->update == updateBleed && bleed->joint == auraJoints[7]);
    assert(aura->bleedDelay == 30 && aura->smokeDelay == 200);
    for (int i = 0; i < 14; ++i) {
        assert(aura->position[i].x == auraJoints[i]);
        for (int j = 0; j < 8; ++j)
            assert(aura->heat[i].phase[j] == 1 && aura->heat[i].size[j] == 32);
    }
    auto *p = EFFECT_WORDS(0);
    assert(p[0].bits == 45 && p[1].bits == EFFECT_ADDRESS(drawCaptureQuad) && p[24].bits == 0x80ffffff);
    actor.health = 0;
    step(0, 1);
    actor.lighting.viewDetail[0] = 0;
    step(64, 1);
    actor.health = 80;
    joints[8].world.rows[3].x += 10;
    step(74);
    assert(aura->previous[0].x == 8 && aura->position[0].x == 18);
    assert(aura->heat[0].position[0].x == 19 && aura->heat[0].position[0].z == 202);
    assert(smoke->life == 149 && !smoke->alpha[0]);
    step(85);
    assert(smoke->life == 148 && smoke->alpha[0] == 30);
    assert(EFFECT_WORDS(0)[25].bits == 0x1e707070);
    cleanup();
    stageWind = nullptr;
}

static void auraBreath()
{
    auto *breath = static_cast<AuraBreath *>(createAuraBreath(&actor.lighting, &actor.health, 0xaa301e2d));
    assert(breath->color == 0x301e2d);
    step(0);
    assert(!breath->phase[0] && breath->cycle == 60);
    step(0);
    assert(breath->phase[0] == 1 && breath->delay[0] == 5);
    for (int i = 0; i < 6; ++i)
        step(0);
    assert(breath->phase[0] == 2 && !breath->alpha[0]);
    step(8);
    assert(breath->tile[0] == 3 && breath->timer[0] == 14);
    assert(EFFECT_WORDS(0)[25].bits == 0xc82d1e30 && EFFECT_WORDS(0)[27].scalar == 160.5f/256);
    actor.lighting.modelId = 18;
    missionFlags = 1;
    eventCut = 6;
    step(0, 1);
    eventCut = 7;
    step(8, 1);
    actor.health = 0;
    step(0, 1);
    actor.health = 80;
    missionFlags = eventCut = 0;
    actor.lighting.modelId = 0;
    for (int i = 14; i > 0; --i) {
        step(i > 1 ? 8 : 0);
        assert(breath->alpha[0] == (i > 5 ? 200 : 40*i));
    }
    step(0);
    assert(breath->phase[0] == 3);
    cleanup();
}

void checkAuras()
{
    assert(taskCount == 2);
    regionalEffectMode = missionFlags = stageSignals = gameFlags = 0;
    actor.lighting.joints = joints;
    actor.lighting.jointCount = 34;
    actor.lighting.submittedFrame = renderFrame;
    actor.health = 80;
    for (int i = 0; i < 34; ++i) {
        joints[i].world = identity;
        joints[i].world.rows[3] = {float(i), 0, 200, 1};
    }
    secondAura();
    auraBreath();
}
