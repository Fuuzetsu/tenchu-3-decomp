#include "arm_effect.h"
#include "effect_render.h"
#include "model_motion.h"
#include "recorded_frame.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll;
extern unsigned unitDraws;
extern float roll;
void setTestSessionHost(bool value);

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static const EffectWord *packet(unsigned view, unsigned i)
{
    assert(i < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[i];
}

static void checkGuard(ModelLighting *source)
{
    Vec4 center = {15.75f, -3.5f, 300, 1};
    auto *guard = static_cast<MagicGuard *>(createMagicGuard(source, &center, 40.75f));
    assert(longEffectCount == 1 && longEffects[0].type == 90 && longEffects[0].option == 1);
    assert(longEffects[0].value[0] == 15 && longEffects[0].value[1] == -3);
    assert(longEffects[0].value[2] == 300 && longEffects[0].value[3] == 40);
    assert(guard->radius == 40.75f && guard->center.x == 15.75f);
    tick(1);
    assert(!guard->visible && !effectCount[0] && !effectCount[1]);
    tick();
    assert(guard->life == 29 && guard->rings.alpha == 116);
    assert(guard->rings.angle[0][0] == 0.02f && guard->rings.angle[1][0] == 0.04f);
    auto &first = guard->rings.corners[0][0];
    assert(first.z == 300 && std::fabs(first.y - 37.242f) < 0.001f);
    for (int i = 0; i < 2; ++i) {
        assert(effectCount[i] == 2 && packet(i, 0)[25].bits == 0x741c2630);
        assert(packet(i, 1)[3].bits == 8 && packet(i, 0)[34].scalar == guard->rings.corners[0][3].x);
    }
    source->rotation.y = 1.5707963f;
    tick(1);
    assert(first.z == 300 && guard->life == 29);
    tick();
    assert(std::fabs(first.x - center.x) < 0.001f && std::fabs(first.z - 300) > 1.6f);
    source->rotation.y = 0;
    for (int i = 2; i < 30; ++i)
        tick();
    assert(!guard->life && !guard->rings.alpha && effectCount[0] == 2);
    tick();
    tick();
    assert(taskCount == 2);
    clearRecordedEffects();
}

static void checkTransfer(ModelLighting *source, ModelLighting *target)
{
    auto *spark = static_cast<ArmSpark *>(createArmSpark(source, target));
    assert(longEffectCount == 1 && longEffects[0].type == 97 && longEffects[0].option == 1);
    assert(!longEffects[0].value[3] && spark->life == 200);
    tick(1);
    assert(!effectCount[1]);
    unsigned before = unitDraws;
    tick();
    assert(unitDraws - before == 20 * (3 + 7 * 3 + 8));
    assert(spark->arcs.point[0][7].x == 80 && spark->arcs.point[10][7].x == 160);
    assert(spark->arcs.step[0].x == 10 && spark->arcs.step[10].x == 20);
    assert(effectCount[0] == 20 && effectCount[1] == 20);
    assert(packet(0, 0)[25].bits == 0x50505080 && packet(1, 10)[25].bits == 0x06505080);
    assert(packet(1, 0)[22 + 7 * 24].bits == 7 && packet(1, 10)[22 + 8 * 24].bits == 8);
    for (int i = 1; i < 10; ++i)
        tick();
    assert(spark->phase == 1 && !spark->step && !effectCount[0]);
    tick();
    assert(spark->center.x == 100 && effectCount[0] == 20);
    for (int i = 11; i < 20; ++i)
        tick();
    assert(spark->phase == 2 && spark->step == 10 && spark->life == 180);
    assert(effectCount[0] == 40 && effectCount[1] == 40);
    spark->active = 0;
    tick();
    assert(spark->center.x == 200 && spark->life == 180);
    spark->active = 1;
    tick(1);
    assert(spark->life == 180 && effectCount[1] == 40);
    source->renderFlags |= 0x400;
    tick();
    tick();
    source->renderFlags = 0;
    assert(taskCount == 2 && !effectCount[1]);
    clearRecordedEffects();
}

static void checkGlow(ModelLighting *source)
{
    float health = 1;
    auto *arm = static_cast<ArmEffect *>(createArmEffect(source, &health));
    tick(1);
    assert(!arm->visible && arm->previous.x == 100 && !effectCount[0]);
    tick();
    assert(arm->visible && arm->center.x == 120 && arm->previous.x == 120);
    assert(arm->loops.life[1] == 4 && arm->streaks.life[2] == 5 && arm->streaks.timer == 8);
    assert(effectCount[0] == 7 && effectCount[1] == 7);
    assert(packet(0, 0)[24].bits == 0x701c5880 && packet(1, 3)[25].bits == 0x04001e8c);
    assert(packet(0, 6)[24].bits == 0xc86c581e);
    float previous = arm->loops.point[2][0].x;
    health = 0.5f;
    source->joints[19].world.rows[3].x += 64;
    tick();
    assert(!effectCount[0] && !effectCount[1] && arm->streaks.timer == 7);
    assert(arm->loops.point[2][0].x == previous + 32);
    health = 1;
    tick(1);
    assert(effectCount[1] == 7 && arm->streaks.timer == 7);
    for (int i = 2; i <= 9; ++i)
        tick();
    assert(!arm->streaks.phase && arm->streaks.timer == 30);
    assert(!arm->loops.phase[0] && arm->loops.delay[0] == 26);
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2 && !longEffectCount);
}

void checkArmEffects()
{
    Actor actor = {}, other = {};
    JointPose joints[21] = {}, targets[21] = {};
    actor.lighting.joints = joints;
    actor.lighting.jointCount = 21;
    other.lighting.joints = targets;
    other.lighting.jointCount = 21;
    actor.lighting.position = {0, 0, 300, 1};
    joints[9].world.rows[3] = targets[20].world.rows[3] = {80, 0, 300, 1};
    joints[17].world.rows[3] = actor.lighting.position;
    joints[18].world.rows[3] = {100, 0, 300, 1};
    joints[19].world.rows[3] = {140, 0, 300, 1};
    joints[6].world.rows[3] = {200, 0, 300, 1};
    auto *savedTarget = playerActors[0];
    playerActors[0] = &other;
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
    checkGuard(&actor.lighting);
    checkTransfer(&actor.lighting, &other.lighting);
    checkGlow(&actor.lighting);
    gameFlags = 0;
    playerActors[0] = savedTarget;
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
