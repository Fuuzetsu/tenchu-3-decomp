#include "block_pool.h"
#include "body_list.h"
#include "enemy.h"
#include "explosion.h"
#include "guard_defeat.h"
#include "item_actions.h"
#include "item_manager.h"
#include "replay_effects.h"
#include "wind.h"
#include <cassert>
#include <initializer_list>

unsigned stageSignals, repeatButtons[2];
static Actor guard, player;
static ActorType type;
static ActorAttachment weapon;
static ActorAction behaviors[7], actions[95];
static WorldItem items[2];
static int hits, cut, displayed, spawned, dropped, retired, bursts, sounds, jointId;

static void reset()
{
    guard = {};
    guard.enemyTarget = &player;
    guard.type = &type;
    type.behaviors = behaviors;
    type.actions = actions;
    guard.attachment = &weapon;
    guard.damageFlags = 7;
    guard.action = 94;
    stageSignals = hits = cut = displayed = spawned = dropped = retired = bursts = sounds = 0;
}

void playActorAnimation(Actor *actor, int clip, int blend)
{
    assert(clip == 224 && blend == 8);
    actor->animation = clip;
}
int playFrameEvents(Actor *actor, ActorFrameEvent *list)
{
    assert(list && list == actor->events);
    return 0;
}
void playActorSound(unsigned short sound, CollisionBody *body)
{
    assert(body == &guard ? sound == 1 : sound == 28);
    ++sounds;
}
void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    assert(model == &guard.lighting);
    jointId = joint;
    *out = {0, -80, 0, 1};
}
void createCutEffect(Actor *actor, ModelLighting *model, unsigned short joint, Vec4 *direction, short flags)
{
    assert(actor == &guard && model == &guard.lighting && flags == 2);
    assert(direction->z == -1 && !direction->x && !direction->y && !direction->w);
    cut = joint;
}
int damageActor(Actor *actor, float damage, CollisionBody *source)
{
    assert(actor == &guard && source == &player && !actor->damageFlags && damage == 1000);
    assert(actor->impact.source == actor && actor->damage == damage);
    return ++hits;
}
void displayActorHealth(Actor *actor, Actor *source, int extended, unsigned flags)
{
    assert(actor == &guard && !source && !extended && hits == 1);
    displayed = 1 + flags;
}
WorldItem *spawnItem(Actor *owner, int id, int mode)
{
    assert(owner == &guard && spawned < 2 && ((id == 3 && !mode) || (id == 9 && mode == 11)));
    items[spawned] = {};
    return &items[spawned++];
}
void dropWorldItem(WorldItem *item) { assert(item == items); ++dropped; }
void retireWorldItem(WorldItem *item) { assert(item == &items[retired++]); }
void createFireBurst(Vec4 *position) { assert(position->y == -80); ++bursts; }
void startExplosion(Vec4 *position) { assert(position->y == -80 && bursts == 1); }
void createGust(const Vec4 *, float strength, float radius, float step)
{
    assert(strength == 10 && radius == 60 && step == 10);
}

static void timedHits()
{
    for (int id = 0; id <= 25; ++id) {
        reset();
        weapon.id = id;
        guard.effectFlags = id % 2;
        guardSelfHit(&guard);
        int frame = id == 0 ? 120 : id == 24 ? 88 : id == 17 || id == 21 ? 75 : 110;
        assert(guard.phase == 1 && guard.defeatDelay == frame);
        guard.lighting.frame = frame - 1;
        guardSelfHit(&guard);
        assert(!hits && !cut);
        ++guard.lighting.frame;
        guardSelfHit(&guard);
        assert(hits == 1 && displayed == 1 + id % 2 && !cut);
        guard.lighting.frame = 150;
        guardSelfHit(&guard);
        assert(cut == (id == 12 || id == 15 ? 8 : 0));
        guard.lighting.frame = 156;
        guard.flags |= AnimationEnded;
        guardSelfHit(&guard);
        assert(cut == (id == 17 ? 10 : id == 12 || id == 15 ? 8 : 0));
        assert(sounds == !!cut && hits == 1 && guard.action == 24 && guard.stateFlags == 0x80);
    }
    reset();
    guardItemDefeat(&guard);
    guard.lighting.frame = 51;
    guardItemDefeat(&guard);
    assert(spawned == 1 && guard.actionItem == items && (items[0].flags & 0x10000));
    guard.lighting.frame = 135;
    guardItemDefeat(&guard);
    assert(dropped == 1 && !hits);
    guard.lighting.frame = 180;
    guard.flags |= AnimationEnded;
    guardItemDefeat(&guard);
    assert(hits == 1 && displayed == 2 && guard.action == 24);
}

static void blasts()
{
    reset();
    giveTwinBlastItems(&guard);
    assert(spawned == 2 && guard.interactionItem->joint == 5);
    retireBlastItems(&guard);
    assert(retired == 2 && !guard.actionItem && !guard.interactionItem);
    for (int model : {0, 43, -1}) {
        reset();
        resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                          resourceEntries, ResourceSlots);
        initTasks();
        initBodyLists();
        if (model < 0) {
            createLargeGuardBlast(&guard);
        } else {
            guard.lighting.modelId = model;
            guardBlastDefeat(&guard);
            guard.lighting.frame = model ? 65 : 52;
            guardBlastDefeat(&guard);
            assert(spawned == 1 && !hits);
            guard.lighting.frame = model ? 170 : 150;
            guardBlastDefeat(&guard);
            assert(retired == 1 && !hits);
            guard.flags |= AnimationEnded;
            guardBlastDefeat(&guard);
            assert(hits == 1 && displayed == 1);
        }
        assert(actorBodyCount == 1 && bursts == 1 && sounds == 1);
        auto *blast = static_cast<AttackPulse *>(actorBodies[0]);
        assert(blast->damage == (model < 0 ? 100 : 50) && blast->radius == (model < 0 ? 300 : 35));
        assert(!blast->owner && blast->position.z == (model < 0 ? -50 : model ? -25 : 0));
        assert(jointId == (model ? 0 : 6));
        if (model < 0) {
            stageSignals = EndStage;
        } else {
            for (int i = 0; i < 10; ++i) {
                runTasks(0);
                assert(actorBodyCount == 1 && blast->phase == 1);
            }
            runTasks(0);
            assert(!actorBodyCount && blast->phase == 3);
            runTasks(0);
            assert(blast->phase == 4);
        }
        runTasks(0);
        assert(!actorBodyCount && !(blast->taskFlags & TaskActive));
        runTasks(0);
        assert(taskCount == 2);
    }
}

int main()
{
    timedHits();
    blasts();
}
