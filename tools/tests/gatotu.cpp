#include "effect_render.h"
#include "gatotu.h"
#include "screen.h"
#include "view.h"
#include "wind.h"
#include "wire_effect.h"
#include <cassert>

extern int online, effectRoll;
extern float roll;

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
    assert(taskCount == 2 && !gatotuSlots[0] && !gatotuSlots[1]);
}

static const EffectWord *packet(unsigned screen, unsigned i)
{
    assert(i < effectCount[screen]);
    return EFFECT_WORDS(screen) + EFFECT_OFFSETS(screen)[i];
}

static void fullCharge(Actor *actor)
{
    auto *parent = createGatotu(actor, 2);
    auto *charge = static_cast<GatotuCharge *>(taskHead->next);
    assert(parent == gatotuSlots[0] && charge->release == &parent->phase && charge->life == 20);
    tick();
    assert(charge->tip.x == 0 && charge->base.x == -50 && charge->glow.radius == 30.2f);
    assert(charge->smoke.velocity[0].y == -2.5f && charge->smoke.timer[0] == 10);
    assert(charge->sparks.radius[0] == 27 && charge->sparks.alpha[9] == 66);
    for (unsigned v = 0; v < 2; ++v) {
        assert(effectCount[v] == 43 && packet(v, 0)[3].bits == 6);
        assert(packet(v, 0)[25].bits == 0x28151214);
        assert(packet(v, 32)[25].bits == 0x28474446 && packet(v, 33)[25].bits == 0x42474446);
    }
    Wind wind = {};
    wind.velocity.x = 4;
    stageWind = &wind;
    tick();
    stageWind = nullptr;
    assert(charge->smoke.position[0].x == -11 && charge->smoke.timer[0] == 9);
    for (int i = 2; i < 120; ++i)
        tick();
    assert(!parent->phase && !parent->chargeTime && charge->smoke.age == 35);
    tick(1);
    assert(!parent->phase && taskCount == 4);
    tick();
    assert(parent->phase == 1 && parent->fullCharge && taskCount == 5);
    auto *release = static_cast<GatotuRelease *>(taskHead->next);
    assert(release->update == updateGatotuRelease && release->life == 30 && release->fullCharge);
    tick();
    assert(release->flash.alpha == 8 && release->flash.radius == 45 && charge->life == 19);
    for (int i = 1; i < 15; ++i)
        tick();
    assert(taskCount == 7 && release->life == 15 && release->fan.points[1].x == -100);
    assert(charge->glow.alpha == 10 && release->beam.end.x == 50 && release->beam.alpha == 128);
    for (unsigned v = 0; v < 2; ++v) {
        auto *fan = packet(v, 0);
        assert(fan[1].bits == EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
        assert(fan[24].bits == 0x80ffffff && fan[25].scalar == 165 + 320 * v && fan[26].scalar == 245);
        assert(fan[39].bits == 3 && packet(v, 2)[3].bits == 8 && packet(v, 2)[25].bits == 0x80808080);
    }
    online = 1;
    resetEffectQueue();
    drawGatotuRelease(release);
    assert(packet(0, 0)[25].scalar == 325 && packet(1, 0)[25].scalar == 325);
    online = 0;
    roll = 0.25f;
    for (int i = 0; i < 10; ++i)
        tick();
    assert(release->life == 5 && release->beam.end.x == 90 && release->beam.alpha == 100);
    assert(taskCount == 10 && taskHead->next->update == updateWireBurst);
    for (int i = 0; i < 12; ++i)
        tick();
    assert(!gatotuSlots[0] && taskCount == 8);
    stop();
}

static void earlyRelease(Actor *actor)
{
    auto *parent = createGatotu(actor, 1);
    tick();
    releaseGatotu(1);
    releaseGatotu(1);
    assert(taskCount == 5 && parent->phase == 1);
    auto *release = static_cast<GatotuRelease *>(taskHead->next);
    for (int i = 0; i < 15; ++i)
        tick();
    assert(!release->fullCharge && release->fan.phase && !release->beam.phase);
    stop();
    parent = createGatotu(actor, 2);
    cancelGatotu(2);
    tick();
    assert(taskCount == 4 && parent->phase == 2 && !parent->life);
    tick();
    assert(!gatotuSlots[0]);
    stop();
}

void checkGatotu()
{
    Actor actor = {};
    EquipmentAttachment item = {};
    actor.attachment = &item;
    actor.lighting.position = {0, 0, 200, 1};
    item.trail[7][0] = {-50, 0, 200, 1};
    item.trail[7][1] = {0, 0, 200, 1};
    auto first = firstProjection, second = secondProjection;
    int savedRoll = effectRoll, session = online;
    float unit = roll;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    gameFlags = SplitScreen;
    online = 0;
    effectRoll = -1;
    roll = 0.5f;
    fullCharge(&actor);
    gameFlags = 0;
    earlyRelease(&actor);
    firstProjection = first;
    secondProjection = second;
    online = session;
    roll = unit;
    effectRoll = savedRoll;
}
