#include "cut_wave.h"
#include "effect_render.h"
#include "recorded_frame.h"
#include "replay_effects.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll, legacyDraws, legacyReleases, testLegacyFile;
extern float roll;
extern unsigned unitDraws;
extern ModelLighting *testLegacyModel;
void setTestSessionHost(bool value);
template <> void drawSolidFace<TriangleList, InverseSourceAlpha>(int, unsigned) { assert(false); }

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

static void wave()
{
    Vec4 center = {0, 0, 200, 1};
    auto *wave = static_cast<CutWave *>(createCutWave(&center));
    tick();
    assert(wave->life == 69 && wave->columns.velocity[0].y == -21 && wave->chips.velocity[0].y == -6);
    assert(effectCount[0] == 96 && effectCount[1] == 96);
    assert(packet(0, 64)[23].scalar == 303);
    unsigned before = unitDraws;
    roll = 0.25f;
    tick(1);
    assert(unitDraws - before == 32 * 3 * 3 * 2 && wave->life == 69);
    assert(packet(0, 64)[23].scalar == 302.5f);
    roll = 0.5f;
    tick();
    assert(wave->columns.base[0].y == 50 && std::abs(wave->columns.position[0].y - 25.6f) < 0.0001f);
    assert(wave->columns.size[63] == 72 && wave->chips.position[0].z == 302);
    assert(packet(1, 0)[25].bits == 0x640a000a && packet(1, 1)[25].bits == 0x64202020);
    assert(packet(0, 64)[24].bits == 0x96101010 && packet(0, 64)[28].bits == 0x96000000);
    for (int i = 2; i < 27; ++i)
        tick();
    assert(wave->columns.phase[0] == 1 && !wave->chips.phase[0] && !effectCount[0]);
    tick();
    assert(effectCount[0] == 32 && effectCount[1] == 32);
    for (int i = 28; i < 72; ++i)
        tick();
    assert(taskCount == 2);
}

static void rock()
{
    Vec4 center = {7, 10, 200, 1};
    legacyDraws = legacyReleases = 0;
    testLegacyFile = 68;
    setTestSessionHost(true);
    online = 1;
    clearRecordedEffects();
    auto *rock = static_cast<RisingRock *>(createRock(&center));
    testLegacyModel = &rock->model;
    assert(shortEffectCount == 1 && shortEffects[0].type == 96 && shortEffects[0].value[0] == 7);
    tick();
    assert(rock->phase == 1 && rock->timer == 5 && testLegacyModel->position.y == 210);
    assert(effectCount[0] == 40 && effectCount[1] == 0);
    for (int i = 1; i < 7; ++i)
        tick();
    assert(rock->phase == 2 && rock->timer == 9 && testLegacyModel->position.y == 210);
    for (int i = 0; i < 10; ++i)
        tick();
    assert(rock->phase == 3 && rock->timer == 20 && testLegacyModel->position.y == 10);
    for (int i = 0; i < 21; ++i)
        tick();
    assert(rock->phase == 4 && testLegacyModel->position.y == 10);
    tick();
    assert(testLegacyModel->position.y == 15 && legacyDraws == 39);
    for (int i = 39; i < 90; ++i)
        tick();
    assert(!rock->life && legacyDraws == 90 && !legacyReleases);
    tick();
    assert(rock->phase == 101 && !legacyReleases);
    tick();
    assert(legacyReleases == 1);
    testLegacyModel = nullptr;
    tick();
    assert(taskCount == 2);
    clearRecordedEffects();
    setTestSessionHost(false);
}

void checkCutWave()
{
    auto first = firstProjection, second = secondProjection;
    int session = online, savedRoll = effectRoll;
    float unit = roll;
    roll = 0.5f;
    effectRoll = -1;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    secondProjection.rows[3].x = 2;
    gameFlags = SplitScreen;
    wave();
    rock();
    gameFlags = 0;
    roll = unit;
    effectRoll = savedRoll;
    online = session;
    firstProjection = first;
    secondProjection = second;
}
