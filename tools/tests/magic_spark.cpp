#include "effect_render.h"
#include "magic_spark.h"
#include "model_motion.h"
#include "ofuda.h"
#include "recorded_frame.h"
#include "screen.h"
#include "view.h"
#include <cassert>

extern int online, effectRoll;
extern float roll;
void setTestSessionHost(bool value);

static void tick(int alternate = 0)
{
    resetEffectQueue();
    clearDynamicLights();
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

static void checkFlash(ModelLighting *model)
{
    auto *effect = static_cast<MagicSpark *>(createMagicSpark(model));
    auto *smoke = static_cast<SparkSmoke *>(taskHead->next);
    auto *circle = static_cast<MagicCircle *>(smoke->next);
    assert(taskCount == 5 && shortEffectCount == 1 && shortEffects[0].type == 95 && shortEffects[0].option == 1);
    assert(smoke->update == updateSparkSmoke && circle->update == updateMagicCircle);
    tick();
    assert(dynamicLightCount == 1 && lights[48].radius == 300 && lights[48].color.x == 1);
    assert(circle->alpha == 100 && circle->angle[0][0] == 0.02f && circle->angle[1][0] == 0.04f);
    assert(smoke->spreadTime == 49 && smoke->velocity[0].z == 15 && smoke->size[0] == 125);
    assert(effect->flashTime == 19 && effect->radius == 20 && effect->sphere.alpha == 40);
    assert(effect->rays.life[0] == 5 && effect->rays.width[0][0] == 4.5f);
    assert(effect->bolts.point[3][11].y == -330 && effect->bolts.width[3][11] == 1);
    assert(effect->embers.timer[0] == 24 && !effect->embers.alpha[0]);
    for (unsigned v = 0; v < 2; ++v) {
        assert(effectCount[v] == 71);
        assert(packet(v, 0)[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
        assert(packet(v, 30)[3].bits == 8 && packet(v, 30)[25].bits == 0x64410a0a);
        assert(packet(v, 32)[25].bits == 0x282d0000 && packet(v, 34)[20].scalar == (v ? 300 : 295));
        assert(packet(v, 37)[1].bits == EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        assert(packet(v, 42)[1].bits == EFFECT_ADDRESS(subtractTextureQuads));
        assert(packet(v, 37)[22 + 9 * 24].bits == 9 && packet(v, 47)[22 + 10 * 24].bits == 10);
        assert(packet(v, 57)[22 + 11 * 24].bits == 11 && packet(v, 61)[22 + 12 * 24].bits == 12);
        assert(packet(v, 65)[3].bits == 2 && packet(v, 65)[25].bits == 0x009b5a4b);
    }
    tick(1);
    assert(!dynamicLightCount && effect->flashTime == 19 && effectCount[1] == 71);
    for (int age = 2; age <= 20; ++age) {
        tick();
        assert(dynamicLightCount == 1 && effect->flashTime == 20 - age);
        if (age == 6)
            assert(!effect->bolts.life[0] && effectCount[0] == 63);
        if (age == 7)
            assert(effect->rays.delay[0] == 10 && packet(1, 37)[25].bits == 0x329b5a4b);
        if (age == 19)
            assert(effect->radius == 200 && effect->sphere.alpha == 4);
    }
    assert(effectCount[0] == 38 && effect->life == 30);
    tick();
    assert(!dynamicLightCount && effectCount[1] == 8);
    for (int i = 21; i < 52; ++i)
        tick();
    assert(taskCount == 3 && taskHead->next == smoke && smoke->life == 8);
    for (int i = 0; i < 10; ++i)
        tick();
    assert(taskCount == 2);
}

void checkMagicSpark()
{
    Actor actor = {};
    JointPose joints[10] = {};
    actor.lighting.joints = joints;
    actor.lighting.jointCount = 10;
    actor.lighting.position = {0, 0, 300, 1};
    joints[9].world.rows[3] = actor.lighting.position;
    auto *savedPlayer = playerActors[1];
    playerActors[1] = &actor;
    auto *oldFront = primaryCamera, *oldBack = secondaryCamera;
    Camera front = {}, back = {};
    primaryCamera = &front;
    secondaryCamera = &back;
    back.eye = {300, 0, 300, 1};
    auto first = firstProjection, second = secondProjection;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    int session = online, savedRoll = effectRoll;
    auto unit = roll;
    online = 1;
    setTestSessionHost(true);
    gameFlags = SplitScreen;
    effectRoll = -1;
    roll = 0.5f;
    clearRecordedEffects();
    checkFlash(&actor.lighting);
    clearRecordedEffects();
    gameFlags = 0;
    auto *cut = static_cast<MagicSpark *>(createCutSpark(&actor.lighting.position));
    tick(1);
    assert(!cut->visible && !effectCount[0] && !shortEffectCount);
    tick();
    assert(effectCount[0] == 71 && !effectCount[1]);
    stop();
    startMagicWarp(&actor.lighting);
    assert(shortEffectCount == 1 && shortEffects[0].type == 89 && taskCount == 4);
    assert(taskHead->next->update == updateOfudaEnd);
    stop();
    clearRecordedEffects();
    setTestSessionHost(false);
    roll = unit;
    effectRoll = savedRoll;
    online = session;
    primaryCamera = oldFront;
    secondaryCamera = oldBack;
    firstProjection = first;
    secondProjection = second;
    playerActors[1] = savedPlayer;
}
