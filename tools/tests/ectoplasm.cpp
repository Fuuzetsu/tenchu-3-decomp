#include "model_motion.h"
#include "screen_capture.h"
#include "siki_trail.h"
#include "ectoplasm.h"
#include "effect_render.h"
#include "screen.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll;
extern float roll;
extern unsigned unitDraws;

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

static void checkSikiTrail()
{
    ModelLighting model = {};
    JointPose joints[5] = {};
    model.joints = joints;
    model.jointCount = 5;
    joints[4].world.rows[3] = {0, 0, 300, 1};
    Vec4 target = {800, 0, 300, 1};
    int savedOnline = online;
    online = 0;
    SikiTrail *effect = createSikiTrail(&model, 4, &target);
    tick(1);
    assert(!effectCount[0] && !effectCount[1]);
    tick();
    assert(effect->phase == 1 && !effect->reach && effect->velocity[0].x == 2);
    assert(effect->velocity[1].x == 1.8f && effect->ripple.timer[0][0] == 16);
    assert(effectCount[0] == 64 && effectCount[1] == 48);
    assert(packet(0, 0)[24].bits == 0x80808080 && packet(0, 0)[26].scalar == -9);
    assert(packet(1, 0)[1].bits == EFFECT_ADDRESS(drawCaptureQuad));
    assert(std::fabs(packet(1, 0)[25].scalar - packet(0, 16)[25].scalar - captureWidth / 2) < 0.001f);
    unsigned before = unitDraws;
    online = 1;
    tick(1);
    assert(packet(1, 0)[25].scalar == packet(0, 16)[25].scalar);
    assert(unitDraws - before == 2 * 48 * 8 && !effect->reach);
    online = 0;
    tick();
    assert(effect->reach == 1 && std::fabs(effect->point[0].x - 2.025f) < 0.001f);
    assert(std::fabs(effect->velocity[0].x - 2.2f) < 0.001f);
    for (int i = 1; i < 50; ++i)
        tick();
    assert(effect->phase == 2 && effect->reach == 50);
    assert(std::fabs(effect->point[0].x - 50) < 0.001f);
    joints[4].world.rows[3].x = 5;
    tick();
    assert(effect->origin.x == 5 && std::fabs(effect->point[0].x - 50) < 0.001f);
    retractSikiTrail(effect);
    tick();
    assert(effect->reach == 48 && std::fabs(effect->point[0].x - 53) < 0.001f);
    for (int i = 1; i < 25; ++i)
        tick();
    assert(!effect->reach && effect->phase == 3);
    assert(!effect->ripple.timer[0][0] && effect->ripple.phase[0][0] == 1);
    assert(!effect->ripple.alpha[0][0] && packet(1, 0)[24].bits == 0x80ffffff);
    tick();
    assert(effect->phase == 4);
    tick();
    tick();
    assert(taskCount == 2);
    online = savedOnline;
}

void checkEctoplasm()
{
    auto *oldFront = primaryCamera, *oldBack = secondaryCamera;
    Camera front = {}, back = {};
    primaryCamera = &front;
    secondaryCamera = &back;
    auto first = firstProjection, second = secondProjection;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    Wind wind = {}, *saved = stageWind;
    stageWind = &wind;
    wind.velocity.x = 10;
    auto savedRoll = effectRoll;
    auto unit = roll;
    gameFlags = SplitScreen;
    effectRoll = -1;
    roll = 0.5f;
    Vec4 center = {0, 0, 300, 1};
    short fade = 0;
    auto *effect = static_cast<Ectoplasm *>(createEctoplasm(&center, &fade, 80));
    tick(1);
    assert(!effectCount[0] && !effectCount[1]);
    tick();
    assert(effect->intensity == 1 && effect->glow.phase == 1 && effect->glow.alpha == 0);
    assert(effectCount[0] == 50 && effectCount[1] == 48);
    assert(packet(0, 1)[25].bits == 0x00800000 && packet(1, 0)[25].bits == 0x7830323c);
    assert(packet(0, 26)[25].bits == 0x7837424c);
    assert(effect->mist.timer[0] == 20 && effect->orbit.radius[0] == 0.84375f);
    center.x = 20;
    tick();
    assert(effect->mist.position[0].x == 4.5f && effect->glow.alpha == 6);
    assert(effect->orbit.position[0].x > 19 && effect->center.x == 20);
    unsigned before = unitDraws;
    tick(1);
    assert(unitDraws == before + 6 && effect->life == 78);
    assert(effectCount[0] == 50 && effectCount[1] == 48);
    assert(packet(0, 0)[18].scalar == 20 && packet(1, 24)[18].scalar == 4.5f);
    for (int i = 2; i < 22; ++i)
        tick();
    assert(!effect->orbit.phase[0] && !effect->mist.phase[0]);
    tick();
    assert(effect->orbit.timer[0] == 20 && effect->mist.timer[0] == 20);
    fade = 1;
    tick();
    tick();
    assert(effect->life == 39 && effect->intensity == 39 && effect->glow.alpha == 114);
    assert(std::fabs(effect->glow.radius - 49.2f) < 0.001f);
    fade = 0;
    for (int i = 0; i < 20; ++i)
        tick();
    assert(!effect->glow.alpha && !effect->mist.timer[0] && effect->mist.phase[0] == 1);
    assert(effectCount[0] == 2 && !effectCount[1]);
    for (int i = 0; i < 21; ++i)
        tick();
    assert(taskCount == 2);
    checkSikiTrail();
    gameFlags = 0;
    stageWind = saved;
    effectRoll = savedRoll;
    roll = unit;
    primaryCamera = oldFront;
    secondaryCamera = oldBack;
    firstProjection = first;
    secondProjection = second;
}
