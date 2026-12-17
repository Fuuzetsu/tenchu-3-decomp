#include "effect_playback.h"
#include "effect_render.h"
#include "gun_effect.h"
#include "attachment.h"
#include "guard_cancel.h"
#include "charge.h"
#include "blow_effect.h"
#include "item_light.h"
#include "block_pool.h"
#include "lighting.h"
#include "mc_gun.h"
#include "model_motion.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>

void setTestSessionHost(bool value);
extern float roll;
extern int online, effectRoll;
extern bool smokePass;
extern unsigned smokeStatePairs;

static Actor actor;
static JointPose joints[34];

static void tick(int mode = 0)
{
    resetEffectQueue();
    runTasks(mode);
}

static void finish()
{
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
    clearRecordedEffects();
}

static const EffectWord *packet(unsigned view, unsigned index)
{
    assert(index < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
}

static void checkItemImpact()
{
    Vec4 hit = {10, -20, 200, 1};
    clearDynamicLights();
    gameFlags = SplitScreen;
    createItemLight(&hit);
    assert(taskCount == 6 && shortEffectCount == 1 && shortEffects[0].type == 6);
    assert(shortEffects[0].value[1] == -20 && shortEffects[0].value[2] == 200);
    auto *chips = static_cast<ItemFragments *>(taskHead->next);
    auto *sparks = static_cast<ItemSparks *>(chips->next);
    auto *smoke = static_cast<ItemSmoke *>(sparks->next);
    auto *flash = static_cast<ItemFlash *>(smoke->next);
    assert(chips->timer == 34 && sparks->timer == 17 && smoke->timer == 25 && flash->timer == 4);
    assert(chips->size == sizeof(ItemFragments) - 10 * sizeof(short));
    assert((chips->size + ResourceBlockSize - 1) / ResourceBlockSize == 3);
    assert(sizeof(ItemFragments) <= 3 * ResourceBlockSize);
    for (int i = 10; i < 20; ++i)
        assert(!chips->phase[i]);
    tick(1);
    assert(!flash->phase && !dynamicLightCount && effectCount[0] == 3);
    tick();
    assert(dynamicLightCount == 1 && lights[FirstDynamicLight].radius == 100);
    assert(flash->phase && flash->alpha == 200 && flash->radius == 16);
    assert(smoke->radius[4] == 20 && smoke->life[4] == 7);
    assert(chips->phase[9] && chips->life[9] == 14 && chips->point[9][1].z == 200);
    assert(sparks->life[19] == 7 && sparks->point[19][3].x == 10);
    for (unsigned view = 0; view < 2; ++view) {
        assert(effectCount[view] == 4);
        auto *bits = packet(view, 0);
        auto *lines = packet(view, 1);
        auto *puffs = packet(view, 2);
        auto *glow = packet(view, 3);
        assert(bits[1].bits == EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        assert(bits[101].bits == 10 && bits[24].bits == 0xf7605850 && bits[28].bits == 0xf7807880);
        assert(lines[181].bits == 20 && lines[24].bits == 0xffe890 && lines[28].bits == 0xf7ff8850);
        assert(puffs[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
        assert(puffs[142].bits == 5 && puffs[25].bits == 0x26606060);
        assert(puffs[26].scalar == 64.0f / 256 && puffs[2].scalar == 15400);
        assert(glow[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        assert(glow[2].scalar == 15000 && glow[20].scalar == 200);
        assert(glow[22].scalar == -16 && glow[25].bits == 0xc8908070);
    }
    chips->point[1][1].z += 200000;
    sparks->life[0] = 0;
    tick(1);
    assert(packet(0, 0)[93].bits == 9 && packet(1, 1)[173].bits == 19);
    assert(flash->timer == 3 && chips->timer == 33);
    clearDynamicLights();
    gameFlags = 0;
    chips->velocity[0].y = -2.1f;
    chips->velocity[0].x = 2;
    tick();
    assert(!dynamicLightCount && !effectCount[1] && !sparks->phase[0]);
    assert(chips->alpha[0] == 242 && std::fabs(chips->velocity[0].x - 1.8f) < 0.001f);
    assert(chips->point[0][1].x == 11.8f && chips->life[0] == 13);
    assert(flash->alpha == 150 && flash->radius == 14 && smoke->radius[4] == 21);
    for (int i = 2; i < 36; ++i) {
        tick();
        // The task manager unlinks inactive layers on the following pass.
        assert(taskCount == 2 + (i <= 4) + (i <= 17) + (i <= 25) + (i <= 34));
    }
    clearRecordedEffects();
    createItemLight(&hit);
    finish();
}

static unsigned layerSelections;

void selectPacketLayer(int layer, int enable)
{
    assert(layer == 6 && !enable);
    ++layerSelections;
}

static void checkGuardCancel()
{
    EquipmentAttachment item = {};
    item.trail[7][0] = {20, -10, 200, 1};
    item.trail[7][1] = {120, -10, 200, 1};
    gameFlags = SplitScreen;
    resetEffectQueue();
    clearDynamicLights();
    auto *guard = static_cast<GuardCancel *>(createGuardCancel(&item, &actor.lighting, 5, 0));
    assert(guard->center.x == 80 && guard->center.z == 200 && guard->priority == 23010);
    assert(longEffectCount == 1 && longEffects[0].type == 10 && !longEffects[0].option);
    assert(longEffects[0].value[3] == 5);
    assert(effectCount[0] == 1 && !effectCount[1] && packet(0, 0)[25].bits == 0x40808080);
    tick(1);
    assert(!effectCount[0] && !layerSelections);
    tick();
    assert(guard->timer == 29 && dynamicLightCount == 1 && layerSelections == 1);
    for (int view = 0; view < 2; ++view) {
        assert(effectCount[view] == 4);
        auto *flash = packet(view, 0);
        auto *sparks = packet(view, 1);
        auto *wave = packet(view, 3);
        assert(flash[3].bits == 8 && flash[25].bits == 0x1e808080);
        assert(flash[22].scalar == 100 && flash[26].scalar == 0.5f / 256);
        assert(sparks[341].bits == 40 && sparks[24].bits == 0xc8ff8850);
        assert(sparks[28].bits == 0xffe890 && sparks[2].scalar == 15200);
        assert(wave[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        assert(wave[25].bits == 0x781c1c1c && wave[22].scalar == 80);
    }
    guard->sparks.velocity[0].x = 1;
    tick(1);
    assert(guard->timer == 29 && dynamicLightCount == 1 && layerSelections == 2);
    gameFlags = 0;
    for (int i = 1; i < 30; ++i) {
        clearDynamicLights();
        tick();
        assert(dynamicLightCount == (i < 4) && !effectCount[1]);
        assert(effectCount[0] == (i < 15 ? 4 : 2));
        if (i == 1) {
            assert(guard->flash.alpha == 29 && guard->flash.angle == -0.03f);
            assert(guard->sparks.point[0][0].x == 80.98f && guard->sparks.point[0][1].x == 77.06f);
            assert(guard->waves.radius[1] == 17 && packet(0, 3)[22].scalar == 63);
        }
        if (i == 20)
            assert(packet(0, 1)[21].bits == 0);
    }
    tick();
    tick();
    assert(taskCount == 2 && !effectCount[0]);
    clearRecordedEffects();
    guard = static_cast<GuardCancel *>(createGuardCancel(nullptr, &actor.lighting, 5, 0));
    assert(guard->center.x == 10 && guard->center.y == 20 && guard->center.z == 200);
    finish();
}

template <> void drawCaptureMesh<TriangleFan, BlendOne>(int, unsigned) { assert(false); }

static void checkCharge()
{
    Actor second = {};
    Actor *saved = playerActors[1];
    playerActors[1] = &second;
    second.lighting.joints = joints;
    joints[4].world = identity;
    joints[4].world.rows[3] = {10, -20, 200, 1};
    actor.action = second.action = 57;
    gameFlags = SplitScreen;
    clearDynamicLights();
    auto *charge = static_cast<Charge *>(createCharge(0));
    assert(shortEffectCount == 1 && shortEffects[0].type == 8 && !shortEffects[0].option);
    assert(dynamicLightCount == 1 && lights[FirstDynamicLight].position.z == 0);
    assert(!charge->age && charge->remaining == 20 && !chargeReleased[0]);
    tick();
    assert(charge->center.z == 200 && charge->motes.distance[19] == 45);
    assert(charge->rings.radius == -3.2f && charge->rings.spin[0] == -1 && charge->rings.spin[7] == 1);
    assert(dynamicLightCount == 2 && lights[FirstDynamicLight + 1].position.z == 200);
    for (int view = 0; view < 2; ++view) {
        assert(effectCount[view] == 28);
        assert(packet(view, 0)[25].bits == 0x404080);
        auto *fan = packet(view, 20);
        assert(fan[1].bits == EFFECT_ADDRESS((drawCaptureMesh<TriangleFan, BlendOne>)));
        assert(fan[2].scalar == 15200 && fan[24].bits == 0xffc0c0c0 && fan[129].bits == 18);
        auto *next = packet(view, 21);
        assert(next[24].bits == 0xc0c0c0 && next[21].scalar != 0);
        for (int i = 0; i < 6; ++i)
            assert(next[21 + i].bits == fan[123 + i].bits);
    }
    assert(packet(0, 20)[25].scalar == packet(1, 20)[25].scalar);
    online = 0;
    tick(1);
    assert(charge->age == 1 && charge->motes.distance[0] == 45);
    assert(std::fabs(packet(1, 20)[25].scalar - packet(0, 20)[25].scalar - 320) < 0.001f);
    gameFlags = 0;
    online = 1;
    auto *other = static_cast<Charge *>(createCharge(1));
    assert(shortEffects[1].type == 8 && shortEffects[1].option == 1);
    releaseCharge(1);
    tick();
    assert(other->remaining == 19 && charge->remaining == 20 && charge->motes.distance[0] == 43);
    actor.action = 3;
    tick();
    assert(other->motes.distance[19] == 3 && !leftChargeAction(nullptr));
    assert(chargeReleased[0] && charge->remaining == 20 && charge->motes.distance[0] == 41);
    for (int i = 1; i <= 20; ++i) {
        clearDynamicLights();
        tick();
        assert(charge->remaining == 20 - i && charge->motes.distance[0] == 3);
        assert(dynamicLightCount == (i < 10) + (i < 8));
    }
    tick();
    tick();
    assert(taskCount == 2);
    actor.action = 57;
    charge = static_cast<Charge *>(createCharge(0));
    assert(!chargeReleased[0]);
    charge->age = 299;
    tick();
    assert(charge->age == 300 && charge->remaining == 20);
    tick();
    tick();
    assert(taskCount == 2 && !effectCount[0]);
    clearDynamicLights();
    clearRecordedEffects();
    actor.action = 0;
    playerActors[1] = saved;
}

static void checkBlow()
{
    extern unsigned unitDraws;
    Vec4 hit = {10, -20, 200, 1};
    gameFlags = SplitScreen;
    auto *blow = static_cast<BlowEffect *>(createBlowEffect(&hit, &actor.lighting));
    auto *sphere = blow->sphere;
    assert(taskCount == 4 && shortEffectCount == 1 && shortEffects[0].type == 4);
    assert(shortEffects[0].option == 0 && shortEffects[0].value[2] == 200);
    assert(sphere && sphere->radius == 30 && sphere->alpha == 32 && blow->timer == 60);
    resetEffectQueue();
    drawBlowEffect(blow);
    assert(!effectCount[0] && !effectCount[1]);
    updateBlowEffect(blow);
    assert(sphere->radius == 50 && sphere->alpha == 10 && blow->timer == 59);
    assert(blow->chips.life[19] == 45 && blow->chips.velocity[19].z == -15);
    assert(blow->streaks.phase[9] == 1 && blow->streaks.timer[9] == 5);
    assert(blow->streaks.points[9][0].x == -6 && blow->streaks.points[9][0].y == 60);
    for (unsigned view = 0; view < 2; ++view) {
        assert(effectCount[view] == 21);
        auto *chip = packet(view, 0);
        assert(chip[1].bits == EFFECT_ADDRESS((drawSolidFace<TriangleList, BlendOne>)));
        assert(chip[23].scalar == 201.5f && chip[24].bits == 0xff808080);
        assert(chip[28].bits == 0xff404040 && packet(view, 20)[22].bits == 0);
    }
    blow->chips.rotation[1].y = 1;
    unsigned before = unitDraws;
    resetEffectQueue();
    drawBlowEffect(blow);
    assert(unitDraws - before == 2 * 20 * 3 * 3 && blow->timer == 59);
    assert(packet(0, 1)[23].scalar == packet(0, 0)[23].scalar);
    gameFlags = 0;
    for (int i = 1; i <= 7; ++i) {
        resetEffectQueue();
        updateBlowEffect(blow);
        if (i == 1) {
            assert(blow->chips.life[0] == 44 && blow->chips.alpha[0] == 180);
            assert(blow->chips.position[0].z == 185.45f && blow->chips.position[0].w == 0);
        }
        if (i == 5)
            assert(!blow->sphere && sphere->stop && sphere->radius == 150);
    }
    assert(!effectCount[1] && blow->streaks.timer[9] == 4 && blow->streaks.alpha[9] == 50);
    auto *streaks = packet(0, 20);
    assert(streaks[262].bits == 10 && streaks[25].bits == 0x32505050);
    assert(streaks[26].scalar == 48.5f / 256 && streaks[27].scalar == 64.5f / 256);
    for (int i = 8; i < 62; ++i)
        tick();
    assert(taskCount == 2 && !effectCount[0]);
    clearRecordedEffects();
    createBlowEffect(&hit, &actor.lighting);
    finish();
}

static void checkImpact()
{
    Vec4 hit = {10, -20, 200, 1};
    clearDynamicLights();
    gameFlags = SplitScreen;
    createGunHit(&hit);
    assert(taskCount == 5 && shortEffectCount == 1 && shortEffects[0].type == 82);
    assert(shortEffects[0].value[1] == -20 && shortEffects[0].value[2] == 200);
    auto *flash = static_cast<GunHitFlash *>(taskHead->next);
    auto *sparks = static_cast<GunHitSparks *>(flash->next);
    auto *smoke = static_cast<GunHitSmoke *>(sparks->next);
    assert(flash->timer == 30 && sparks->timer == 12 && smoke->timer == 45);
    tick();
    assert(dynamicLightCount == 1 && lights[FirstDynamicLight].radius == 100);
    assert(sparks->point[19][3].z == 200 && sparks->alpha[19] == 247);
    assert(flash->radius[9] == 20 && flash->life[9] == 10);
    assert(smoke->radius[4] == 30 && smoke->life[4] == 15);
    for (unsigned view = 0; view < 2; ++view) {
        assert(effectCount[view] == 3);
        auto *glow = packet(view, 0);
        auto *lines = packet(view, 1);
        auto *puffs = packet(view, 2);
        assert(glow[1].bits == EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        assert(glow[262].bits == 10 && glow[25].bits == 0x8c606060);
        assert(glow[22].scalar == -20 && glow[29].scalar == 20);
        assert(glow[26].scalar == 65.0f / 256 && glow[27].scalar == 96.5f / 256);
        assert(lines[1].bits == EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        assert(lines[181].bits == 20 && lines[24].bits == 0xffe890 && lines[28].bits == 0xf7ff8850);
        assert(puffs[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
        assert(puffs[142].bits == 5 && puffs[25].bits == 0x50101010);
        assert(puffs[27].scalar == 32.5f / 256);
    }
    clearDynamicLights();
    flash->life[0] = 0;
    flash->position[0].z += 1000;
    tick(1);
    for (unsigned view = 0; view < 2; ++view) {
        auto *glow = packet(view, 0);
        assert(glow[238].bits == 9 && glow[2].scalar == 15300);
    }
    flash->position[0].z += 200000;
    tick(1);
    assert(effectCount[0] == 2 && effectCount[1] == 2 && flash->timer == 29);
    gameFlags = 0;
    sparks->velocity[0].x = 3;
    tick();
    assert(!flash->phase[0] && flash->radius[1] == 19 && flash->alpha[1] == 130);
    assert(smoke->radius[0] == 31 && smoke->alpha[0] == 76 && !effectCount[1]);
    assert(sparks->point[0][3].x == 13 && sparks->alpha[0] == 231);
    tick();
    assert(flash->phase[0] && flash->radius[0] == 19 && flash->position[0].z == hit.z);
    assert(sparks->point[0][2].x == 13 && sparks->point[0][3].x == 16);
    assert(!dynamicLightCount);
    for (int i = 3; i < 47; ++i)
        tick();
    assert(taskCount == 2 && !effectCount[0]);
    clearRecordedEffects();
}

static void checkLayers()
{
    Vec4 direction = {0, 0, 12, 0};
    actor.lighting.modelId = 22;
    endGunTrails();
    createGunFire(&actor.lighting, &direction);
    assert(!stopGunTrails && taskCount == 7 && shortEffectCount == 1);
    assert(shortEffects[0].type == 80 && shortEffects[0].option == 0 && shortEffects[0].value[2] == 12);
    auto *sparks = static_cast<GunSparks *>(taskHead->next);
    auto *smokeTrail = static_cast<GunSmokeTrail *>(sparks->next);
    auto *fireTrail = static_cast<GunFireTrail *>(smokeTrail->next);
    auto *flash = static_cast<GunFlash *>(fireTrail->next);
    auto *smoke = static_cast<GunSmoke *>(flash->next);
    assert(sparks->timer == 5 && fireTrail->timer == 15 && smoke->timer == 110);
    assert(std::fabs(flash->origin.x + 34.5537f) < 0.00001f);
    gameFlags = SplitScreen;
    tick();
    assert(sparks->phase && sparks->position[0].z == sparks->anchor[0].z + 5);
    assert(!smokeTrail->phase[0] && !smoke->phase[0] && flash->life[9] == 5);
    for (unsigned view = 0; view < 2; ++view) {
        assert(effectCount[view] == 16);
        assert(packet(view, 0)[1].bits == EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        assert(packet(view, 0)[101].bits == 10);
        assert(packet(view, 1)[25].bits == 0x5f606060);
        assert(packet(view, 6)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        assert(packet(view, 10)[25].bits == 0x5f605050);
        assert(packet(view, 11)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    }
    tick(1);
    assert(effectCount[1] == 16 && sparks->timer == 4);
    gameFlags = 0;
    tick();
    assert(flash->radius[0] == 24.5f && fireTrail->radius[0] == 20.5f);
    assert(flash->alpha[0] == 94 && flash->life[0] == 4);
    for (int i = 2; i < 7; ++i)
        tick();
    assert(smokeTrail->alpha[19] == 20 && smokeTrail->life[19] == 20);
    assert(packet(0, 0)[25].bits == 0x0a606060);
    float initial = smokeTrail->origin.z;
    tick();
    assert(smokeTrail->origin.z == initial + 20);
    for (int i = 8; i < 11; ++i)
        tick();
    assert(smoke->timer == 99 && smoke->life[0] == 30 && smokeStatePairs == 1);
    auto *batch = packet(0, effectCount[0] - 1);
    assert(batch[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
    assert(batch[25].bits == 0x1e0a0a0a && batch[22 + 24 * 10].bits == 10);
    smoke->life[0] = 0;
    tick(1);
    assert(packet(0, effectCount[0] - 1)[22 + 24 * 9].bits == 9);
    for (int i = 11; i < 112; ++i)
        tick();
    assert(taskCount == 2 && !effectCount[0]);
    clearRecordedEffects();

    actor.lighting.modelId = 0;
    zeroVector(&direction);
    createGunFire(&actor.lighting, &direction);
    sparks = static_cast<GunSparks *>(taskHead->next);
    smokeTrail = static_cast<GunSmokeTrail *>(sparks->next);
    fireTrail = static_cast<GunFireTrail *>(smokeTrail->next);
    assert(std::fabs(sparks->velocity[0].x + 17.96358f) < 0.00001f);
    endGunTrails();
    tick();
    assert(fireTrail->timer == 10 && smokeTrail->timer == 25);
    finish();
}

static void checkTiming(unsigned timing, const int (&frames)[5], int last)
{
    gameFlags = timing;
    auto *sequence = static_cast<NakSpark *>(createNakSpark(&actor.lighting));
    assert(shortEffectCount == 1 && shortEffects[0].type == 81);
    int emitted = 0;
    for (int i = 0; i <= last; ++i) {
        assert(sequence->frame == i);
        tick();
        if (emitted < 5 && i == frames[emitted]) {
            ++emitted;
            assert(shortEffects[emitted].type == 80);
        }
        assert(shortEffectCount == emitted + 1);
    }
    tick();
    assert(emitted == 5 && !(sequence->taskFlags & TaskActive));
    finish();
}

static void checkJointEffectLayers()
{
    Vec4 direction = {3, 4, 0, 0};
    createJointMcGunEffect(&actor.lighting, 5, &direction, 2);
    assert(longEffectCount == 1 && !shortEffectCount && longEffects[0].type == 63);
    const short *record = longEffects[0].value;
    assert(record[0] == 34 && record[1] == 52 && record[2] == 200);
    assert(record[3] == 6 && record[4] == 8 && !record[5] && !longEffects[0].option);
    auto *gas = static_cast<McGas *>(taskHead->next);
    auto *smoke = static_cast<McSmoke *>(gas->next);
    auto *flash = static_cast<McFlash *>(smoke->next);
    auto *sparks = static_cast<McSparks *>(flash->next);
    auto *effect = static_cast<McGun *>(sparks->next);
    assert(taskCount == 7 && gas->timer == 120 && smoke->timer == 60);
    assert(effect->origin.x == 34 && effect->position.x == 40 && effect->position.y == 60);
    gameFlags = SplitScreen;
    tick();
    assert(effect->position.x == 46 && effect->trail.delay[9] == 18);
    assert(smoke->life[5] == 30 && gas->life[6] == 60 && gas->life[7] == 60 && gas->alpha[7] == 30);
    assert(flash->radius[3] == 7.5f && sparks->alpha[9] == 100);
    for (unsigned view = 0; view < 2; ++view) {
        assert(effectCount[view] == 18);
        assert(packet(view, 0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        assert(packet(view, 5)[25].bits == 0x1e101010);
        assert(packet(view, 6)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        assert(packet(view, 12)[25].bits == 0x64ff9000);
        assert(packet(view, 16)[101].bits == 10 && !packet(view, 17)[21].bits);
    }
    tick(1);
    assert(effect->timer == 29 && effectCount[0] == 18 && effectCount[1] == 18);
    gameFlags = 0;
    tick();
    assert(effect->trail.phase[0] == 2 && effect->trail.position[0].x == 52);
    assert(effect->trail.delay[1] == 1 && gas->life[7] == 59 && !effectCount[1]);
    assert(packet(0, 17)[29].bits == 1 && packet(0, 17)[24].bits == 0x64ff9000);
    tick();
    assert(effect->trail.alpha[0] == 90 && effect->trail.previous[0].x == 52);
    assert(std::fabs(effect->trail.position[0].x - 53.2f) < 0.00001f);
    for (int i = 3; i < 20; ++i)
        tick();
    assert(!effect->trail.alpha[0] && effect->trail.alpha[9] == 100);
    assert(!flash->alpha[0] && taskCount == 6);
    for (int i = 20; i < 122; ++i)
        tick();
    assert(taskCount == 2 && !effectCount[0]);
    clearRecordedEffects();
    setTestSessionHost(false);
    createJointMcGunEffect(&actor.lighting, 5, &direction, 2);
    assert(!longEffectCount && taskCount == 7);
    finish();
}

void checkGunEffect()
{
    auto view = firstViewMatrix, projection = firstProjection;
    auto view2 = secondViewMatrix, projection2 = secondProjection;
    auto *player = playerActors[0];
    auto savedRoll = roll;
    int savedEffectRoll = effectRoll, savedOnline = online;
    playerActors[0] = &actor;
    actor.lighting.joints = joints;
    actor.lighting.jointCount = 34;
    joints[5].world = identity;
    joints[5].world.rows[3] = {10, 20, 200, 1};
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 15000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00004f;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    roll = 0.5f;
    online = 1;
    effectRoll = -1;
    setTestSessionHost(true);
    clearRecordedEffects();
    smokePass = true;
    checkImpact();
    checkItemImpact();
    checkBlow();
    checkGuardCancel();
    checkCharge();
    checkLayers();
    checkTiming(Timing50Hz, {62, 73, 84, 95, 114}, 115);
    checkTiming(0, {75, 88, 101, 114, 137}, 137);
    checkJointEffectLayers();
    smokePass = false;
    setTestSessionHost(false);
    playerActors[0] = player;
    firstViewMatrix = view;
    firstProjection = projection;
    secondViewMatrix = view2;
    secondProjection = projection2;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
    online = savedOnline;
}
