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

static void primaryAura();
static void skullAura();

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
    primaryAura();
    skullAura();
}

static void auraTick(unsigned first, unsigned second, int alternate = 0)
{
    resetEffectQueue();
    clearDynamicLights();
    runTasks(alternate);
    assert(effectCount[0] == first && effectCount[1] == second);
}

static EffectWord *packet(int view, int index)
{
    assert(index >= 0 && unsigned(index) < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
}

static void primaryAura()
{
    auto *model = &actor.lighting;
    model->viewDetail[0] = 1;
    model->viewDetail[1] = 3;
    model->position = {0, 0, 200, 1};
    gameFlags = SplitScreen;
    auto *aura = static_cast<Aura *>(createAura(model, &actor.health, 0xab301e2d));
    assert(aura->color == 0x301e2d && aura->life == 40);
    // Per view there are two layers on each of fourteen joints, one arc
    // list, 21 glows along those arcs and three bursts of eight lines.
    auraTick(249, 81);
    assert(dynamicLightCount == 1 && lights[48].radius == 200);
    assert(lights[48].color.x == 45.0f/25 && lights[48].color.z == 48.0f/25);
    for (int view = 0; view < 2; ++view) {
        int index = view ? 56 : 224;
        auto *arcs = packet(view, index);
        assert(arcs[1].bits == EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        assert(arcs[0].bits == 190 && arcs[189].bits == 21);
        assert(arcs[24].bits == 0xc82d1e30 && arcs[76].bits == 0x002d1e30);
        assert(packet(view, index+1)[25].bits == 0x082d1e30);
        auto *burst = packet(view, index+22);
        assert(burst[0].bits == 86 && burst[85].bits == 8);
    }
    float x = aura->glow[0].position[0].x;
    joints[8].world.rows[3].x += 12;
    auraTick(249, 81);
    assert(aura->glow[0].position[0].x == x + 12);
    assert(packet(0, 0)[25].bits == 0x06020202 && packet(0, 8)[25].bits == 0x022d1e30);
    model->viewDetail[0] = 2;
    auraTick(137, 81);
    auraTick(137, 81);
    auraTick(116, 60);
    auraTick(116, 60);
    assert(!aura->arcs.phase[0] && aura->arcs.delay[0] == 29);
    assert(aura->mist[0].timer[0] == 15 && aura->mist[0].alpha[0] == 30);
    joints[8].world.rows[3].x += 3;
    auraTick(116, 60);
    assert(aura->glow[0].position[0].x == x + 12 && aura->mist[0].alpha[0] == 36);
    model->modelId = 18;
    missionFlags = 1;
    eventCut = 6;
    auraTick(0, 0, 1);
    eventCut = 7;
    auraTick(116, 60, 1);
    assert(!dynamicLightCount && packet(0, 0)[25].bits == 0x12101010);
    model->modelId = 0;
    missionFlags = eventCut = 0;
    actor.health = 0;
    auraTick(0, 0, 1);
    assert(dynamicLightCount == 1);
    actor.health = 80;
    for (int t = 7; t <= 10; ++t)
        auraTick(116, 60);
    auraTick(113, 57);
    assert(aura->mist[0].alpha[0] == 60 && aura->mist[0].timer[0] == 9);
    auraTick(113, 57);
    assert(aura->mist[0].alpha[0] == 54 && aura->glow[0].alpha[0] == 18);
    cleanup();
    gameFlags = 0;

    void (*presets[])(ModelLighting *, float *) = {createPurpleAura, createGreenAura, createBlueAura};
    unsigned colors[] = {0x301e2d, 0x30500a, 0x28283c};
    for (int i = 0; i < 3; ++i) {
        presets[i](model, &actor.health);
        auto *breath = static_cast<AuraBreath *>(taskHead->next);
        aura = static_cast<Aura *>(breath->next);
        assert(breath->color == colors[i] && aura->color == colors[i]);
        cleanup();
    }
}

static void skullAura()
{
    auto *model = &actor.lighting;
    model->viewDetail[0] = 1;
    model->viewDetail[1] = 3;
    gameFlags = SplitScreen;
    auto *aura = static_cast<SkullAura *>(createSkullAura(model, &actor.health));
    assert(aura && aura->group == 3 && !aura->ready);
    auraTick(0, 0, 1);
    auraTick(0, 0);
    assert(aura->ready);
    for (int joint = 0; joint < 11; ++joint) {
        assert(aura->center[joint].x == skullJoints[joint] && aura->center[joint].y == -5);
        for (int i = 0; i < 4; ++i) {
            assert(aura->life[joint][i] == 16 && aura->size[joint][i] == 23);
            assert(aura->position[joint][i].z == 200 && aura->velocity[joint][i].y == -4.5f);
        }
    }
    auraTick(44, 11, 1);
    auto *p = packet(0, 0);
    assert(p[1].bits == EFFECT_ADDRESS(drawCaptureQuad));
    assert(p[21].scalar == -23 && !p[22].scalar && p[24].bits == 0x80ffffff);
    assert(!p[27].scalar && p[28].scalar == -23 && p[34].scalar == 23 && p[39].scalar == 23);
    model->viewDetail[0] = 2;
    joints[20].world.rows[3].x = 30;
    auraTick(22, 11);
    assert(aura->life[0][0] == 15 && aura->position[0][0].x == 20);
    assert(aura->position[0][0].y == -9.45f);
    for (int cycle = 0; cycle < 3; ++cycle) {
        for (int life = 23; life >= 15; --life) {
            auraTick(22, 11);
            assert(aura->life[0][0] == life && aura->position[0][0].x == 30);
        }
    }
    actor.health = 0;
    auraTick(0, 0);
    assert(aura->life[0][0] == 15);
    ++model->submittedFrame;
    actor.health = 80;
    auraTick(0, 0);
    model->viewDetail[0] = 0;
    auraTick(44, 11);
    assert(aura->life[0][0] == 23);
    model->submittedFrame = renderFrame;
    aura->stop = 1;
    auraTick(0, 0);
    auraTick(0, 0);
    assert(taskCount == 2);
    gameFlags = 0;
}
