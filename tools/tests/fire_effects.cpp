#include "cut_actions.h"
#include "draw_queue.h"
#include "effect_render.h"
#include "fire_effect.h"
#include "karyu.h"
#include "kekkai.h"
#include "view.h"
#include <cstring>
#include "wind.h"
#include "effect_playback.h"
#include <cmath>
#include "screen.h"
#include <cassert>
#include <initializer_list>

static bool active;
Wind *stageWind;
static Karyu *ringTask;
static Kekkai *shield;
static int activityChecks;
static Vec4 origin = {20, -40, 500, 1};

unsigned char positionIsActive(const Vec4 *p)
{
    if (ringTask) {
        bool found = p == &ringTask->center;
        for (auto &point : ringTask->points)
            found |= p == &point;
        assert(found);
        return active;
    }
    assert(p == (shield ? &shield->center : &origin));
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

static void checkKaryu()
{
    clearRecordedEffects();
    Wind wind = {};
    wind.velocity.x = 0.125f;
    stageWind = &wind;
    gameFlags = SplitScreen;
    active = true;
    ringTask = static_cast<Karyu *>(createKaryu(&origin));
    assert(ringTask && ringTask->life == 110 && taskCount == 3);
    assert(shortEffectCount == 1 && shortEffects[0].type == 30 && shortEffects[0].value[2] == 500);
    float lastRadius = 0;
    for (int frame = 1; frame <= 110; ++frame) {
        tick();
        auto &ring = *ringTask;
        assert(ring.life == 110 - frame);
        if (frame == 1) {
            assert(ring.phase == 1 && !effectCount[0] && !effectCount[1]);
            continue;
        }
        assert(ring.radius >= lastRadius && (lastRadius < 400 || ring.radius == lastRadius));
        lastRadius = ring.radius;
        for (int i = 0; i < 8; ++i) {
            auto &point = ring.points[i];
            auto &opposite = ring.points[(i + 4) % 8];
            assert(std::fabs((point.x + opposite.x) * 0.5f - origin.x) < 0.01f);
            assert(std::fabs((point.z + opposite.z) * 0.5f - origin.z) < 0.01f);
            assert(ring.smoke[i].phase[0] == (frame >= 22));
            assert(ring.smoke[i].phase[8] == (frame >= 37));
        }
        for (int view : {0, 1}) {
            assert(effectCount[view] == unsigned(24 + (frame <= 60) + (frame <= 15)));
            auto *p = EFFECT_WORDS(view);
            assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
            auto *fire = p + EFFECT_OFFSETS(view)[1];
            assert(fire[1].bits == EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
            auto *smoke = p + EFFECT_OFFSETS(view)[2];
            unsigned n = frame < 22 ? 0 : frame < 37 ? 8 : 16;
            assert(smoke[0].bits == 23 + n * 24 && smoke[22 + n * 24].bits == n);
            if (frame == 2) {
                assert(p->bits == 311 && fire->bits == 311 && p[25].bits == 0x505558c3);
                auto *disk = p + EFFECT_OFFSETS(view)[24];
                auto *flash = p + EFFECT_OFFSETS(view)[25];
                assert(disk[3].bits == 8 && disk[23].scalar == 47 && disk[25].bits == 0x3c808080);
                assert(flash[3].bits == 6 && flash[23].scalar == 46 && flash[25].bits == 0x78808080);
            }
            if (frame == 37) {
                assert(smoke[25].bits == 0x05808080 && smoke[25 + 8 * 24].bits == 0x28101010);
                assert(smoke[27].scalar == 64.5f / 256 && smoke[27 + 8 * 24].scalar == 32.5f / 256);
            }
        }
        if (frame == 2) {
            assert(std::fabs(ring.radius - 6.93f) < 0.001f);
            assert(ring.fire[0].velocity[0].y == -3);
            assert(ring.fire[0].position[0].x == ring.points[0].x);
        }
        if (frame == 22) {
            // The dormant eight slots still affect the clipping center.
            KaryuSmoke copy = ring.smoke[0];
            for (int i = 8; i < 16; ++i)
                copy.position[i].z = -2000;
            resetEffectQueue();
            renderKaryuSmoke(&copy, 0);
            assert(!effectCount[0]);
        }
        if (frame == 3) {
            assert(std::fabs(ring.fire[0].position[0].x - (origin.x + std::sin(0.0294f) * 6.93f + 0.125f)) < 0.001f);
            active = false;
            tick(1);
            assert(!effectCount[0] && !effectCount[1]);
            active = true;
            tick(1);
            assert(effectCount[0] == 26 && ring.life == 107);
        }
    }
    assert(lastRadius >= 400 && lastRadius < 407);
    tick();
    tick();
    assert(taskCount == 2);
    ringTask = nullptr;
    stageWind = nullptr;
    gameFlags = 0;
}

#include "kekkai.cpp"

void checkFireEffects()
{
    checkParent();
    checkTrail();
    checkCutFlash();
    checkKaryu();
    checkKekkai();
}
