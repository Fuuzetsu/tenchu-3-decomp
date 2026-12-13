#include "bo_blood.h"
#include "effect_render.h"
#include "model_motion.h"
#include "screen.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <cmath>

extern int effectRoll;
extern float roll;
void setTestWall(bool enabled);

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(!effectCount[1]);
}

static const EffectWord *packet(unsigned i)
{
    assert(i < effectCount[0]);
    auto *p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
    assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>) && p[3].bits == 2);
    return p;
}

static void checkFlight(ModelLighting *model)
{
    auto *effect = createBoBlood(model);
    assert(effect->group == 17 && effect->life == 130 && !effect->spray.landed);
    tick();
    tick();
    assert(!effectCount[0] && effect->spray.phase[0] == 2);
    tick();
    assert(effectCount[0] == 35 && effect->origin.x == 10 && effect->direction.x == -1);
    assert(packet(0)[25].bits == 0x6e400000 && packet(0)[27].scalar == 32.5f / 256);
    assert(packet(7)[27].scalar == 0.5f / 256 && packet(7)[22].scalar == -20);
    assert(packet(30)[25].bits == 0x78400000 && packet(30)[26].scalar == 96.5f / 256);
    assert(effect->streams.length[4] == 10 && effect->streams.position[4][19].x == 10);
    tick(1);
    assert(effectCount[0] == 35 && effect->life == 127 && taskCount == 3);

    tick();
    assert(effect->spray.landed && taskCount == 5 && effect->spray.position[0].y == 10.5f);
    assert(effect->spray.position[1].y == 0.5f && effect->spray.alpha[29] == 109);
    assert(effect->streams.position[4][0].x == 9 && effect->streams.alpha[4] == 117);
    auto *steam = static_cast<BoSteam *>(taskHead->next);
    auto *marks = static_cast<BoMarks *>(steam->next);
    assert(steam->update == updateBoSteam && marks->update == updateBoMarks);
    assert(marks->ground == 13 && marks->normal.y == -1 && steam->center.y == 10);
    tick();
    tick();
    assert(marks->phase[0] == 2 && effectCount[0] == 41);
    tick();
    assert(marks->alpha[5] == 90 && steam->alpha[9] == 80 && effectCount[0] == 51);
    assert(packet(0)[25].bits == 0x28101010 && packet(10)[25].bits == 0x5a400000);
    assert(std::abs(marks->corners[0][0].y - 10) < 0.00001f && steam->size[0] == 45);
    Wind wind = {};
    wind.velocity.x = 3;
    stageWind = &wind;
    tick();
    assert(steam->position[0].x == 13 && steam->position[0].y < 10 && steam->size[0] == 46);
    stageWind = nullptr;
    for (int i = 0; i < 6; ++i)
        tick();
    assert(effect->streams.position[4][10].x == 9 && effect->spray.tile[0] == 1);
    while (effect->life)
        tick();
    assert(taskCount == 3 && !effect->streams.alpha[0] && !effect->spray.alpha[0]);
    tick();
    assert(taskCount == 3 && !effectCount[0]);
    tick();
    assert(taskCount == 2);
}

void checkBoBlood()
{
    ModelLighting model = {};
    JointPose joints[21] = {};
    model.joints = joints;
    model.jointCount = 21;
    joints[10].world.rows[3] = {10, 0, 200, 1};
    joints[20].world.rows[3] = {20, 0, 200, 1};
    auto projection = firstProjection;
    int savedRoll = effectRoll;
    float unit = roll;
    effectRoll = 0;
    roll = 0.5f;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    firstProjection.rows[3].z = 0.1f;
    gameFlags = SplitScreen;
    checkFlight(&model);
    setTestWall(true);
    auto *effect = createBoBlood(&model);
    for (int i = 0; i < 5; ++i)
        tick();
    assert(!effect->spray.landed && taskCount == 7);
    model.renderFlags |= 0x400;
    tick();
    assert(taskCount == 7);
    tick();
    assert(taskCount == 6);
    auto *marks = static_cast<BoMarks *>(taskHead->next->next->next->next);
    assert(marks->update == updateBoMarks && marks->ground == 10 && marks->drift[5].y == 0.4f);
    setTestWall(false);
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = gameFlags = 0;
    firstProjection = projection;
    effectRoll = savedRoll;
    roll = unit;
}
