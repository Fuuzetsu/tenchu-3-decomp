#include "effect_render.h"
#include "equipment.h"
#include "model_motion.h"
#include "puppet.h"
#include "recorded_frame.h"
#include "screen.h"
#include <cassert>
#include <initializer_list>

extern int online, effectRoll;

static void checkHandle()
{
    Vec4 position = {13.75f, -8.75f, 200, 1};
    online = 1;
    gameFlags = SplitScreen;
    auto *handle = static_cast<PuppetHandle *>(createHandle(&position));
    assert(handle->alternate == drawHandle && handle->group == 17);
    assert(shortEffectCount == 1 && shortEffects[0].type == 33);
    auto &saved = shortEffects[0];
    assert(saved.value[0] == 13 && saved.value[1] == -8 && saved.value[2] == 200);
    position.x = 99;
    assert(handle->position.x == 13.75f);
    for (int i = 0; i < 21; ++i) {
        resetEffectQueue();
        runTasks(0);
        assert(!effectCount[0] && !effectCount[1] && !handle->phase);
    }
    assert(handle->life == 9 && handle->size == 40);
    runTasks(1);
    assert(!effectCount[0] && handle->life == 9);
    for (unsigned i = 9; i; --i) {
        resetEffectQueue();
        runTasks(0);
        assert(effectCount[0] == 2 && effectCount[1] == 2);
        assert(handle->phase == 1 && handle->life == i - 1);
        const auto *a = EFFECT_WORDS(0);
        const auto *b = a + EFFECT_OFFSETS(0)[1];
        assert(a[3].bits == 8 && a[25].bits == ((i * 3 << 24) | 0x808080));
        assert(a[22].scalar == -b[28].scalar && a[29].scalar == b[23].scalar);
        if (i == 9) {
            assert(a[22].scalar == -32 && a[23].scalar == -36);
            assert(b[22].scalar == -40 && b[23].scalar == -44);
        }
    }
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
    clearRecordedEffects();
    gameFlags = 0;
}

void checkPuppets()
{
    assert(taskCount == 2);
    Actor actors[11] = {};
    Actor &owner = actors[0];
    ActorType type = {};
    JointPose joints[34] = {};
    joints[11].world.rows[3] = {13, 30, 200, 1};
    for (Actor &actor : actors) {
        actor.type = &type;
        actor.health = 60;
        actor.lighting.joints = joints;
    }
    Actor *previous = playerActors[0];
    playerActors[0] = &owner;
    clearRecordedEffects();
    gameFlags = SplitScreen;
    stageSignals = 0;
    int savedRoll = effectRoll;
    effectRoll = 15;
    PuppetManager *manager = initPuppets();
    for (int immune : {13, 14, 40, 42, 43, 53, 54}) {
        type.appearance = immune;
        applyTimedEffect(&owner, 17, 120, 2, &actors[1]);
        assert(taskCount == 3 && !owner.effectFlags && !owner.effectTimer);
    }
    type.appearance = 1;
    applyTimedEffect(&owner, 17, 120, 2, &actors[1]);
    auto *effect = manager->effects[0];
    assert(taskCount == 4 && manager->occupied[0] && effect->duration == &owner.effectTimer);
    assert(owner.effectTimer == 1140 && owner.effectDelay == 120 && owner.effectFlags == 2 && !owner.effectSource);
    assert(longEffectCount == 1 && longEffects[0].type == 32 && !longEffects[0].option);
    assert(longEffects[0].value[3] == 1140);
    gameFlags |= Timing50Hz;
    applyTimedEffect(&owner, 17, 120, 1, &actors[1]);
    assert(effect == manager->effects[0] && longEffectCount == 1 && effect->life == 950);
    assert(owner.effectDelay == 100 && owner.effectFlags == 3);
    resetEffectQueue();
    runTasks(0);
    assert(effect->center.x == 13 && effect->center.y == 10 && effect->life == 949);
    assert(effect->phase[0] == 1 && effect->timer[0] == 15);
    resetEffectQueue();
    runTasks(0);
    assert(effectCount[0] == 8 && effectCount[1] == 8 && effect->alpha[0] == 30);
    assert(EFFECT_WORDS(0)[25].bits == 0x1e4e9450 && EFFECT_WORDS(1)[26].scalar == 128.5f/256);
    resetEffectQueue();
    runTasks(1);
    assert(effectCount[1] == 8 && effect->timer[0] == 14 && effect->life == 948);
    owner.health = 0;
    resetEffectQueue();
    runTasks(0);
    assert(effect->defeated && effect->life == 29);
    online = 0;
    for (int i = 1; i <= 10; ++i) {
        actors[i].playerIndex = 2;
        applyTimedEffect(&actors[i], 2, 12, 1, &actors[i - 1]);
        assert(actors[i].effectSource == &actors[i - 1]);
    }
    assert(taskCount == 13 && manager->effects[9]->model == &actors[9].lighting);
    effect->life = 1;
    actors[1].effectTimer = 0;
    resetEffectQueue();
    runTasks(0);
    assert(!manager->occupied[0] && !effect->life);
    assert(!(manager->effects[1]->taskFlags & TaskActive));
    assert(attachPuppet(&owner.lighting, &owner.health, &owner.effectTimer) == manager->effects[0]);
    stageSignals = 1;
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2 && !puppetManager);
    clearRecordedEffects();
    stageSignals = gameFlags = 0;
    online = 1;
    checkHandle();
    effectRoll = savedRoll;
    playerActors[0] = previous;
}
