#include "wire_effect.h"
#include "effect_render.h"
#include "recorded_frame.h"
#include "screen.h"
#include <cassert>

extern float roll;
extern int effectRoll;
template <> void drawTextureQuads<InverseSourceAlpha>(int, unsigned) { assert(false); }

void checkWireEffects()
{
    assert(taskCount == 2);
    Actor owner = {};
    Actor *prior = playerActors[0];
    playerActors[0] = &owner;
    float saved = roll;
    int savedRoll = effectRoll;
    roll = 0.25f;
    effectRoll = 19;
    stageSignals = 0;
    gameFlags = SplitScreen;
    Vec4 origin = {20, 10, 200, 1};
    Vec4 axis = {0, 1, 0, 0};
    clearRecordedEffects();
    auto *wall = static_cast<WireCloud *>(createWireEffect(&origin, &axis, &owner.lighting));
    auto *burst = static_cast<WireCloud *>(taskHead->next);
    assert(taskCount == 4 && burst->update == updateWireBurst && wall->update == updateWireEffect);
    assert(burst->timer == 50 && wall->timer == 50 && wall->axis.y == 1);
    assert(shortEffectCount == 1 && shortEffects[0].type == 5 && !shortEffects[0].option);
    assert(shortEffects[0].value[0] == 20 && shortEffects[0].value[1] == 10 && shortEffects[0].value[2] == 200);
    for (int frame = 1; frame <= 50; ++frame) {
        resetEffectQueue();
        runTasks(0);
        assert(wall->timer == 50 - frame && burst->timer == wall->timer);
        for (int view = 0; view < 2; ++view) {
            assert(effectCount[view] == (frame < 12 ? 1 : 2));
            const EffectWord *word = EFFECT_WORDS(view);
            assert(word[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
            if (frame == 1) {
                assert(effectWordCount[view] == 503 && word[502].bits == 20);
                assert(word[25].bits == 0x13282820 && word[26].scalar == 96.5f / 256);
                assert(word[27].scalar == 32.5f / 256 && word[2].scalar == 185);
            }
            if (frame == 12) {
                assert(effectWordCount[view] == 1006 && word[1005].bits == 20);
                assert(word[503 + 25].bits == 0x13282820);
            }
        }
        if (frame == 1) {
            assert(burst->size[19] == 37.5f && burst->life[19] == 19 && !wall->phase[19]);
            assert(burst->position[0].x == 5 && burst->position[0].y == -5);
        }
        if (frame == 12) {
            assert(wall->size[0] == 112.5f && wall->life[0] == 19 && wall->position[0].y == origin.y);
            assert(burst->size[0] == 43 && burst->life[0] == 8);
            resetEffectQueue();
            runTasks(1);
            assert(wall->life[0] == 19 && burst->life[0] == 8 && effectCount[0] == 2 && effectCount[1] == 2);
        }
        if (frame == 50)
            assert(!wall->life[0] && !burst->life[0] && effectWordCount[0] == 46);
    }
    resetEffectQueue();
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2 && !effectCount[0]);
    owner.lighting.renderFlags = 0x400;
    createWireEffect(&origin, &axis, &owner.lighting);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2 && !effectCount[0]);
    clearRecordedEffects();
    playerActors[0] = prior;
    gameFlags = 0;
    roll = saved;
    effectRoll = savedRoll;
}
