#include "blood_effects.h"
#include "effect_surface.h"
#include "effect_render.h"
#include "recorded_frame.h"
#include "screen.h"
#include "settings.h"
#include "stage_props.h"
#include <cassert>

void setTestPositionActive(bool value);

static void ground()
{
    Vec4 position = {0, 1, 200, 1}, normal = {};
    float y = 0;
    assert(!findEffectGround(&y, 0, 1, 200) && y == 100);
    assert(!findEffectSlope(&y, 0, 1, 200, &normal) && y == 100 && normal.y);
    assert(!traceEffectGround(&y, 0, 1, 200, &normal) && y == 100 && normal.y);
    assert(effectClearance(&position, 1) == 100);
    position.y = 15;
    assert(traceEffectGround(&y, 0, 15, 200, &normal) && y == 13 && normal.y == -1 && normal.w == 1);
    assert(effectClearance(&position, 1) == 10);
}

static void tick(unsigned count, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == count);
    assert(effectCount[1] == ((gameFlags & SplitScreen) ? count : 0));
}

static void stains()
{
    Vec4 position = {0, 15, 200, 1};
    clearRecordedEffects();
    gameFlags = SplitScreen;
    regionalEffectMode = 4;
    assert(!bloodEffectMode() && !createDeathEffect(&position));
    regionalEffectMode = 3;
    assert(bloodEffectMode() == 2 && !createDeathEffect(&position));
    assert(!shortEffectCount);
    regionalEffectMode = 0;
    assert(bloodEffectMode() == 1 && !createDeathEffect(&position));
    assert(shortEffectCount == 1 && shortEffects[0].type == 1 && taskCount == 2);

    gameFlags = stageSignals = missionFlags = stageLayout = 0;
    currentStage = 5;
    setTestPositionActive(true);
    auto *effect = static_cast<DeathEffect *>(createDeathEffect(&position));
    assert(effect && effect->life == 2600 && shortEffectCount == 2 && !longEffectCount);
    tick(5);
    for (int i = 0; i < 5; ++i) {
        assert(effect->center[i].y == 8 && effect->radius[i] == 18);
        auto *p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
        assert(p[0].bits == 46 && p[3].bits == 2);
        assert(p[1].bits == (i < 3 ? EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>)
                                  : EFFECT_ADDRESS(subtractTextureQuad)));
        assert(p[25].bits == (i < 3 ? 0xc8301414u : 0xc8142323u));
        assert(p[27].scalar == 0.875f && p[45].scalar == 1);
    }
    setTestPositionActive(false);
    tick(0, 1);
    setTestPositionActive(true);
    currentStage = 2;
    missionFlags = 1;
    tick(0, 1);
    currentStage = 9;
    stageLayout = 1;
    stageEventIndex = 3;
    tick(0, 1);
    stageEventIndex = 2;
    gameFlags = SplitScreen;
    tick(5, 1);
    assert(effect->life == 2599 && effect->expanding == 30);
    gameFlags = 0;
    tick(5);
    assert(effect->radius[0] == 20.5f && effect->expanding == 29);
    for (int i = 0; i < 29; ++i)
        tick(5);
    assert(!effect->expanding);
    float radius = effect->radius[0];
    for (int i = 2569; i > 0; --i) {
        tick(5);
        assert(effect->life == i-1 && effect->radius[0] == radius);
        assert(effect->alpha == (i < 100 ? i : 100));
    }
    tick(0);
    tick(0);
    assert(taskCount == 2);

    currentStage = 0;
    stageLayout = 2;
    startDeathEffect(&position);
    tick(5);
    effect = static_cast<DeathEffect *>(taskHead->next);
    assert(effect->center[0].y == 15 && effect->normal[0].y == 1);
    stageSignals = EndStage;
    tick(0);
    tick(0);
    assert(taskCount == 2);
    setTestPositionActive(false);
    missionFlags = stageSignals = stageLayout = stageEventIndex = 0;
}

void checkBloodEffects()
{
    ground();
    stains();
}
