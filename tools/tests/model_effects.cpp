#include "effect_render.h"
#include "model_draw.h"
#include "model_effects.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"
#include "surface_effects.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <initializer_list>

unsigned displayFlags;
ModelResource modelResources[ModelResourceCount];

static void tick(unsigned first, unsigned second = 0, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == first && effectCount[1] == second);
}

static void clear()
{
    stageSignals = EndStage;
    tick(0);
    tick(0);
    assert(taskCount == 2);
    stageSignals = 0;
}

static void clouds(ModelLighting &model)
{
    float health = 1;
    auto breath = createBreath(&model, &health);
    tick(0);
    assert(breath->interval == 120 && breath->phase[0] == 0);
    tick(0);
    assert(breath->delay[0] == 5 && breath->phase[0] == 1);
    for (int i = 0; i < 6; ++i)
        tick(0);
    assert(breath->phase[5] == 2 && breath->life[5] == 20);
    assert(breath->mouth.x == 25 && breath->mouth.y == 16 && breath->mouth.z == 200);
    Wind wind = {};
    wind.velocity = {1, 0, 2, 0};
    stageWind = &wind;
    tick(6);
    auto words = EFFECT_WORDS(0);
    assert(words[0].bits == 46 && words[25].bits == 0x28ffffff);
    assert(words[22].scalar == -5.5f && words[23].scalar == -5.5f);
    assert(words[18].scalar == 28.125f && words[20].scalar == 202);
    assert(words[26].scalar == 0.5f/256 && words[27].scalar == 192.5f/256);
    stageWind = nullptr;
    tick(6, 0, 1);
    assert(breath->life[0] == 19);
    ++renderFrame;
    tick(0);
    assert(breath->life[0] == 18);
    model.submittedFrame = renderFrame;
    health = 0;
    tick(0);
    health = 0.5f;
    for (int i = 0; i < 16; ++i)
        tick(6);
    tick(0);
    assert(!breath->life[0] && breath->alpha[0] == 2);
    tick(0);
    assert(breath->phase[0] == 3 && !breath->alpha[0]);
    while (breath->interval)
        tick(0);
    tick(0);
    assert(!breath->phase[0] && breath->interval == 120);
    breath->stop = 1;
    tick(0);
    tick(0);
    assert(taskCount == 2);
}

static void regions()
{
    const struct {
        int stage, x, y, z, height;
    } sites[] = {
        {0, 9000, -19, -7500, -20}, {16, 10999, -701, -5601, -20},
        {1, 7050, 0, -23850, -889}, {1, 6600, 0, -21400, -1123}, {1, 6600, 0, -21750, -1123},
        {3, 5541, -1070, -2782, -1020}, {3, -292, -251, -12016, -201}, {3, 822, -251, -12016, -201},
        {4, 1200, 0, -19500, -5330}, {4, 10466, 0, -7855, -3568},
        {4, 13600, -2910, -8250, -2860}, {4, 14500, -2937, -8900, -2887},
        {5, 0, -683, -14699, -633}, {7, 2165, 0, -6750, -325}, {7, 3665, 0, -6750, -325},
        {29, 11800, -1249, -3350, -1230}, {29, 7750, -1249, -3650, -1230},
        {29, 9000, -1050, -3350, -1060}, {29, 8400, -449, -2700, -460},
        {29, 2750, 0, -5850, -1230}, {29, 2750, 0, -5000, -1230},
        {29, 3300, 0, -4000, -1230}, {29, 2700, 0, -3450, -1230}
    };
    float height;
    for (auto site : sites) {
        currentStage = site.stage;
        Vec4 p = {float(site.x), float(site.y), float(site.z), 1};
        height = 123;
        assert(waterRegion(&p, &height) == 1 && height == site.height);
        assert(waterRegion(&p, nullptr) == 1);
    }
    Vec4 p = {9000, -20, -7500, 1};
    height = 123;
    currentStage = 0;
    assert(waterRegion(&p, &height) == 1 && height == 123);
    currentStage = 28;
    p.y = -701;
    assert(waterRegion(&p, &height) == -1 && height == -20);
    p = {12050, -499, -7200, 1};
    assert(!waterRegion(&p, nullptr));
    currentStage = 4;
    p = {13000, 1, -12400, 1};
    assert(!waterRegion(&p, nullptr));
    currentStage = 29;
    p = {9000, -1000, -3350, 1};
    assert(!waterRegion(&p, nullptr));
    p = {12000, 0, -3350, 1};
    assert(!waterRegion(&p, nullptr));
}

static void ripples(ModelLighting &model)
{
    gameFlags = SplitScreen;
    model.position = {0, 0, 0, 1};
    model.joints[8].world.rows[3] = {8, -90, 20, 1};
    for (int j : {23, 24, 28, 29})
        model.joints[j].world.rows[3] = {float(j), -5, 20, 1};
    createFootWaterSplash(&model.position, 1, &model, 1, 0);
    assert(taskCount == 2);
    for (int depth : {0, 35, 65}) {
        createFootWaterSplash(&model.position, -depth, &model, 1, 0);
        auto splash = static_cast<FootWaterSplash *>(taskHead->next);
        int count = depth == 65 ? 1 : 2;
        int life = depth == 65 ? 60 : 40;
        assert(splash->count == count && splash->life == life);
        assert(splash->position[0].x == (depth == 65 ? 8 : depth == 35 ? 28 : 29));
        assert(splash->radius == (depth == 65 ? 45 : depth == 35 ? 30 : 15));
        if (count == 2)
            assert(splash->position[1].x == (depth == 35 ? 23 : 24));
        tick(count, count, 1);
        assert(splash->life == life);
        for (int frame = 1; frame < life; ++frame) {
            tick(count, count);
            int alpha = count == 2 ? (frame <= 10 ? frame * 12 : (40 - frame) * 4)
                                   : (frame < 16 ? frame * 4 : (60 - frame) * 2);
            for (int view = 0; view < 2; ++view) {
                auto p = EFFECT_WORDS(view);
                assert(p[0].bits == 46 && p[3].bits == 6 && p[25].bits >> 24 == unsigned(alpha));
                assert(p[19].scalar == depth && p[20].scalar == 20 + frame);
                assert(p[22].scalar == -splash->radius && p[23].scalar == 0);
                assert(p[26].scalar == 64.5f/256 && p[27].scalar == 192.5f/256);
            }
        }
        tick(0);
        tick(0);
        assert(taskCount == 2);
    }

    float health = 0.5f;
    for (currentStage = 26; currentStage <= 27; ++currentStage)
        assert(!createBubbles(&model, &health));
    currentStage = 7;
    model.position = {2165, -325, -6750, 1};
    model.joints[8].world.rows[3].y = -415;
    auto bubbles = createBubbles(&model, &health);
    tick(0);
    health = 1;
    ++renderFrame;
    tick(0);
    assert(!bubbles->timer);
    model.submittedFrame = renderFrame;
    for (int i = 0; i < 20; ++i)
        tick(0);
    auto splash = static_cast<FootWaterSplash *>(taskHead->next);
    assert(!bubbles->timer && taskCount == 4 && splash->update == updateFootWaterSplash);
    assert(splash->count == 2 && splash->position[0].y == -326);
    gameFlags = 0;
    tick(2);
    clear();
}

void checkModelEffects()
{
    initTasks();
    stageSignals = gameFlags = 0;
    ModelLighting model = {};
    JointPose joints[34] = {};
    model.joints = joints;
    model.jointCount = 34;
    model.submittedFrame = renderFrame;
    joints[11].world = identity;
    joints[11].world.rows[3] = {10, 20, 200, 1};
    firstViewMatrix = secondViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    clouds(model);
    regions();
    ripples(model);
}
