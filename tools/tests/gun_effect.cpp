#include "effect_playback.h"
#include "effect_render.h"
#include "gun_effect.h"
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
static bool jointEffect;

void createMcGunEffect(Vec4 *position, Vec4 *direction, int option)
{
    assert(position->x == 34 && position->y == 52 && position->z == 200);
    assert(direction->x == 6 && direction->y == 8 && option == 2);
    jointEffect = true;
}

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
    checkLayers();
    checkTiming(Timing50Hz, {62, 73, 84, 95, 114}, 115);
    checkTiming(0, {75, 88, 101, 114, 137}, 137);
    Vec4 direction = {3, 4, 0, 0};
    createJointMcGunEffect(&actor.lighting, 5, &direction, 2);
    assert(jointEffect);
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
