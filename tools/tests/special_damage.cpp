#include "special_damage.h"
#include "damage_contact.h"
#include "effect_render.h"
#include "mission_event.h"
#include "model_motion.h"
#include "recorded_frame.h"
#include "screen.h"
#include <cassert>
#include <cmath>

extern float roll;
extern int effectRoll;

static void checkLightningFrame(unsigned count, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == count);
    assert(effectCount[1] == ((gameFlags & SplitScreen) ? count : 0));
}

void checkSpecialDamage()
{
    assert(taskCount == 2);
    Actor owner = {};
    Actor *prior = playerActors[0];
    playerActors[0] = &owner;
    JointPose joints[34] = {};
    joints[20].world.rows[3] = {20, 10, 200, 1};
    joints[19].world.rows[3] = {19, 10, 200, 1};
    owner.lighting.joints = joints;
    int savedEffectRoll = effectRoll;
    float savedRoll = roll;
    roll = 0.5f;
    effectRoll = -1;
    stageSignals = 0;
    gameFlags = SplitScreen;
    clearRecordedEffects();
    auto *effect = static_cast<SpecialDamage *>(startBreathHitEffect(&owner.lighting, 7));
    assert(effect && effect->joint[0] == 20 && effect->color == 0x4e3214);
    assert(longEffectCount == 1 && longEffects[0].type == 11 && !longEffects[0].option);
    assert(longEffects[0].value[3] == 1 && longEffects[0].value[4] == 7);
    checkLightningFrame(57);
    assert(effect->life[0] == 4 && effect->joint[0] == 19 && effect->center[0].x == 20);
    assert(effect->point[0][0].z == 222 && effect->time == 6);
    assert(std::fabs(effect->width[0][1] - 1.7f) < 0.00001f);
    for (int view = 0; view < 2; ++view) {
        auto *arc = EFFECT_WORDS(view);
        auto *light = arc + 27 * 46;
        assert(arc[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        assert(arc[25].bits == 0xc814324e && arc[37].bits == 0xb414324e);
        assert(arc[26].scalar == 64.5f / 256 && arc[27].scalar == 144.5f / 256);
        assert(light[25].bits == 0x0414324e && light[22].scalar == -30);
        assert(light[18].scalar == 20 && light[20].scalar == 222);
    }
    checkLightningFrame(57, 1);
    assert(effect->time == 6 && effect->center[0].x == 20);
    checkLightningFrame(57);
    assert(effect->center[0].x == 19 && effect->point[0][0].x == 19);
    checkLightningFrame(57);
    checkLightningFrame(57);
    checkLightningFrame(0);
    assert(!effect->life[0] && effect->phase[0]);
    checkLightningFrame(0);
    assert(!effect->phase[0] && effect->delay[0] == 30);
    checkLightningFrame(0);
    assert(!effect->time && effect->delay[0] == 29);
    checkLightningFrame(0);
    checkLightningFrame(0);
    assert(taskCount == 2);

    short savedCut = eventCut;
    gameFlags = 0;
    for (int sparks = 0; sparks <= 1; ++sparks) {
        auto *cut = sparks ? startCutSparks(&owner.lighting) : startCutLightning(&owner.lighting);
        effect = static_cast<SpecialDamage *>(taskHead->next);
        assert(taskCount == 4 && effect->next == cut && effect->time == 100);
        assert(effect->color == (sparks ? 0x4b5a9bu : 0xb2806eu));
        assert(effect->scale == (sparks ? 3 : 5));
        checkLightningFrame(57);
        ++eventCut;
        checkLightningFrame(57);
        assert(!effect->time);
        checkLightningFrame(0);
        checkLightningFrame(0);
        assert(taskCount == 2);
    }
    eventCut = savedCut;
    assert(createSpecialDamage(&owner.lighting, 3, 5));
    owner.lighting.renderFlags |= 0x400;
    checkLightningFrame(0);
    checkLightningFrame(0);
    assert(taskCount == 2);
    playerActors[0] = prior;
    effectRoll = savedEffectRoll;
    roll = savedRoll;
    clearRecordedEffects();
}
