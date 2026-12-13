#include "effect_render.h"
#include "model_motion.h"
#include "recorded_frame.h"
#include "screen.h"
#include "skill_effects.h"
#include "stealth_gauge.h"
#include "wind.h"
#include <cassert>

template <> void drawSolidFace<TriangleStrip, BlendOne>(int, unsigned) { assert(false); }

static Actor player;
static JointPose joints[34];

static void step(int expected, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == unsigned(expected) && effectCount[1] == unsigned(expected));
}

static void stop()
{
    stageSignals = EndStage;
    step(0);
    step(0);
    assert(taskCount == 2);
    stageSignals = 0;
}

static void prayer(bool ayame)
{
    player.action = 25;
    auto task = ayame ? createAfsPrayer(&player.lighting, &player.action)
                      : createRfsPrayer(&player.lighting, &player.action);
    auto pose = static_cast<SkillPrayer *>(task);
    auto marks = static_cast<SkillGlyphs *>(taskHead->next);
    assert(marks->next == pose && taskCount == 4);
    int anchor = ayame ? 4 : 6;
    for (int frame = 0; frame <= 130; ++frame) {
        int count = 0;
        for (int i = 0; i < 9; ++i) {
            int age = frame - (32 + 8*i);
            if (age >= 0 && age < 30)
                ++count;
        }
        step(count);
        for (int i = 0, index = 0; i < 9; ++i) {
            int age = frame - (32 + 8*i);
            if (age < 0 || age >= 30)
                continue;
            assert(marks->position[i].x == anchor && marks->remaining[i] == 30 - age);
            unsigned alpha = (age ? 31 - age : 30) * (ayame ? 4 : 8);
            for (int view = 0; view < 2; ++view) {
                auto p = EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
                assert(p[3].bits == (i == 8 ? 2u : 9u));
                assert(p[25].bits == ((alpha << 24) | 0x603800));
                assert(p[26].scalar == gaugeU[i]/4096.0f && p[27].scalar == glyphV[i]/4096.0f);
            }
            ++index;
        }
        if (frame == 1 && ayame)
            assert(pose->first.x == 4 && pose->second.x == 14);
    }
    if (ayame)
        assert(taskCount == 3);
    else {
        assert(taskCount == 4 && pose->life == 121 && pose->update == emptyTask);
        destroyTask(task);
    }
    ++player.action;
    step(0);
    step(0);
    assert(taskCount == 2);
}

static void charge()
{
    auto cast = static_cast<RfsCharge *>(createRfsCharge(&player.lighting));
    step(10);
    assert(cast->frame == 1 && cast->center.x == 4 && cast->radius[9] == 50);
    step(10);
    assert(cast->radius[0] == 48 && cast->alpha[0] == 52);
    assert(EFFECT_WORDS(1)[25].bits == 0x34404080);
    // This path queues all ten particles even outside the view.
    joints[4].world.rows[3].x = 30000;
    for (int i = 2; i < 120; ++i)
        step(10);
    assert(cast->life == 0 && cast->frame == 120);
    step(0);
    step(0);
    assert(taskCount == 2);
    joints[4].world.rows[3].x = 4;
}

static void dash()
{
    player.lighting.position = joints[11].world.rows[3];
    currentStage = 1;
    auto trail = static_cast<RfsDash *>(createRfsDash(&player.lighting));
    step(10);
    auto dust = static_cast<DashDust *>(taskHead->next);
    assert(trail->life == 30 && dust->next == trail && dust->life == 60);
    joints[11].world.rows[3].x += 2;
    step(10);
    assert(trail->position[0].x == 13 && trail->tail[0].x == -27 && trail->tail[9].x == -13);
    assert(dust->first.x == 25 && dust->second.x == 30 && dust->phase == 1);
    assert(EFFECT_WORDS(0)[24].bits == 0x08808080);
    for (int i = 3; i <= 12; ++i)
        step(10);
    assert(dust->phase == 2);
    step(14);
    assert(dust->phase == 3 && dust->alpha[0] == 40 && dust->position[2].x == 30);
    auto p = EFFECT_WORDS(0);
    assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>) && p[25].bits == 0x14707070);
    currentStage = 0;
    step(14, 1);
    assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>) && p[25].bits == 0x141c1a14);
    Wind wind = {};
    wind.velocity = {2, 0, 0, 0};
    stageWind = &wind;
    step(18);
    assert(dust->position[0].x == 27 && dust->alpha[3] == 39 && dust->size[1] == 39);
    stageWind = nullptr;
    for (int i = 15; i <= 31; ++i)
        step(10 + (i - 12) * 4);
    assert(taskCount == 34 && trail->life == 0);
    step(80);
    step(84);
    assert(taskCount == 33);
    stop();
}

void checkSkillEffects()
{
    Actor *previous = playerActors[1];
    playerActors[1] = &player;
    for (int i = 0; i < 34; ++i)
        joints[i].world.rows[3] = {float(i), 10, 200, 1};
    player.lighting.joints = joints;
    gameFlags = SplitScreen;
    clearRecordedEffects();
    prayer(false);
    prayer(true);
    charge();
    dash();
    const int types[] = {43, 44, 42, 41};
    assert(shortEffectCount == 4 && !longEffectCount);
    for (int i = 0; i < 4; ++i)
        assert(shortEffects[i].type == types[i] && shortEffects[i].option == 1);
    playerActors[1] = previous;
    gameFlags = 0;
}
