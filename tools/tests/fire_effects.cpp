#include "cut_actions.h"
#include "draw_queue.h"
#include "effect_render.h"
#include "fire_effect.h"
#include "screen.h"
#include <cassert>
#include <initializer_list>

static bool active;
static int activityChecks;
static Vec4 origin = {20, -40, 500, 1};

unsigned char positionIsActive(const Vec4 *p)
{
    assert(p == &origin);
    ++activityChecks;
    return active;
}

static void tick(int redraw = 0)
{
    drawQueue.count = 0;
    drawQueue.first = nullptr;
    resetEffectQueue();
    activityChecks = 0;
    runTasks(redraw);
}

static void checkParent()
{
    gameFlags = SplitScreen;
    auto *fire = createFireEffect(&origin);
    tick();
    assert(fire->phase == 1 && !fire->particles && !fire->smoke);
    tick();
    assert(fire->phase == 2 && taskCount == 7 && !effectCount[0]);
    assert(fire->particles->phase == 1 && fire->smoke->phase == 1 && fire->flash->phase == 1);
    assert(!fire->trail->phase && !fire->trail->life && !(fire->trail->taskFlags & TaskActive));
    auto *flame = fire->particles;
    auto *smoke = fire->smoke;
    assert(flame->points[0].y == origin.y - 5 && flame->alpha[0] == 228);
    assert(smoke->points[5].y == origin.y && smoke->alpha[5] == 70);
    active = false;
    tick();
    assert(taskCount == 6 && effectCount[0] == 1 && effectCount[1] == 1 && activityChecks == 4);
    assert(fire->flash->alpha == 215 && fire->flash->size == 20);
    assert(flame->alpha[0] == 228 && smoke->alpha[0] == 70);
    active = true;
    tick();
    assert(effectCount[0] == 13 && effectCount[1] == 13 && activityChecks == 4);
    assert(flame->alpha[0] == 209 && flame->size[0] == 8);
    assert(smoke->alpha[0] == 65 && smoke->size[0] == 9.5f);
    tick(1);
    assert(effectCount[0] == 13 && activityChecks == 2 && fire->flash->alpha == 175);
    for (int view : {0, 1}) {
        assert(effectWordCount[view] == 46 * 13);
        auto *v = EFFECT_WORDS(view);
        assert(v[25].bits == 0xafa0a080);
        assert(v[46 + 25].bits == 0x410e0505 && v[46 + 26].scalar == 0.5f / 256);
        assert(v[46 * 7 + 25].bits == 0x606060 && v[46 * 7 + 37].bits == 0xd1606060);
    }
    for (int frame = 0; frame < 5; ++frame)
        tick();
    assert(!(fire->flash->taskFlags & TaskActive) && smoke->tile[0] == 1);
    origin.x = 85;
    for (int frame = 0; frame < 9; ++frame)
        tick();
    assert(flame->points[0].x == 85 && smoke->points[0].x == 85 && taskCount == 5);
    stopFireEffect(fire);
    tick();
    assert(flame->stop && smoke->stop && !effectCount[0]);
    tick();
    assert(taskCount == 2);
    gameFlags = 0;
}

static void checkTrail()
{
    // A normal zero-filled task never reaches phase zero's initializer.
    // Seed life here to exercise the remaining code separately.
    auto *trail = static_cast<FireTrail *>(createTask(updateFireTrail, 23000, sizeof(FireTrail), "FAsm2"));
    trail->life = 1;
    for (auto &p : trail->points)
        p = origin;
    tick();
    assert(trail->phase && trail->life == 59 && !effectCount[0]);
    for (int frame = 1; frame <= 59; ++frame) {
        tick();
        assert(effectCount[0] == 1 && effectWordCount[0] == 503);
        auto *packet = EFFECT_WORDS(0);
        assert(packet[502].bits == 20);
        if (frame == 15) {
            assert(trail->tile[19] == 1 && trail->size[0] == 60);
            assert(packet[25].bits == 0x1e050505 && packet[26].scalar == 32.5f / 256);
        }
    }
    tick();
    tick();
    assert(taskCount == 2);
}

static void checkCutFlash()
{
    for (int extra : {0, 70, 220}) {
        Task *flash = createCutFlash(&origin, extra);
        for (int age = 0; age < extra + 25; ++age) {
            tick();
            int left = extra + 25 - age;
            assert(flash->group == 17 && drawQueue.count == 1);
            assert(effectCount[0] == unsigned(left > 10) && !effectCount[1]);
            auto *cmd = drawQueue.first;
            assert(cmd->blend == Additive && cmd->type == SolidQuad);
            assert(cmd->solid[0].x == 0 && cmd->solid[0].y == 0);
            assert(cmd->solid[3].x == 640 && cmd->solid[3].y == 480);
            unsigned alpha = age < 15 ? age * 8 : left > 10 ? 240 : left * 24;
            for (auto &corner : cmd->solid)
                assert(corner.color == ((alpha << 24) | 0xffffff));
            if (left > 10) {
                auto *p = EFFECT_WORDS(0);
                assert(p[25].bits == 0xf0ffffff && p[28].scalar == (age < 15 ? age : 15) * 40);
                assert(p[18].scalar == origin.x && p[19].scalar == -origin.y);
            }
        }
        tick();
        tick();
        assert(taskCount == 2 && !drawQueue.count);
    }
}

void checkFireEffects()
{
    checkParent();
    checkTrail();
    checkCutFlash();
}
