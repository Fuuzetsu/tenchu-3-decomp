#include <initializer_list>
#include "effect_render.h"
#include "model_motion.h"
#include "ofuda.h"
#include "recorded_frame.h"
#include "screen.h"
#include "spout.h"
#include "vanish.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll;
extern float roll;
void setTestSessionHost(bool value);

static_assert(sizeof(VanishEmbers) == 0xac);
static_assert(sizeof(JointCloud) == 0x158);

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void stop()
{
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

static const EffectWord *packet(unsigned view, unsigned i)
{
    assert(i < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[i];
}

static void checkEmbers(ModelLighting *model)
{
    for (int id : {41, 55, 56, 57, 44}) {
        model->modelId = id;
        auto *effect = static_cast<Vanish *>(createVanish(model));
        assert(effect->count == (id == 44 ? 16 : 1));
        for (int i = 0; i < effect->count; ++i) {
            assert(effect->remaining[i] == vanishDuration[i]);
            assert(effect->center[i].x == vanishJoints[i]);
        }
        stop();
    }

    model->modelId = 41;
    auto *effect = static_cast<Vanish *>(createVanish(model));
    auto &embers = effect->embers[0];
    auto &smoke = effect->smoke[0];
    tick();
    assert(effect->life == 199 && effect->remaining[0] == 179);
    assert(embers.life[0] == 30 && embers.phase[0] == 1 && embers.radius[0] == 7.5f);
    assert(embers.timer[4] == 1 && embers.alpha[4] == 30 && embers.position[4].z == 0);
    assert(effectCount[0] == 12 && effectCount[1] == 3);
    // Near rendering reads velocity as position and phase as timer.
    // Move all four of these additional samples in front of the camera.
    for (auto &velocity : embers.velocity)
        velocity.z = 100;
    tick(1);
    assert(effectCount[0] == 16 && effectCount[1] == 3);
    assert(packet(0, 4)[20].scalar == 100 && packet(0, 4)[25].bits == 0x1e600000);
    assert(packet(0, 5)[25].bits == 0x00600000);
    assert(packet(0, 8)[25].bits == 0x00080808);
    for (auto &velocity : embers.velocity)
        velocity.z = 0;
    secondaryCamera->eye.x = 800;
    tick();
    assert(effectCount[1] == 6 && embers.opacity[0] == 2 && smoke.alpha[0] == 60);
    assert(smoke.position[0].x == 16 && smoke.size[0] == 20.5f);
    assert(packet(1, 2)[25].bits == 0x3c080808);
    effect->remaining[0] = 5;
    tick();
    assert(packet(0, 4)[25].bits == 0x3a160808);
    for (int i = 0; i < 4; ++i)
        tick();
    assert(!effect->remaining[0] && !effectCount[0] && !effectCount[1]);
    assert(smoke.timer[0] == 24);
    stop();
}

static void checkDeath(ModelLighting *model)
{
    model->modelId = 44;
    auto *effect = static_cast<DeathAura *>(createDeathAura(model));
    auto *ofuda = static_cast<FallingOfuda *>(taskHead->next);
    assert(ofuda->mode == 3 && ofuda->position.x == 9);
    assert(effect->remaining[0] == 30 && effect->remaining[2] == 10 && effect->life == 40);
    model->joints[9].world.rows[3].x = 70;
    tick();
    assert(effect->beam.phase == 1 && effect->beam.top.x == 9 && effect->beam.width == 70);
    tick();
    assert(effect->beam.timer == 39 && effect->beam.alpha == 160);
    assert(effect->beam.top.y == -5 && effect->beam.bottom.y == -2);
    assert(effect->smoke[0].alpha[0] == 30 && effect->smoke[0].tile[0] == 3);
    resetEffectQueue();
    drawDeathAura(effect);
    assert(effectCount[0] == 16 * 8 + 1 && effectCount[1] == 16 * 4 + 1);
    assert(packet(0, 0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(packet(0, 4)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(packet(0, 4)[25].bits == 0x1e965aeb && packet(1, 64)[25].bits == 0xa0808080);
    stop();
}

static void checkSpout(ModelLighting *model)
{
    Vec4 center = {10, -12, 300, 1};
    online = 1;
    setTestSessionHost(true);
    clearRecordedEffects();
    auto *spout = static_cast<Spout *>(createSpout(&center, 100, 0xff123456, 0x90789abc));
    assert(longEffectCount == 1 && longEffects[0].type == 31);
    auto *data = longEffects[0].value;
    assert(data[3] == 100 && data[4] == 0x1234 && data[5] == 0x5678 && (unsigned short)data[6] == 0x9abc);
    assert(spout->first == 0x123456 && spout->second == 0x789abc);
    tick();
    assert(spout->columns.base[0].y == 13 && spout->columns.velocity[0].y == -10.5f);
    tick();
    assert(spout->life == 68 && effectCount[0] == 32 && effectCount[1] == 32);
    assert(packet(0, 0)[25].bits == 0x64bc9a78 && packet(1, 1)[25].bits == 0x64563412);
    spout->dim = 1;
    tick(1);
    assert(packet(0, 0)[25].bits == 0x32bc9a78 && spout->life == 68);
    stop();
    createDarkSpout(&center);
    auto *dark = static_cast<Spout *>(taskHead->next);
    assert(dark->radius == 85 && dark->first == 0x181e23 && !dark->second);
    stop();
    Vec4 direction = {3, 4, 0, 0};
    clearRecordedEffects();
    createJointFlash(model, 11, &direction, 0);
    assert(longEffectCount == 1 && longEffects[0].type == 63);
    assert(data[0] == 23 && data[1] == 16 && data[2] == 300 && data[3] == 6 && data[4] == 8);
    stop();
    clearRecordedEffects();
    setTestSessionHost(false);
}

void checkVanish()
{
    auto *oldFront = primaryCamera, *oldBack = secondaryCamera;
    Camera front = {}, back = {};
    primaryCamera = &front;
    secondaryCamera = &back;
    back.eye.x = 1200;
    auto first = firstProjection, second = secondProjection;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    int session = online, savedRoll = effectRoll;
    auto unit = roll;
    Wind wind = {}, *saved = stageWind;
    stageWind = &wind;
    wind.velocity.x = 10;
    gameFlags = SplitScreen;
    online = 0;
    effectRoll = -1;
    roll = 0.5f;
    ModelLighting model = {};
    JointPose joints[30] = {};
    model.joints = joints;
    model.jointCount = 30;
    for (int i = 0; i < 30; ++i)
        joints[i].world.rows[3] = {float(i), 0, 300, 1};
    checkEmbers(&model);
    checkDeath(&model);
    checkSpout(&model);
    gameFlags = 0;
    stageWind = saved;
    effectRoll = savedRoll;
    roll = unit;
    online = session;
    primaryCamera = oldFront;
    secondaryCamera = oldBack;
    firstProjection = first;
    secondProjection = second;
}
