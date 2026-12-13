#include "paired_effect.h"
#include "effect_render.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll, effectViewIndex;
extern float roll;
template <> void drawOrthoColor<InverseSourceAlpha>(int, unsigned) { assert(false); }
template <> void drawOrthoTexture<BlendOne>(int, unsigned) { assert(false); }
template <> void drawOrthoTexture<InverseSourceAlpha>(int, unsigned) { assert(false); }

static void checkLayer(int view, unsigned count, int scroll, bool fullWidth = false)
{
    const EffectWord *base = EFFECT_WORDS(view);
    assert(effectCount[view] == count + 2);
    float left = online || fullWidth ? 0 : view * 320;
    float right = online || fullWidth ? 640 : (view + 1) * 320;
    assert(base[0].bits == 41 && base[1].bits == EFFECT_ADDRESS(drawOrthoColor<InverseSourceAlpha>));
    assert(base[21].scalar == left && base[26].scalar == right);
    assert(base[25].bits == 0xff000000);
    for (unsigned i = 0; i < count; ++i) {
        const EffectWord *p = base + 41 + 50 * i;
        assert(p[1].bits == EFFECT_ADDRESS(drawOrthoTexture<BlendOne>) && p[3].bits == 6);
        assert(p[27].scalar == 64.5f / 256 && p[28].scalar == 32.5f / 256);
    }
    const EffectWord *overlay = base + 41 + 50 * count;
    assert(overlay[1].bits == EFFECT_ADDRESS(drawOrthoTexture<InverseSourceAlpha>));
    assert(overlay[3].bits == 244 && overlay[26].bits == 0x80606060);
    assert(overlay[22].scalar == left && overlay[29].scalar == right);
    assert(overlay[27].scalar == view * 0.5f - scroll / 640.0f);
    assert(overlay[34].scalar == (view + 1) * 0.5f - scroll / 640.0f);
}

void checkJointEffect()
{
    JointScene scene = {};
    stageActors.jointSceneActive = 1;
    int savedRoll = effectRoll, savedView = effectViewIndex;
    float savedUnit = roll;
    effectRoll = -1;
    roll = 0.5f;
    startJointEffect(&scene, 0);
    auto *mist = static_cast<PlayerJointEffect *>(taskHead->next);
    assert(taskCount == 3 && mist->scene == &scene && !mist->phase[99]);
    resetEffectQueue();
    runTasks(0);
    assert(mist->phase[99] == 1 && mist->life[99] == 30 && !mist->alpha[99]);
    assert(mist->x[0] == 320 && mist->y[0] == 274 && mist->size[0] == 200);
    for (int view = 0; view < 2; ++view)
        checkLayer(view, 50, 1);
    mist->x[0] = 50;
    mist->x[49] = 590;
    mist->x[99] = 50;
    for (int frame = 2; frame <= 4; ++frame) {
        resetEffectQueue();
        runTasks(0);
    }
    assert(mist->alpha[99] == 3 && mist->life[99] == 27);
    assert(std::fabs(mist->y[99] - 273.19f) < 0.0001f);
    for (int view = 0; view < 2; ++view) {
        checkLayer(view, 50, 4);
        assert(EFFECT_WORDS(view)[41 + 26].bits == 0x01404040);
    }
    online = 0;
    resetEffectQueue();
    runTasks(1);
    assert(mist->frame == 4);
    checkLayer(0, 49, 4);
    checkLayer(1, 49, 4);
    mist->scroll = 639;
    mist->life[99] = 0;
    mist->alpha[99] = 1;
    mist->x[49] = 690;
    resetEffectQueue();
    runTasks(0);
    assert(!mist->phase[49] && !mist->alpha[99] && mist->phase[99] == 1);
    resetEffectQueue();
    runTasks(0);
    assert(mist->scroll == 640 && mist->x[49] == 320 && !mist->phase[99]);
    checkLayer(0, 50, 640);
    checkLayer(1, 49, 640);
    stageActors.jointSceneActive = 0;
    resetEffectQueue();
    runTasks(1);
    runTasks(0);
    assert(taskCount == 2 && !effectCount[0] && !effectCount[1]);
    // Joint playback draws the whole of view one even with no online session.
    resetJointPlaybackMist();
    auto &playback = jointPlaybackMist;
    updateJointPlaybackMist();
    assert(!effectCount[0] && effectViewIndex == 1 && playback.frame == 1);
    checkLayer(1, 50, 1, true);
    assert(playback.phase[49] == 1 && !playback.phase[50]);
    playback.scroll = 640;
    playback.x[49] = 50;
    playback.alpha[99] = 12;
    resetEffectQueue();
    updateJointPlaybackMist();
    checkLayer(1, 50, 640, true);
    assert(playback.alpha[49] == 1 && playback.alpha[99] == 12);
    resetJointPlaybackMist();
    assert(!playback.frame && !playback.phase[49] && !playback.alpha[99]);
    resetEffectQueue();
    online = 1;
    roll = savedUnit;
    effectRoll = savedRoll;
    effectViewIndex = savedView;
}
