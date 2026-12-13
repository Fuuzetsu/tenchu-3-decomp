#include "actor_animation.h"
#include "body_list.h"
#include "effect_render.h"
#include "fire_breath.h"
#include "model_motion.h"
#include "screen.h"
#include "view.h"
#include <cassert>

AnimationChange actorAnimationChanges[12];
static int blend;

int blendModelAnimation(ModelLighting *, int, unsigned, int frames)
{
    blend = frames;
    return 1;
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(!effectCount[1]);
}

static void checkSlots(ModelLighting *model)
{
    assert(!fireBreaths && !createFireBreath(model, 2));
    startFireBreathManager();
    for (int i = 0; i < 5; ++i) {
        auto *fire = createFireBreath(model, 2);
        assert(fire && fire->slot == i && fire->life == 42);
    }
    assert(!createFireBreath(model, 2));
    tick();
    assert(effectCount[0] == 300);
    auto *fire = &fireBreaths->breath[2];
    assert(fire->position[0].z == 492 && fire->velocity[0].z == -8);
    assert(fire->alpha[0] == 80 && fire->alpha[30] == 40);
    auto *p = EFFECT_WORDS(0);
    assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(p[25].bits == 0x50703010 && p[27].scalar == 160.5f / 256);
    auto *smoke = p + EFFECT_OFFSETS(0)[30];
    assert(smoke[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(smoke[25].bits == 0x28707070 && smoke[27].scalar == 64.5f / 256);
    auto *ash = p + EFFECT_OFFSETS(0)[45];
    assert(ash[25].bits == 0x28484040 && ash[27].scalar == 224.5f / 256);
    gameFlags = SplitScreen;
    tick(1);
    assert(effectCount[0] == 600 && fire->timer[0] == 20);
    gameFlags = 0;
    stopFireBreath(fire);
    for (int i = 0; i < 40; ++i) {
        tick();
        assert(fire->life == 39 - i && fireBreaths->active[2]);
        if (i == 1)
            assert(fire->alpha[0] == 75 && fire->alpha[30] == 37);
    }
    assert(!createFireBreath(model, 2));
    tick();
    assert(!fireBreaths->active[2] && createFireBreath(model, 2) == fire);
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(!fireBreaths && taskCount == 2);
}

static void checkAction(Actor &actor, int &sound, bool pal)
{
    ActorType type = {};
    ActorAnimation motions[122] = {};
    ActorAction actions[4] = {};
    ActionBlend blends[72] = {};
    blends[71] = {9, 7};
    type.actions = actions;
    actor.type = &type;
    actor.animations = motions;
    actor.actionBlends = blends;
    actor.stagePosition = {30, 40, 50, 1};
    actor.combatFlags = pal ? 0x8000 : 0;
    actor.flags = 0;
    actor.phase = 0;
    actor.action = 71;
    gameFlags = pal ? Timing50Hz : 0;
    int duration = pal ? 98 : 118;
    int interval = pal ? 13 : 16;
    int first = pal ? 34 : 41;
    int stop = pal ? 12 : 15;
    int hold = (pal ? 100 : 120) - first;
    int speed = pal ? 12 : 10;
    int steps = (200 + speed - 1) / speed + 1;
    sound = 0;
    startFireBreathManager();
    fireBreathAction(&actor);
    assert(actor.phase == 1 && actor.animation == 119 && blend == 10);
    assert((actor.flags & AnchorsSet) && (actor.combatFlags & 0x30000) == 0x30000);
    actor.lighting.frame = first - 1;
    fireBreathAction(&actor);
    assert(!actor.enemyEffects[3] && !sound);
    actor.lighting.frame = first;
    for (int t = 0; t < duration; ++t) {
        if (t == duration - stop - hold || t == duration - stop - hold + 1)
            actor.flags |= AnimationEnded;
        if (t > duration - stop)
            ++actor.lighting.frame;
        fireBreathAction(&actor);
        assert(actor.releasePhase == t + 1 && actor.enemyEffects[3]);
        if (!t)
            assert(actor.phase == 2 && sound == 0xc76);
        if (t == duration - stop - hold)
            assert(actor.phase == 3 && actor.animation == 120 && blend == 6);
        if (t == duration - stop)
            assert(actor.phase == 4 && actor.animation == 121 && blend == 6);
        tick();
        int count = 0;
        for (int age = (t + 1) % interval + 1; age <= t + 1 && age <= steps; age += interval) {
            assert(actorBodyCount > count);
            auto *pulse = static_cast<FirePulse *>(actorBodies[actorBodyCount - 1 - count]);
            assert(pulse && pulse->category == 13000 && pulse->owner == &actor);
            assert(pulse->damage == 4 && pulse->radius == 10 + 4 * age);
            assert(pulse->shape == 3 && pulse->damageFlags == 0xc00000);
            assert(pulse->distance == age * speed && pulse->position.z == 500 - age * speed);
            assert(pulse->phase == (age == steps ? 2 : 1));
            ++count;
        }
        assert(actorBodyCount == count);
    }
    assert(actor.lighting.frame == stop - 1 && fireBreaths->breath[0].life == 40);
    ++actor.lighting.frame;
    fireBreathAction(&actor);
    assert(actor.phase == 5 && !actor.enemyEffects[3]);
    actor.flags |= AnimationEnded;
    fireBreathAction(&actor);
    assert(!actor.phase && actor.previousAction == 71 && !(actor.flags & (AnchorsSet | 0x20)));
    assert(!(actor.combatFlags & 0x30000) && actor.lighting.position.z == 50);
    assert(actor.action == (pal ? 0 : 3) && actor.animation == (pal ? 0 : 12) && blend == (pal ? 7 : 9));
    for (int t = 0; t < 41; ++t)
        tick();
    assert(!fireBreaths->active[0] && !actorBodyCount);
    auto *flame = createFireBreath(&actor.lighting, 100);
    actor.enemyEffects[3] = (Task *)flame;
    cancelFireBreath(&actor);
    assert(flame->life == 40 && !actor.enemyEffects[3]);
    emitFirePulse(&actor);
    assert(actorBodyCount == 1);
    stageSignals = EndStage;
    tick();
    tick();
    assert(!actorBodyCount && !fireBreaths && taskCount == 2);
    actor.actionBlends = nullptr;
    actor.animations = nullptr;
    actor.type = nullptr;
    stageSignals = gameFlags = 0;
}

void checkFireBreath(Actor &actor, int &sound)
{
    auto *joints = actor.lighting.joints;
    actor = {};
    actor.lighting.joints = joints;
    joints[10].world.rows[3] = {0, 0, 500, 1};
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    gameFlags = stageSignals = 0;
    initBodyLists();
    checkSlots(&actor.lighting);
    checkAction(actor, sound, false);
    checkAction(actor, sound, true);
    releaseBodyLists();
}
