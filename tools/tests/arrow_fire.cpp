#include "arrow_fire.h"
#include "model_motion.h"
#include "effect_render.h"
#include "screen.h"
#include <cassert>

extern float roll;
extern int effectRoll;

void checkArrowFire()
{
    assert(taskCount == 2);
    ModelLighting model = {};
    JointPose joints[34] = {};
    model.joints = joints;
    joints[8].world.rows[3] = {10, 20, 240, 1};
    joints[9].world.rows[3] = {30, 40, 210, 1};
    float saved = roll;
    int savedRoll = effectRoll;
    roll = 0.25f;
    effectRoll = 19;
    stageSignals = 0;
    for (int side = 0; side <= 1; ++side) {
        gameFlags = SplitScreen | (side ? Timing50Hz : 0);
        int duration = side ? 150 : 180;
        auto *fire = startArrowFire(&model, 3, side);
        assert(fire->timer == duration && taskCount == 3);
        resetEffectQueue();
        runTasks(0);
        assert(fire->phase == 1 && taskCount == 3 && !effectCount[0]);
        runTasks(0);
        assert(taskCount == 5 && fire->phase == 2 && fire->position.z == 210);
        assert(fire->fire->life[9] == 19 && fire->smoke->life[9] == 19);
        for (int view = 0; view < 2; ++view) {
            assert(effectCount[view] == 2 && effectWordCount[view] == 526);
            const EffectWord *word = EFFECT_WORDS(view);
            assert(word[1].bits == EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
            assert(word[25].bits == 0x72808080 && word[49].bits == 0x72606060);
            assert(word[26].scalar == 97.5f / 256 && word[27].scalar == 96.5f / 256);
            word += 263;
            assert(word[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
            assert(word[25].bits == 0x39101010 && word[27].scalar == 32.5f / 256);
        }
        resetEffectQueue();
        runTasks(1);
        assert(effectCount[0] == 2 && fire->timer == duration - 2 && fire->fire->life[0] == 19);
        resetEffectQueue();
        runTasks(0);
        assert(fire->position.z == (side ? 220 : 230) && fire->position.x == (side ? 10 : 30));
        assert(fire->fire->size[0] == 9.8f && fire->smoke->size[0] == 10.4f);
        assert(!fire->smoke->tile[0] && fire->fire->life[0] == 18);
        if (side) {
            model.renderFlags |= 0x400;
        } else {
            for (int i = 3; i < duration; ++i) {
                resetEffectQueue();
                runTasks(0);
            }
            assert(!fire->timer && taskCount == 5);
        }
        resetEffectQueue();
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2 && !effectCount[0]);
    }
    gameFlags = 0;
    roll = saved;
    effectRoll = savedRoll;
}
