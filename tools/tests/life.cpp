#include "effect_render.h"
#include "life_effects.h"
#include "screen.h"
#include "wind.h"
#include <cassert>

// LifeC reads three components through the vector conversion.
ApiVector4::operator float *()
{
    static float values[4];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    return values;
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(!effectCount[1]);
}

static EffectWord *packet(int i, EffectCallback draw)
{
    assert(unsigned(i) < effectCount[0]);
    auto *p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
    assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(draw));
    assert(p[3].bits == 6 && p[5].bits == 24);
    return p;
}

extern int effectRoll;

void checkLifeEffects()
{
    assert(taskCount == 2);
    effectRoll = -1;
    stageSignals = 0;
    missionFlags = 1;
    stageWind = nullptr;
    firstViewMatrix = firstProjection = {};
    firstViewMatrix.rows[3].w = firstProjection.rows[3].w = 1;
    firstViewMatrix.rows[0].x = firstViewMatrix.rows[1].y = firstViewMatrix.rows[2].z = 1;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    Vec4 origin = {0, 0, 200, 1};
    for (int variant = 0; variant < 3; ++variant) {
        bool mystic = variant == 2;
        currentStage = variant == 1 ? 6 : 9;
        auto *effect = static_cast<LifeEffect *>(mystic ? createMysticEffect(&origin, 3) : createLifeEffect(&origin));
        assert(effect && effect->life == 60 && effect->group == 17);
        assert(!mystic || effect->variant == 3);
        for (int frame = 1; frame < 30; ++frame) {
            tick();
            assert(!effect->sparks.phase[0] && effect->life == 60 - frame);
            if (mystic || frame == 1)
                assert(!effectCount[0]);
            else if (frame == 2) {
                assert(effectCount[0] == 20);
                auto *smoke = packet(0, drawTextureQuad<InverseSourceAlpha>);
                assert(smoke[25].bits == 0x1e606060 && smoke[27].scalar == 32.5f / 256);
            }
        }
        tick();
        assert(effectCount[0] == (mystic ? 40u : 60u));
        assert(effect->sparks.timer[0] == 10 && !effect->sparks.alpha[0]);
        assert(effect->sparks.size[0] == (mystic ? 30 : currentStage == 6 ? 3 : 6));
        float speed = mystic ? -3.6f : currentStage == 6 ? -0.8f : -1.6f;
        assert(absoluteValue(effect->sparks.velocity[0].y - speed) < 0.0001f);
        Wind wind = {};
        wind.velocity.x = 10;
        stageWind = &wind;
        tick();
        assert(effect->sparks.position[0].x == (mystic ? 5 : 1));
        auto *a = packet(0, drawTextureQuad<BlendOne>);
        auto *b = packet(1, drawTextureQuad<BlendOne>);
        assert(a[25].bits == (mystic ? 0x50305030u : 0x503040b0u));
        assert(b[25].bits == (mystic ? 0x50306040u : 0x502020a0u));
        assert(a[26].scalar == 64.5f / 256 && a[27].scalar == 160.5f / 256);
        tick(1);
        assert(effect->life == 29 && effect->sparks.timer[0] == 9);
        stageWind = nullptr;
        for (int frame = 32; frame <= 60; ++frame)
            tick();
        assert(effect->mode == LifeStarting && !effect->life);
        tick();
        assert(effect->mode == LifeSteady && effect->life == 20);
        for (int frame = 0; frame < 50; ++frame) {
            tick();
            assert(effectCount[0] <= 40 && !effect->smoke.alpha[0] && effect->life == 20);
        }
        setLifeMode(effect, LifeStopping);
        for (int life = 19; life >= 0; --life) {
            tick();
            assert(effect->life == life && effect->mode == LifeStopping);
        }
        tick();
        assert(!effectCount[0]);
        tick();
        assert(taskCount == 2);
    }
    createLifeEffect(&origin);
    createMysticEffect(&origin, 0);
    missionFlags = 0;
    tick();
    tick();
    assert(taskCount == 2);
}
