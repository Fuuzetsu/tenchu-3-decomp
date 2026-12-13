#include "effect_render.h"
#include "hadou.h"
#include "recorded_frame.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll;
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

static void checkHost()
{
    Vec4 source = {0, 0, 300, 1};
    setTestSessionHost(true);
    recordedEffectMask = 1;
    clearRecordedEffects();
    auto *effect = static_cast<Hadou *>(createHadou(&source));
    assert(effect->id == 1 && recordedEffectMask == 3 && shortEffectCount == 1);
    assert(shortEffects[0].type == 60 && shortEffects[0].option == 1 && shortEffects[0].value[2] == 300);
    tick(1);
    assert(!effectCount[0] && !effectCount[1] && shortEffectCount == 1);
    tick();
    assert(effect->core.radius == 6 && effect->halo.radius == 10 && effect->arcs.life[0] == 2);
    assert(effect->arcs.width[2][0] == 0.2f && effect->arcs.width[2][4] == 0.85f);
    for (int view = 0; view < 2; ++view) {
        assert(effectCount[view] == 16);
        assert(packet(view, 0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        assert(packet(view, 0)[25].bits == 0x0a6e80b2);
        assert(packet(view, 4)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        assert(packet(view, 4)[25].bits == 0x1e000000);
        assert(packet(view, 8)[25].bits == 0x506280b2 && packet(view, 12)[25].bits == 0x04788a80);
        assert(packet(view, 8)[22 + 7 * 24].bits == 7 && packet(view, 12)[22 + 8 * 24].bits == 8);
    }
    assert(packet(0, 3)[20].scalar == 292.5f && packet(1, 3)[18].scalar == 7.5f);
    source.x = 12.5f;
    tick();
    assert(effect->center.x == 12.5f && effect->arcs.point[0][0].x == 12.5f);
    assert(shortEffectCount == 3 && shortEffects[2].type == 61 && shortEffects[2].value[0] == 12);
    tick();
    assert(!effect->arcs.life[3] && effectCount[1] == 12);
    tick();
    assert(effect->arcs.delay[0] == 5 && effectCount[1] == 8);
    source.x += 20;
    tick();
    assert(effect->arcs.delay[0] == 4 && effect->arcs.point[0][0].x == 32.5f);
    for (int i = 5; i < 31; ++i)
        tick();
    assert(effect->life == 30 && effect->core.phase == 2 && effect->halo.phase == 2);
    assert(effect->core.timer == 0 && effect->halo.timer == 10);
    assert(effect->halo.alpha == 100 && effect->core.alpha == 210);
    clearRecordedEffects();
    float before = effect->radius;
    tick();
    assert(effect->core.radius > 24 && effect->halo.radius < 40 && effect->radius == before);
    releaseHadou(effect);
    assert(recordedEffectMask == 1 && shortEffects[1].type == 62 && shortEffects[1].option == 1);
    source.x += 50;
    tick();
    assert(effect->life == 29 && effect->radius > before && effect->center.x == 32.5f);
    assert(shortEffectCount == 2 && effect->core.phase == 3 && effect->halo.phase == 3);
    tick(1);
    assert(effect->life == 29 && effect->core.alpha == 210);
    tick();
    assert(effect->core.alpha == 198 && effect->halo.alpha == 94);
    for (int i = 2; i < 32; ++i)
        tick();
    assert(taskCount == 2 && shortEffectCount == 2);
}

static void checkPlayback()
{
    Vec4 source = {10, 0, 300, 1};
    setTestSessionHost(false);
    clearRecordedEffects();
    recordedEffectId = 4;
    recordedTimers[4] = 1;
    auto *effect = static_cast<Hadou *>(createHadou(&source));
    assert(effect->id == 4);
    source.x = 90;
    tick();
    assert(effect->center.x == 90 && effect->life == 30);
    recordedTimers[4] = 0;
    source.x = 200;
    tick();
    assert(effect->released && effect->center.x == 90 && effect->life == 29);
    assert(!shortEffectCount && !longEffectCount);
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

void checkHadou()
{
    int session = online, savedRoll = effectRoll, timer = recordedTimers[4];
    auto mask = recordedEffectMask;
    auto id = recordedEffectId;
    auto unit = roll;
    auto *oldFront = primaryCamera, *oldBack = secondaryCamera;
    Camera front = {}, back = {};
    primaryCamera = &front;
    secondaryCamera = &back;
    back.eye = {300, 0, 300, 1};
    auto first = firstProjection, second = secondProjection;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    gameFlags = SplitScreen;
    online = 1;
    effectRoll = -1;
    roll = 0.5f;
    checkHost();
    checkPlayback();
    gameFlags = 0;
    recordedTimers[4] = timer;
    recordedEffectMask = mask;
    recordedEffectId = id;
    effectRoll = savedRoll;
    roll = unit;
    online = session;
    primaryCamera = oldFront;
    secondaryCamera = oldBack;
    firstProjection = first;
    secondProjection = second;
}
