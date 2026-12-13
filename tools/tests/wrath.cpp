#include "effect_render.h"
#include "recorded_frame.h"
#include "screen.h"
#include "sky_render.h"
#include "view.h"
#include "wrath.h"
#include <cassert>

template <> void drawTextureQuads<BlendOne>(int, unsigned) { assert(false); }

static EffectWord *packet(int view, unsigned index)
{
    assert(index < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
}

static void lightning(unsigned index, unsigned quads)
{
    auto p = packet(1, index);
    assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
    assert(p[0].bits == 23 + 24*quads && p[p[0].bits - 1].bits == quads);
}

static void tick(int first, int second)
{
    resetEffectQueue();
    clearDynamicLights();
    runTasks(0);
    assert(effectCount[0] == unsigned(first) && effectCount[1] == unsigned(second));
}

static void firstFrame(Wrath *cast)
{
    assert(dynamicLightCount == 1 && lights[48].radius == 500 && lights[48].color.x == 0.625f);
    assert(lights[48].color.z == 1 && cast->glow.position[2].z == 215);
    assert(cast->glow.alpha == 40 && cast->radius == 20);
    // Both smoke batches initially go to view zero, but the two
    // projection scales still affect their respective heights.
    for (int i = 0; i < 60; ++i) {
        auto p = packet(0, i);
        assert(p[1].bits == (i % 2 ? EFFECT_ADDRESS(subtractTextureQuad)
                                   : EFFECT_ADDRESS(drawTextureQuad<BlendOne>)));
        assert(p[23].scalar == (i < 30 ? -125 : -62.5f));
    }
    assert(packet(1, 0)[25].bits == 0x28505080);
    for (int i = 0; i < 10; ++i) {
        lightning(1+i, 9);
        lightning(11+i, 10);
        auto p = packet(1, 1+i);
        assert(p[23].scalar == -3.5f && p[25].bits == 0x64505080);
        assert(p[37].bits == 0x5a505080 && packet(1, 11+i)[25].bits == 0x06505080);
    }
    for (int i = 0; i < 4; ++i) {
        lightning(21+i, 11);
        lightning(25+i, 12);
        auto p = packet(1, 21+i);
        assert(p[22].scalar == -6 && p[28].scalar == 6 && p[25].bits == 0xf0505080);
    }
    for (int i = 0; i < 6; ++i)
        assert(cast->sparks.phase[i] == 1);
    for (int i = 0; i < 5; ++i)
        assert(packet(1, 29+i)[3].bits == 2);
    for (int i = 0; i < 4; ++i) {
        assert(cast->planes.radius[i] == 5);
        assert(packet(1, 34+i)[3].bits == 8);
        assert(packet(1, 34+i)[25].bits == (i < 2 ? 0x62808080 : 0xc8808080));
    }
}

void checkWrath()
{
    static Actor player;
    Camera front = {}, back = {};
    front.eye.z = 100;
    back.eye.z = 300;
    Camera *savedPrimary = primaryCamera, *savedSecondary = secondaryCamera;
    Actor *previous = playerActors[1];
    playerActors[1] = &player;
    player.lighting.position = {0, 0, 200, 1};
    auto *model = &player.lighting;
    primaryCamera = &front;
    secondaryCamera = &back;
    gameFlags = SplitScreen;
    clearRecordedEffects();
    assert(createWrathOfHeaven(model, 0, 0));
    assert(createWrathOfHeaven(model, 1, 0));
    assert(!createWrathOfHeaven(model, 0, 0));
    assert(wrathCount == 2 && taskCount == 6);
    assert(longEffectCount == 2 && !shortEffectCount);
    for (int i = 0; i < 2; ++i)
        assert(longEffects[i].type == 40 && longEffects[i].option == 1 && longEffects[i].value[3] == i);
    stageSignals = EndStage;
    tick(0, 0);
    tick(0, 0);
    assert(!wrathCount && taskCount == 2);

    stageSignals = 0;
    viewports[0].scaleY = 1;
    viewports[1].scaleY = 0.5f;
    effectViewIndex = 0;
    auto cast = static_cast<Wrath *>(createWrathOfHeaven(model, 1, 0));
    auto smoke = static_cast<WrathSmoke *>(taskHead->next);
    assert(smoke->next == cast && cast->life == 50 && smoke->life == 60);
    tick(98, 38);
    firstFrame(cast);
    for (int i = 2; i <= 50; ++i) {
        int mainCount = i <= 13 ? 38 : i <= 20 ? 30 : i <= 25 ? 9 : 7;
        tick(mainCount, mainCount + (i <= 20 ? 60 : 0));
        assert(cast->life == 50-i && cast->radius == (i < 10 ? i*20 : 200));
        assert(smoke->life == 60-i && smoke->emission == 50-i);
        if (i == 2) {
            assert(packet(1, 0)[25].bits == 0x14828278);
            assert(packet(1, 30)[23].scalar == -62.25f);
        }
    }
    tick(0, 0);
    assert(!wrathCount && smoke->life == 9);
    tick(0, 0);
    assert(taskCount == 3);
    for (int i = 53; i <= 62; ++i)
        tick(0, 0);
    assert(taskCount == 2);
    playerActors[1] = previous;
    primaryCamera = savedPrimary;
    secondaryCamera = savedSecondary;
    gameFlags = effectViewIndex = 0;
}
