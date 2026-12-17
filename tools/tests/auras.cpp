#include "seals.h"
#include "stage_resources.h"
#include "sphere_glow.h"
#include "cut_actions.h"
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
static void headAura();
static void fixedSphere();
static void sealSitesTest();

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
    headAura();
    fixedSphere();
    sealSitesTest();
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

void setTestPositionActive(bool value);

static void headAura()
{
    Camera front = {}, back = {};
    auto *savedPrimary = primaryCamera, *savedSecondary = secondaryCamera;
    primaryCamera = &front;
    secondaryCamera = &back;
    front.eye = {11, 0, 0, 1};
    back.eye = {11, 0, 400, 1};
    setTestPositionActive(true);
    auto *model = &actor.lighting;
    model->viewDetail[0] = 1;
    model->viewDetail[1] = 3;
    gameFlags = SplitScreen;
    auto *head = static_cast<HeadEffect *>(createHeadEffect(model, &actor.health));
    auto *sphere = head->layers.sphere;
    assert(sphere && taskHead->next == sphere && sphere->source == &head->center);
    assert(sphere->radius == 40 && sphere->alpha == 32 && sphere->color == 0x130b06);
    assert(head->size == sizeof(HeadOrigin) + sizeof(HeadLayers) && head->life == 40);
    // Two groups of 8 + 2 sprites go to the first view. The sphere
    // queues four layers in each view, stepping toward that camera.
    auraTick(24, 4);
    for (int view = 0; view < 2; ++view) {
        for (int i = 0; i < 4; ++i) {
            auto *p = packet(view, i);
            assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            assert(p[2].scalar == 200 + i * (view ? 10 : -10));
            assert(p[25].bits == 0x20060b13 && p[26].scalar == 224.5f / 256);
            assert(p[22].scalar == -(i ? sphere->extent[i-1] : 40));
            assert(p[23].scalar == (i ? sphere->extent[i-1] : -40));
        }
    }
    assert(head->layers.glow.timer[0] == 20 && head->layers.mist.timer[0] == 20);
    head->layers.mist.timer[0] = 21;
    joints[11].world.rows[3].x += 6;
    auraTick(24, 4);
    assert(head->center.x == 17 && head->previous.x == 11 && sphere->center.x == 11);
    assert(head->layers.glow.position[0].x == 11 && head->layers.mist.position[0].x == 17);
    assert(packet(0, 4)[25].bits == 0x061e3232 && packet(0, 14)[25].bits == 0x022e262e);
    gameFlags = 0;
    actor.health = 0;
    auraTick(4, 0);
    assert(sphere->center.x == 17);
    front.target = {3017, 0, 200, 1};
    auraTick(4, 0, 1);
    ++front.target.x;
    auraTick(0, 0, 1);
    gameFlags = SplitScreen;
    auraTick(4, 4, 1);
    setTestPositionActive(false);
    auraTick(0, 0, 1);
    actor.health = 80;
    gameFlags = 0;
    head->fading = 1;
    for (int life = 39; life >= 0; --life) {
        resetEffectQueue();
        runTasks(0);
        assert(head->life == life && effectCount[0] <= 16 && !effectCount[1]);
    }
    auraTick(0, 0);
    assert(sphere->stop);
    auraTick(0, 0);
    auraTick(0, 0);
    assert(taskCount == 2);
    primaryCamera = savedPrimary;
    secondaryCamera = savedSecondary;
}

extern float roll;
extern int effectRoll;

static void fixedSphere()
{
    auto *savedPrimary = primaryCamera;
    Camera camera = {};
    primaryCamera = &camera;
    camera.eye = {0, 0, 0, 1};
    camera.target = {0, 0, 200, 1};
    short savedStage = currentStage, savedCut = eventCut;
    float savedRoll = roll;
    int savedEffectRoll = effectRoll;
    roll = 0.5f;
    effectRoll = -1;
    setTestPositionActive(true);
    Vec4 center = {0, 0, 200, 1};
    FixedSphere *fixed = createFixedSphere(&center, 40, 0x20130b06, 60);
    center.x = 4000;
    auraTick(4, 0);
    assert(!fixed->center.x && fixed->slice[2].z == 170);
    assert(packet(0, 0)[25].bits == 0x20060b13);
    fixed->radius = 80;
    auraTick(4, 0);
    assert(fixed->extent[2] == 80 * 0.661f && fixed->slice[2].z == 140);
    fixed->stop = 1;
    auraTick(0, 0);
    auraTick(0, 0);
    setTestPositionActive(false);

    assert(!createWindCocoon());
    missionFlags = SceneRunning;
    currentStage = 6;
    startCutSphere();
    assert(cutSphere->center.x == 420 && cutSphere->center.z == -74);
    assert(cutSphere->alpha == 64 && cutSphere->radius == 336 && cutSphere->variant == 60);
    assert(createPulse());
    auraTick(0, 0);
    for (int frame = 1; frame <= 41; ++frame) {
        auraTick(0, 0);
        assert(cutSphere->alpha == 48 + (frame <= 20 ? frame : 41 - frame));
    }
    for (int delay = 0; delay < 11; ++delay) {
        auraTick(0, 0);
        assert(cutSphere->alpha == 48);
    }
    auraTick(0, 0);
    assert(cutSphere->alpha == 49);
    cleanup();
    cutSphere = nullptr;

    currentStage = 30;
    startCutSphere();
    assert(cutSphere->center.x == 1500 && cutSphere->center.y == -1548);
    assert(createWindCocoon() && cutSphere->alpha == 44);
    for (int i = 1; i <= 71; ++i) {
        auraTick(0, 0);
        assert(cutSphere->alpha == 44 + (i <= 70 ? i : 70));
    }
    ++eventCut;
    auraTick(0, 0);
    assert(cutSphere->alpha == 64);
    auraTick(0, 0);
    assert(createDischarge() && cutSphere->color == 0x800000);
    for (int frame = 0; frame < 300; ++frame) {
        auraTick(4, 0);
        for (int arc = 0; arc < 4; ++arc) {
            auto *p = packet(0, arc);
            assert(p[0].bits == 191 && p[1].bits == EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
            assert(p[3].bits == 2 && p[190].bits == 7);
            assert(p[25].bits == 0xa06e80b2 && p[37 + 6 * 24].bits == 0x146e80b2);
            if (frame < 2)
                assert(p[27].scalar == (frame ? 128.5f : 160.5f) / 256);
        }
    }
    auraTick(0, 0);
    auraTick(0, 0);
    assert(taskCount == 3);
    cleanup();
    cutSphere = nullptr;

    assert(createEyeFlare(&center));
    for (int frame = 1; frame <= 80; ++frame) {
        auraTick(3, 0);
        unsigned alpha = packet(0, 0)[25].bits >> 24;
        if (frame == 1)
            assert(alpha == 2);
        if (frame == 51)
            assert(alpha == 130);
        if (frame == 80)
            assert(alpha == 2);
    }
    missionFlags = 0;
    auraTick(0, 0);
    auraTick(0, 0);
    assert(taskCount == 2);
    primaryCamera = savedPrimary;
    currentStage = savedStage;
    eventCut = savedCut;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
}

static void sealSitesTest()
{
    auto *savedCamera = primaryCamera;
    auto savedView = firstViewMatrix, savedProjection = firstProjection;
    auto savedLayout = stageLayout;
    float savedRoll = roll;
    int savedRandom = effectRoll;
    Camera camera = {};
    primaryCamera = &camera;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 15000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00005f;
    roll = 0.5f;
    effectRoll = -1;
    stageLayout = 0;
    assert(!startSeals());
    stageLayout = 2;
    assert(!startSeals());
    stageLayout = 1;
    auto *seals = startSeals();
    assert(taskCount == 8 && seals->glow[4]->radius == 80 && seals->glow[4]->center.x == 3140);
    auraTick(0, 0);
    camera.target = sealSites[0];
    camera.target.z += 3000;
    auraTick(12, 0);
    auto &smoke = seals->smoke[0];
    auto &lights = seals->lights[0];
    assert(smoke.life[5] == 10 && lights.phase && !seals->lights[1].phase);
    assert(lights.distance[5] == 20 && lights.frame[5] == 5);
    assert(packet(0, 6)[25].bits == 0x45780f00 && !packet(0, 6)[18].scalar);
    auraTick(12, 0);
    assert(smoke.life[5] == 9 && smoke.tile[5] == 3 && lights.distance[5] == 50);
    assert(lights.position[0].y == sealSites[0].y - 20 && lights.speed[0] == 0.01f);
    assert(packet(0, 0)[25].bits == 0x02780f00 && packet(0, 0)[26].scalar == 96.5f / 256);
    assert(packet(0, 6)[25].bits == 0x46780f00 && packet(0, 6)[27].scalar == 128.5f / 256);
    camera.target.z += 1;
    auraTick(0, 0);
    assert(smoke.life[5] == 9 && lights.frame[5] == 6);
    camera.target.z -= 1;
    auraTick(12, 0, 1);
    assert(smoke.life[5] == 9 && lights.frame[5] == 6);
    lights.height[1] = 1;
    lights.height[2] = -51;
    lights.distance[1] = 121;
    lights.frame[1] = 9;
    auraTick(12, 0);
    assert(smoke.life[5] == 8 && lights.frame[5] == 7);
    assert(!lights.height[1] && lights.height[2] == -50 && lights.distance[1] == 120 && !lights.frame[1]);
    stageSignals = EndStage;
    auraTick(0, 0);
    for (auto *glow : seals->glow)
        assert(glow->stop);
    auraTick(0, 0);
    assert(taskCount == 2);
    stageSignals = 0;
    primaryCamera = savedCamera;
    firstViewMatrix = savedView;
    firstProjection = savedProjection;
    stageLayout = savedLayout;
    roll = savedRoll;
    effectRoll = savedRandom;
}
