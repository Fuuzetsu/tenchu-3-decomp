#include "effect_render.h"
#include "flying_effects.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"
#include "view.h"
#include <cassert>
#include <initializer_list>

static Actor actor;
Actor *playerActors[2] = {&actor};
static unsigned char active;

unsigned char positionIsActive(const Vec4 *) { return active; }
template <> void drawSolidList<PointList, InverseSourceAlpha>(int, unsigned) { assert(false); }

static void tick(unsigned first, unsigned second, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == first && effectCount[1] == second);
}

static void clear()
{
    stageSignals = EndStage;
    tick(0, 0);
    tick(0, 0);
    assert(taskCount == 2);
    stageSignals = 0;
}

static void placements()
{
    for (int stage : {3, 4, 12, 22}) {
        currentStage = stage;
        createFireflies();
        int sites = stage == 4 ? 4 : stage == 3 ? 0 : 2;
        assert(taskCount == 2 + sites * 4);
        for (auto task = taskHead->next; task->next; task = task->next) {
            assert(task->group == 17 && task->priority == 23000);
            if (task->update != updateFireflyGlow)
                continue;
            auto &position = static_cast<FireflyGlow *>(task)->center;
            for (int i = 0; i < 3; ++i) {
                task = task->next;
                assert(task->update == updateFirefly);
                auto target = static_cast<FlyingSprite *>(task)->target;
                assert(target->x == position.x && target->z == position.z);
            }
        }
        clear();
    }
    createMoths();
    assert(taskCount == 20);
    createBats();
    assert(taskCount == 42);
    createMosquitoes();
    assert(taskCount == 51);
    clear();
}

static void flyingSprites()
{
    Vec4 site = {5, 10, 100, 1};
    actor.stagePosition = {5, 110, 100, 1};
    actor.stateFlags = 0x100;
    auto moth = createMoth(&site);
    auto bat = createBat(&site);
    auto insect = createMosquito(&site);
    auto firefly = createFirefly(&site);
    createFireflyGlow(&site);
    tick(0, 0);
    assert(!bat->phase && !firefly->phase);
    active = 1;
    tick(1, 1);
    assert(moth->phase == 1 && moth->radius == 70 && firefly->radius == 20);
    tick(5, 5);
    assert(firefly->radius == 40 && bat->radius == 70 && insect->scatter == 110);
    for (int view = 0; view < 2; ++view) {
        auto words = EFFECT_WORDS(view);
        auto offsets = EFFECT_OFFSETS(view);
        auto glow = words + offsets[0];
        auto light = words + offsets[1];
        auto dot = words + offsets[2];
        auto wings = words + offsets[3];
        auto small = words + offsets[4];
        assert(glow[0].bits == 46 && glow[25].bits == 0x404a6070 && glow[22].scalar == -60);
        assert(glow[26].scalar == glow[32].scalar && glow[27].scalar != glow[33].scalar);
        assert(light[0].bits == 46 && light[25].bits == 0x28324b9b && light[22].scalar == -10);
        assert(light[26].scalar != light[32].scalar && light[27].scalar == light[33].scalar);
        assert(dot[0].bits == 26 && dot[24].bits == 0xc0404040 && dot[25].bits == 1);
        assert(wings[3].bits == 4 && wings[25].bits == 0xc0141414);
        assert(small[3].bits == 1 && small[25].bits == 0x80606060);
        assert(wings[23].scalar == 12 && small[23].scalar == 3);
    }
    tick(5, 5, 1);
    assert(!moth->extraRadius && moth->scatter == 110);
    actor.stateFlags = 0;
    tick(5, 5);
    assert(bat->scatter == 109 && bat->extraRadius == 12.5f);
    tick(5, 5);
    auto wings = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[3];
    assert(wings[23].scalar == -8);
    for (int i = 0; i < 8; ++i)
        tick(5, 5);
    assert(!firefly->frame && moth->frame == 5 && moth->extraRadius == 125);
    for (int i = 0; i < 100; ++i)
        tick(5, 5);
    assert(!insect->scatter && !insect->extraRadius);
    primaryCamera->eye = {5, 10, -1900, 1};
    short frame = moth->frame;
    tick(2, 2);
    assert(moth->frame == frame);
    active = 0;
    tick(0, 0, 1);
    clear();
}

static void modelFly()
{
    ModelLighting model = {};
    JointPose joints[34] = {};
    model.joints = joints;
    joints[20].world.rows[3] = {5, 10, 100, 1};
    auto fly = createFly(&model);
    tick(0, 0);
    assert(fly->center.z == 100 && fly->position.x == 50 && fly->phase);
    joints[20].world.rows[3].z += 20;
    tick(1, 1);
    assert(fly->frame == 1 && fly->position.x == 105 && fly->center.z == 105);
    assert(EFFECT_WORDS(0)[26].scalar == 16.5f / 256);
    gameFlags = 0;
    tick(1, 0);
    assert(!fly->frame && EFFECT_WORDS(0)[26].scalar == 0.5f / 256);
    model.renderFlags = 0x400;
    tick(0, 0);
    tick(0, 0);
    assert(taskCount == 2);
}

void checkFlying()
{
    initTasks();
    stageSignals = 0;
    gameFlags = SplitScreen;
    primaryCamera->eye = {0, 0, 0, 1};
    firstViewMatrix = secondViewMatrix = identity;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    placements();
    flyingSprites();
    modelFly();
}
