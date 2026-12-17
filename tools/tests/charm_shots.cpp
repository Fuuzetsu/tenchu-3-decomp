#include "em23_actions.h"
#include "em25_actions.h"
#include "em11_actions.h"
#include "em10_actions.h"
#include "hadou.h"
#include "item_use.h"
#include "item_actions.h"
#include "em08_actions.h"
#include "vanish.h"
#include "results.h"
#include "bs04_actions.h"
#include "bs00_actions.h"
#include "attack_target.h"
#include "bs13_actions.h"
#include "enchantment.h"
#include "test_view.h"
#include "test_vectors.h"
#include "controller.h"
#include "damage_contact.h"
#include "enemy.h"
#include "gun_effect.h"
#include "gunshot.h"
#include "replay_effects.h"
#include "actor_events.h"
#include "block_pool.h"
#include "body_list.h"
#include "charm_shots.h"
#include "ofuda_flight.h"
#include "screen.h"
#include "terrain.h"
#include <cassert>
#include <initializer_list>

unsigned repeatButtons[2], stageSignals;
static Actor owner, target;
static ActorType type;
static FlyingOfuda sprites[6];
static int spawned, counterSounds;
static int contacts, impact, sounds, advances;
static float ground;
static Vec4 step;

int traceBodyFiltered(CollisionBody *body, const Vec4 *motion, CollisionResult *hit,
                      unsigned mask, unsigned flags, int strict)
{
    assert(mask == 0xffffff && !strict);
    assert(flags == (body->update == updateEm25Shot ? 0x800010u : 0x800000u));
    ++contacts;
    step = *motion;
    hit->point = body->position;
    return impact;
}
float terrainHeight(const Vec4 *) { return ground; }
static bool em11Firing;
void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    if (model == &target.lighting) {
        assert(joint == 29 || joint == 1 || joint == 9);
        *out = {30, em11Firing ? -62.5f : -100.0f, 40, 1};
        return;
    }
    assert(model == &owner.lighting && (joint == 1 || joint == 4 || joint == 6 || joint == 10 || joint == 12 || joint == 15 || joint == 19));
    *out = {0, -100, 0, 1};
}
static bool casting;
static bool em08Firing;
void playActorSound(unsigned short id, CollisionBody *body)
{
    if ((body == &owner && id == 0xc34) || body->update == updateEm25Shot) {
        assert(id == (body == &owner ? 0xc34 : 0xc36));
        ++sounds;
        return;
    }
    if (em08Firing) {
        assert(body == &owner ? (id == 0xc84 || id == 3203 || id == 3205 || id == 21 || id == 62) : id == 0xc36);
        ++sounds;
        return;
    }
    if (casting) {
        if (body == &owner) {
            assert((id >= 0xd5c && id <= 0xd6a) || id == 0xd88 || id == 0xd79 || id == 0xd7b ||
                   id == 0xd83 || id == 0xd86 || id == 0xd89 || id == 33 || id == 67 || id == 48 || id == 75);
        } else {
            assert(body->category == 13000 && id == (body->update == updateIceShot ? 0xd84 : 0xd85));
        }
        ++sounds;
        return;
    }
    if (body == &owner) {
        assert(id == 0xd5c || id == 0xd5d || id == 0xd33 || id == 0xf28);
        ++counterSounds;
        return;
    }
    if (body->update == updateBs04Shot && !sounds) {
        assert(id == 0xc84 && body->category == 13000);
        ++sounds;
        return;
    }
    assert(id == ((body->update == updateGunShot || body->update == updateEm11Shot) ? 0xc36 : 0xc38) && body->category == 13000);
    ++sounds;
}
Task *createOfuda(Vec4 *position, Vec4 *direction, short mode)
{
    assert(spawned < 6);
    FlyingOfuda &sprite = sprites[spawned++];
    if (direction->w != 1)
        assert(direction->w == 0 && direction->z == 1 && mode == CharmDive);
    sprite.source = position;
    sprite.mode = mode;
    return &sprite;
}
void advanceOfuda(FlyingOfuda **effect)
{
    assert(*effect >= sprites && *effect < sprites + spawned);
    FlyingOfuda &sprite = **effect;
    ++advances;
    if (sprite.mode != CharmSpread || advances > 1)
        *effect = nullptr;
}

static CharmShot *launch(int mode, unsigned flags = 0)
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initBodyLists();
    owner.type = &type;
    owner.enemyTarget = &target;
    owner.buttons = 0;
    target.position.z = -1000;
    contacts = impact = sounds = advances = stageSignals = 0;
    ground = 0;
    gameFlags = flags;
    spawned = 0;
    shootCharm(&owner, mode, 0);
    FlyingOfuda &sprite = sprites[0];
    assert(taskCount == 3 && sprite.mode == mode);
    CharmShot *shot = (CharmShot *)taskHead->next;
    assert(shot->owner == &owner && &shot->position == sprite.source);
    assert(shot->flags9a == !(flags & SplitScreen));
    assert(shot->speed == ((flags & Timing50Hz) ? 18 : 15));
    assert(shot->damage == (mode ? 18 : 1) && shot->radius == (mode ? 10 : 60));
    assert(actorBodyCount == !!mode);
    return shot;
}

static void delayed()
{
    CharmShot *shot = launch(CharmDelayed);
    for (int i = 0; i < 40; ++i)
        runTasks(0);
    assert(contacts == 40 && !step.z && !shot->position.z && shot->distance == 600);
    runTasks(0);
    assert(shot->position.z == 25 && step.z == -15);
    impact = 1;
    runTasks(0);
    assert(shot->phase == 3 && !actorBodyCount && sounds == 1 && !advances);
    runTasks(0);
    assert(advances == 1 && !shot->effect);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);

    shot = launch(CharmDelayed, Timing50Hz);
    ground = -100;
    runTasks(0);
    assert(shot->stopped && !actorBodyCount && sounds == 1);
}

static void spread()
{
    for (unsigned mode : {0u, (unsigned)SplitScreen}) {
        CharmShot *shot = launch(CharmSpread, mode);
        runTasks(0);
        assert(shot->phase == 1 && shot->position.z == 40 && contacts == 1);
        target.position.z = -80;
        runTasks(0);
        assert(contacts == 2 && !actorBodyCount);
        if (mode) {
            target.position.z = -1000;
            owner.buttons = ButtonX;
        }
        runTasks(0);
        assert(actorBodyCount == 1 && shot->phase == 2 && advances == 1);
        for (int i = 0; i < 70; ++i)
            runTasks(0);
        assert(!actorBodyCount && shot->phase == 5 && advances == 2);
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2);
    }
    CharmShot *shot = launch(CharmSpread);
    impact = 1;
    runTasks(0);
    assert(shot->triggered && shot->phase == 2 && advances == 1 && !actorBodyCount);
    stageSignals = EndStage;
    runTasks(0);
    assert(advances == 2);
}

static void dive()
{
    CharmShot *shot = launch(CharmDive);
    runTasks(0);
    assert(!contacts && shot->position.z == 60 && !shot->distance);
    for (int i = 0; i < 40; ++i)
        runTasks(0);
    assert(shot->distance == 600 && actorBodyCount == 1);
    runTasks(0);
    assert(actorBodyCount == 2 && actorBodies[0] == actorBodies[1]);
    for (int i = 0; i < 72; ++i)
        runTasks(0);
    assert(!actorBodyCount && taskCount == 2);
    shot = launch(CharmDive, Timing50Hz);
    runTasks(0);
    impact = 1;
    runTasks(0);
    assert(shot->phase == 100 && actorBodyCount == 1);
    runTasks(0);
    assert(!actorBodyCount && advances == 1);
}

static int warpEffects;
static ActorAction actions[100], behaviors[8];
void playActorAnimation(Actor *actor, int clip, int)
{
    actor->animation = clip;
    actor->flags &= ~AnimationEnded;
    actor->lighting.frame = 0;
}
void playActorVoice(Actor *actor, int voice)
{
    assert(actor == &owner && (voice == 4 || voice == 16));
}
Task *createKWarp(ModelLighting *model)
{
    assert(model == &owner.lighting);
    ++warpEffects;
    return nullptr;
}

static void counterAttack()
{
    initView();
    for (int frame : {25, 26, 99, 100}) {
        for (int stop : {0, 1, 2}) {
            resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                              resourceEntries, ResourceSlots);
            initTasks();
            initBodyLists();
            owner = {};
            type.actions = actions;
            type.behaviors = behaviors;
            type.height = -160;
            owner.type = &type;
            owner.action = 57;
            owner.stagePosition = {200, -500, 100, 1};
            advances = counterSounds = warpEffects = stageSignals = spawned = 0;
            bs06Counter(&owner);
            assert(owner.phase == 1 && owner.animation == 11);
            owner.lighting.frame = frame;
            owner.source = &target;
            bs06Counter(&owner);
            assert(owner.phase == 1);
            owner.contactType = 1;
            bs06Counter(&owner);
            if (frame == 25 || frame == 100) {
                assert(owner.phase == 1 && !owner.stateFlags && !spawned && !warpEffects);
                owner.flags |= AnimationEnded;
                bs06Counter(&owner);
                assert(owner.action == 3 && taskCount == 2);
                continue;
            }
            assert(owner.phase == 3 && owner.stateFlags == 0x1000000 && spawned == 6 && warpEffects == 1);
            assert(taskCount == 4 && counterSounds == 1 && !actorBodyCount);
            bs06Counter(&owner);
            assert(owner.phase == 4 && owner.flags & ActorRemoved);
            for (int i = 0; i < 21; ++i)
                runTasks(0);
            assert(!actorBodyCount && !advances);
            runTasks(0);
            assert(actorBodyCount == 1);
            CharmCounter *counter = (CharmCounter *)actorBodies[0];
            assert(counter->registered && counter->timer == 40 && counter->damage == 20);
            assert(counter->radius == 110 && counter->height == -160 && counter->shape == 2);
            CharmCircle *circle = counter->circle;
            assert(circle->radius == 100 && circle->spin > 0 && circle->action == 57);
            assert(circle->center.x == 200 && circle->positions[0].x != circle->positions[3].x);
            float angle = circle->angles[0];
            runTasks(1);
            assert(circle->angles[0] > angle && counter->timer == 40);
            if (stop) {
                stageSignals = EndStage;
                runTasks(stop - 1);
                assert(!actorBodyCount && advances == 6);
                runTasks(0);
                assert(taskCount == 2);
                continue;
            }
            for (int i = 0; i < 30; ++i)
                bs06Counter(&owner);
            assert(owner.phase == 5 && !(owner.flags & ActorRemoved));
            assert(owner.animation == 120 && counterSounds == 3);
            owner.flags |= ActorLanded | AnimationEnded;
            bs06Counter(&owner);
            assert(owner.action == 3 && owner.animation == 12);
            for (int i = 0; i < 40; ++i)
                runTasks(0);
            assert(actorBodyCount == 1 && advances == 6 && !counter->timer);
            runTasks(0);
            assert(actorBodyCount == 1 && counter->phase == 100);
            runTasks(0);
            runTasks(0);
            assert(!actorBodyCount && taskCount == 2 && advances == 6);
        }
    }
}

static int hits, trails, healthBars, online, wounds, cuts, flashes;
static Vec4 flash, hitPosition;
int randomBelow(int limit)
{
    assert(limit == 29);
    return limit - 1;
}
void endGunTrails() { ++trails; }
void createGunFire(ModelLighting *model, Vec4 *axis)
{
    assert(model == &owner.lighting);
    ++flashes;
    flash = *axis;
}
void createGunHit(Vec4 *position)
{
    ++hits;
    hitPosition = *position;
}
float protectedDamage(Actor *actor, CollisionBody *source)
{
    assert(actor == &target && source == &owner);
    assert(source->damageFlags == 0x80001 && source->damage == 5);
    return 3;
}
int damageActor(Actor *actor, float damage, CollisionBody *source)
{
    assert(actor == &target && !actor->impact.reaction && damage == 3 && source == &owner);
    return ++wounds;
}
void createCutEffect(Actor *actor, ModelLighting *model, unsigned short joint, Vec4 *axis, short flags)
{
    assert(actor == &target && model == &target.lighting && joint == 1 && !flags);
    assert(!axis->x && axis->y == -1 && !axis->z);
    ++cuts;
}
int onlineSessionActive() { return online; }
void displayActorHealth(Actor *actor, Actor *source, int extended, unsigned flags)
{
    assert(actor == &target && source == &owner && extended && flags == !!actorEffect(&owner));
    ++healthBars;
}

static void gunshots()
{
    static_assert(sizeof(GunShot) <= ResourceBlockSize);
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initBodyLists();
    owner = {};
    owner.enemyTarget = &target;
    gameFlags = contacts = impact = sounds = stageSignals = 0;
    ground = 0;
    startJointDischarge(&owner, 100);
    assert(taskCount == 3 && actorBodyCount == 1 && flashes == 1 && flash.z == -1);
    GunShot *shot = (GunShot *)actorBodies[0];
    assert(shot->owner == &owner && shot->speed == 100 && shot->damage == 10);
    for (int i = 0; i < 20; ++i)
        runTasks(0);
    assert(shot->phase == 1 && shot->distance == 2000 && !hits);
    runTasks(0);
    assert(shot->phase == 2 && step.y == 0 && shot->position.z == -2100);
    runTasks(0);
    assert(step.y == 100 && hits == 1 && sounds == 1 && trails == 1);
    assert(hitPosition.y == -100 && hitPosition.z == -2100 && hitPosition.w == 1);
    assert(!shot->shape && shot->phase == 3 && actorBodyCount == 1);
    for (int i = 0; i < 5; ++i)
        runTasks(0);
    assert(!actorBodyCount && taskCount == 2 && contacts == 22);

    gameFlags = Timing50Hz;
    owner.playerIndex = 2;
    for (int stop : {0, 1}) {
        startJointDischarge(&owner, 100);
        shot = (GunShot *)actorBodies[0];
        assert(shot->speed == 120 && flash.x == 0.6f && flash.z == 0.8f);
        stageSignals = stop ? EndStage : 0;
        impact = 1;
        runTasks(0);
        assert(!shot->distance && hits == 2 && trails == 2 && sounds == 2 && contacts == 23);
        for (int i = 0; i < 5; ++i)
            runTasks(0);
        assert(!actorBodyCount && taskCount == 2);
    }
    fireBlank(&owner);
    assert(flashes == 4 && !flash.x && !flash.y && !flash.z && !flash.w && taskCount == 2);
    owner.shotSubject = &target;
    for (int i = 0; i < 8; ++i) {
        owner.playerIndex = i & 2;
        owner.effectFlags = i & 1;
        target.playerIndex = (i & 4) ? 2 : 1;
        online = i & 1;
        healthBars = 0;
        target.impact.reaction = 9;
        shootHeldActor(&owner);
        assert(healthBars == ((i & 4) || (online && !owner.playerIndex)));
        assert(hits == i + 3 && hitPosition.x == 30 && wounds == i + 1 && cuts == wounds);
    }
}

static Enchantment glow;
static int faded, ended, aimed;
void aimPlayerAttack(Actor *actor) { assert(actor == &owner); ++aimed; }
Task *createEnchant(Vec4 *position)
{
    glow.source = position;
    return &glow;
}
void changeEnchant(Enchantment *effect, short mode)
{
    assert(effect == &glow && mode == EnchantFading);
    ++faded;
}
Task *endEnchant(Vec4 *position)
{
    assert(position->w == 1);
    ++ended;
    return nullptr;
}

static void enchantAttack()
{
    static ActionBlend blends[80];
    enum Path { Range, Interrupt, Contact, Trace, Ground, Shutdown };
    for (int timing : {0, 1}) {
        for (Path path : {Range, Interrupt, Contact, Trace, Ground, Shutdown}) {
            gameFlags = timing ? Timing50Hz : 0;
            stageSignals = contacts = sounds = aimed = faded = ended = impact = 0;
            ground = 0;
            owner = {};
            owner.type = &type;
            owner.actionBlends = blends;
            owner.action = 57;
            owner.enemyTarget = &target;
            owner.playerIndex = path == Range ? 0 : 2;
            target.position.z = -100;
            bs19Hadou(&owner);
            assert(aimed == (path == Range) && owner.animation == 202 && owner.phase == 1);
            owner.lighting.frame = 5;
            bs19Hadou(&owner);
            assert(owner.flags & ActorInEvent);
            owner.lighting.frame = 6;
            bs19Hadou(&owner);
            assert(!(owner.flags & ActorInEvent) && owner.phase == 2 && !actorBodyCount);
            owner.flags |= AnimationEnded;
            bs19Hadou(&owner);
            assert(actorBodyCount == 1 && owner.phase == 3 && owner.attack.holdTime == 1);
            AttackPulse *body = (AttackPulse *)actorBodies[0];
            assert(glow.source == &body->position && body->damage == 10 && body->hadouParameter == 30);
            assert(body->flags9a == (path != Range));
            if (path == Interrupt) {
                owner.action = 3;
                runTasks(0);
                assert(body->phase == 2 && actorBodyCount == 1 && !faded);
            } else if (path == Shutdown) {
                stageSignals = EndStage;
            } else {
                int launch = timing ? 39 : 47;
                for (int i = 1; i < launch; ++i) {
                    runTasks(0);
                    bs19Hadou(&owner);
                }
                assert(!contacts && !body->phase && owner.phase == 3);
                body->hit = path == Contact;
                impact = path == Trace;
                if (path == Ground)
                    ground = -100;
                runTasks(0);
                bs19Hadou(&owner);
                assert(owner.phase == 4 && owner.animation == 203);
                if (path == Range) {
                    assert(body->timer == launch + 1 && body->distance == (timing ? 38.4f : 32.0f));
                    for (int i = 1; i < (timing ? 18 : 22); ++i)
                        runTasks(0);
                    assert(actorBodyCount && !faded && contacts == (timing ? 18 : 22));
                    runTasks(0);
                    assert(!actorBodyCount && faded == 1 && !ended);
                } else {
                    assert(contacts == (path != Contact) && sounds == 1 && ended == 1);
                    assert(!actorBodyCount && body->phase == 3 && !faded);
                }
                owner.flags |= AnimationEnded;
                bs19Hadou(&owner);
                assert(owner.action == 3 && !(owner.combatFlags & InhibitPatrolAction));
            }
            for (int i = 0; i < 5; ++i)
                runTasks(0);
            assert(!actorBodyCount && taskCount == 2);
            assert(faded == (path == Shutdown ? 0 : path == Range || path == Interrupt ? 2 : 1));
        }
    }
}

static int muzzle;
void createJointMcGunEffect(ModelLighting *model, int joint, const Vec4 *axis, int option)
{
    auto *body = (AttackPulse *)actorBodies[0];
    assert(model == &owner.lighting && axis == &body->direction && option == (int)(long)&body->hit);
    muzzle = joint;
}

static void bs04Shots()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initBodyLists();
    for (bool player : {false, true}) {
        for (bool pal : {false, true}) {
            for (int path : {0, 1, 2, 3, 4}) {
                owner = {};
                owner.type = &type;
                owner.playerIndex = player ? 0 : 2;
                owner.enemyTarget = &target;
                gameFlags = pal ? Timing50Hz : 0;
                stageSignals = contacts = sounds = hits = muzzle = 0;
                ground = path == 2 ? -101 : 0;
                impact = path == 1;
                fireBs04Shot(&owner, player ? 15 : 19);
                auto *shot = (AttackPulse *)actorBodies[0];
                assert(actorBodyCount == 1 && taskCount == 3 && muzzle == (player ? 15 : 19));
                assert(shot->speed == (pal ? 36 : 30) && shot->direction.w == 1);
                assert(shot->direction.x == (player ? 0 : 0.6f) && shot->direction.z == (player ? -1 : 0.8f));
                assert(shot->damage == 10 && shot->shape == 3 && shot->damageFlags == 0x800000);
                if (path == 3)
                    shot->hit = 1;
                if (path == 4)
                    stageSignals = EndStage;
                runTasks(0);
                if (!path) {
                    int ticks = pal ? 67 : 80;
                    for (int i = 1; i < ticks; ++i)
                        runTasks(0);
                    assert(shot->distance == ticks * shot->speed && contacts == ticks);
                    assert(!hits && sounds == 1 && actorBodyCount == 1);
                    runTasks(0);
                    assert(shot->phase == 3 && !actorBodyCount && contacts == ticks);
                } else if (path == 4) {
                    assert(!actorBodyCount && !contacts && !sounds && !hits);
                } else {
                    assert(shot->phase == 3 && shot->hit && !actorBodyCount && hits == 1 && sounds == 2);
                    assert(contacts == (path == 3 ? 0 : 1) && hitPosition.w == 1);
                    assert(hitPosition.z == (path == 2 ? step.z : 0));
                }
                if (path != 4) {
                    runTasks(0);
                    assert(shot->phase == 4 && (shot->taskFlags & TaskActive));
                    runTasks(0);
                }
                // destroyTask marks the node. The next pass removes it.
                assert(taskCount == 3 && !(shot->taskFlags & TaskActive));
                runTasks(0);
                assert(taskCount == 2 && !actorBodyCount);
            }
        }
    }
}

#include "bs00_magic.cpp"

void createJointFlash(ModelLighting *model, int joint, Vec4 *axis, int option)
{
    assert(model == &owner.lighting && (joint == 15 || joint == 19));
    auto *shot = static_cast<AttackPulse *>(actorBodies[actorBodyCount - 1]);
    assert(axis == &shot->direction && option == (int)(long)&shot->hit);
    ++flashes;
}

void turnTowardStick(Actor *actor, float limit)
{
    assert(actor == &owner && limit == 0.02792527f);
    ++turns;
}

MissionStats missionStats[2];
unsigned inputCodes;
static WorldItem thrown;
static int throws, pickups;
WorldItem *spawnItem(Actor *actor, int item, int mode)
{
    assert(actor == &owner && item == 9 && !mode);
    return &thrown;
}
void releaseHeldItem(void *item)
{
    assert(item == &thrown && thrown.joint == 10);
    ++throws;
}
void collectWorldItem(Actor *actor, WorldItem *item)
{
    assert(actor == &owner && item == &thrown);
    ++pickups;
}
void retireHeldItem(Actor *actor)
{
    assert(actor == &owner && actor->interactionItem == &thrown);
    actor->interactionItem = nullptr;
}

static void em08Timed(bool pal)
{
    resetCaster(pal);
    throws = pickups = 0;
    em08Throw(&owner);
    for (int i = 0; i < 2; ++i) {
        if (i)
            em08Throw(&owner);
        owner.lighting.frame = 35;
        em08Throw(&owner);
        assert(owner.interactionItem == &thrown && throws == i);
        owner.lighting.frame = 36;
        em08Throw(&owner);
        assert(!owner.interactionItem && throws == i + 1);
        owner.flags |= AnimationEnded;
        for (int j = 0; j < 41; ++j)
            em08Throw(&owner);
    }
    assert(owner.animation == 123);
    owner.flags |= AnimationEnded;
    em08Throw(&owner);
    assert(owner.action == 3 && !(owner.lighting.motionFlags & 1));
    resetCaster(pal);
    owner.interactionItem = &thrown;
    owner.buttons = pal ? LeftTrigger : 0;
    em08Pickup(&owner);
    assert(pickups == 1 && !owner.interactionItem && owner.phase == 2);
    for (int i = 0; i <= (pal ? 16 : 20); ++i)
        em08Pickup(&owner);
    assert(owner.phase == 2);
    em08Pickup(&owner);
    assert(owner.action == (pal ? 16 : 3));
    resetCaster(pal);
    em08Whirl(&owner);
    owner.flags |= AnimationEnded;
    for (int i = 0; i < 120; ++i) {
        em08Whirl(&owner);
        assert(owner.phase == 2 && (owner.flags & AttackActive));
        const short impactTicks[] = {40, 320, 2560, 20480, -32768};
        assert(owner.impactTime == (i < 40 ? impactTicks[i / 8] : 0));
    }
    assert(owner.slideSpeed == (pal ? 4.8f : 4.0f));
    em08Whirl(&owner);
    assert(owner.animation == 126 && !(owner.flags & AttackActive));
    owner.flags |= AnimationEnded;
    em08Whirl(&owner);
    assert(owner.action == 3);
}

static void em08Shots()
{
    em08Firing = true;
    em08Timed(false);
    em08Timed(true);
    for (bool pal : {false, true}) {
        for (int path : {0, 1, 2, 3, 4}) {
            resetCaster(pal);
            if (path == 3)
                gameFlags |= SplitScreen;
            ground = path == 2 ? -101 : 0;
            impact = path == 1;
            hits = flashes = 0;
            if (path == 4) {
                owner.stateFlags = 0x200;
                owner.lighting.rotation.x = 1.5707964f;
            }
            fireEm08Shot(&owner, 15);
            assert(flashes == 1 && sounds == 1 && actorBodyCount == 1);
            auto *shot = static_cast<AttackPulse *>(actorBodies[0]);
            assert(shot->damage == 10 && shot->height == -10 && shot->flags9a == (path != 3));
            assert(shot->speed == (pal ? 36 : 30));
            if (path == 3)
                shot->hit = 1;
            if (path == 4) {
                assert(absoluteValue(shot->direction.y) > 0.99f);
                stageSignals = EndStage;
            }
            runTasks(0);
            if (!path) {
                int frames = pal ? 23 : 27;
                for (int i = 1; i < frames; ++i)
                    runTasks(0);
                assert(shot->distance >= 800 && contacts == frames && actorBodyCount == 1);
                runTasks(0);
                assert(!hits && !actorBodyCount);
            } else if (path != 4) {
                assert(shot->phase == 3 && shot->hit == (path == 3));
                assert(sounds == 2 && hits == 1 && hitPosition.w == 1);
            }
            for (int i = 0; i < 3; ++i)
                runTasks(0);
            assert(taskCount == 2 && !actorBodyCount);
        }
        resetCaster(pal);
        ActorFrameEvent track[1] = {};
        ActorFrameEvent *lists[12] = {};
        lists[11] = track;
        owner.type->eventLists = lists;
        owner.playerIndex = pal ? 0 : 2;
        flashes = 0;
        em08Volley(&owner);
        assert(selectedEvents == track && owner.phase == 1);
        for (int burst = 1; burst <= 3; ++burst) {
            owner.flags |= AnimationEnded;
            for (int i = 0; i < 46; ++i) {
                em08Volley(&owner);
                runTasks(0);
            }
            assert(owner.phase == 4 && flashes == 10 * burst);
            for (int i = 0; i < 20; ++i) {
                em08Volley(&owner);
                runTasks(0);
            }
            assert(owner.phase == (burst == 3 ? 5 : 1));
        }
        assert(turns == (pal ? 138 : 0));
        owner.flags |= AnimationEnded;
        em08Volley(&owner);
        assert(owner.action == 3);
        stageSignals = EndStage;
        runTasks(0);
        runTasks(0);
        owner.type->eventLists = nullptr;
    }
    em08Firing = false;
}

ApiMatrix *apiRotateX(ApiMatrix *out, float angle)
{
    applyRotationX(out, &identity, angle);
    return out;
}

ApiMatrix *apiRotateY(ApiMatrix *out, float angle)
{
    applyRotationY(out, &identity, angle);
    return out;
}

static Hadou homing;
static int homingReleases;

Task *createHadou(Vec4 *position)
{
    homing.source = position;
    return &homing;
}

void releaseHadou(Hadou *effect)
{
    assert(effect == &homing);
    ++homingReleases;
}

static void em10Shots()
{
    for (bool pal : {false, true}) {
        for (int path : {0, 1, 2, 3, 4}) {
            resetCaster(pal);
            homingReleases = hits = counterSounds = 0;
            em10Hadou(&owner);
            assert(owner.animation == 125 && !actorBodyCount);
            owner.flags |= AnimationEnded;
            em10Hadou(&owner);
            assert(owner.animation == 123 && counterSounds == 1 && actorBodyCount == 1);
            auto *shot = static_cast<AttackPulse *>(actorBodies[0]);
            assert(homing.source == &shot->position && shot->damage == 8 && shot->radius == 20);
            assert(shot->speed == (pal ? 6.6f : 5.5f));
            for (int i = 1; i < (pal ? 20 : 24); ++i)
                em10Hadou(&owner);
            assert(owner.animation == 124);
            owner.flags |= AnimationEnded;
            em10Hadou(&owner);
            assert(owner.action == 3);
            if (path == 1)
                impact = 1;
            if (path == 2)
                ground = -101;
            if (path == 3)
                shot->hit = 1;
            if (path == 4)
                stageSignals = EndStage;
            runTasks(0);
            if (!path) {
                int wait = pal ? 25 : 30;
                int life = pal ? 200 : 240;
                for (int i = 1; i < wait - 1; ++i)
                    runTasks(0);
                assert(shot->timer == wait - 1 && !shot->phase && contacts == wait - 1);
                assert(!step.z && !shot->position.z && shot->distance > 100);
                runTasks(0);
                assert(shot->timer == wait + 1 && shot->phase == 1 && step.z < 0);
                assert(shot->rotation.y == -0.05f);
                for (int i = wait + 1; i < life - 1; ++i)
                    runTasks(0);
                assert(actorBodyCount == 1 && shot->timer == life - 1);
                runTasks(0);
                assert(!hits && !actorBodyCount && homingReleases == 1);
            } else if (path != 4) {
                assert(shot->phase == 3 && shot->hit && sounds == 1 && hits == 1);
                assert(!actorBodyCount && !homingReleases);
            }
            for (int i = 0; i < 3; ++i)
                runTasks(0);
            assert(taskCount == 2 && !actorBodyCount && homingReleases == (!path ? 2 : path != 4));
        }

        resetCaster(pal);
        ActorFrameEvent track[2] = {};
        ActorFrameEvent *lists[14] = {};
        lists[7] = track;
        lists[13] = track + 1;
        owner.type->eventLists = lists;
        em10Slide(&owner);
        for (int frame : {4, 5, 56, 57}) {
            owner.movement.z = 0;
            float speed = owner.slideSpeed;
            owner.lighting.frame = frame;
            em10Slide(&owner);
            assert(selectedEvents == track && owner.movement.z == (frame == 5 || frame == 56 ? -speed : 0));
        }
        owner.flags |= AnimationEnded;
        em10Slide(&owner);
        assert(owner.action == 3);
        em10Rush(&owner);
        owner.flags |= AnimationEnded;
        for (int i = 0; i < (pal ? 50 : 60); ++i)
            em10Rush(&owner);
        assert(owner.animation == 128 && selectedEvents == track + 1 && owner.slideSpeed == 5.6f);
        for (int i = 1; i <= 18; ++i) {
            owner.lighting.frame = i;
            em10Rush(&owner);
        }
        assert(!owner.slideSpeed);
        owner.flags |= AnimationEnded;
        em10Rush(&owner);
        assert(owner.action == 3);
        owner.type->eventLists = nullptr;
    }
}

static int itemLights;

void createItemLight(Vec4 *point)
{
    assert(point->w == 1);
    ++itemLights;
}

static void em11Attacks()
{
    for (int variant : {0, 50, 100, 150}) {
        for (chosenPoint = 0; chosenPoint < 2; ++chosenPoint) {
            resetCaster(false);
            ActorFrameEvent track[4] = {};
            ActorFrameEvent *lists[12] = {};
            for (int i = 0; i < 4; ++i)
                lists[i + 8] = &track[i];
            owner.type->eventLists = lists;
            owner.attackVariant = variant;
            em11Melee(&owner);
            em11Melee(&owner);
            assert(owner.animation == 116 + variant / 50);
            owner.flags |= AnimationEnded;
            em11Melee(&owner);
            assert(selectedEvents == &track[variant / 50]);
            if (!variant && chosenPoint) {
                assert(owner.animation == 117 && owner.phase == 500);
                owner.flags |= AnimationEnded;
                em11Melee(&owner);
                assert(selectedEvents == track + 1);
            }
            assert(owner.action == 3 && !(owner.combatFlags & InhibitPatrolAction));
            owner.type->eventLists = nullptr;
        }
    }
    resetCaster(false);
    em11Strike(&owner);
    owner.flags |= AnimationEnded;
    em11Strike(&owner);
    assert(owner.action == 3 && selectedEvents[2].frame == 16 && selectedEvents[4].frame == 21);

    em11Firing = true;
    for (bool pal : {false, true}) {
        for (auto fire : {em11SingleShot, em11Volley}) {
            resetCaster(pal);
            itemLights = 0;
            owner.lighting.lastFrame = 40;
            fire(&owner);
            owner.flags |= AnimationEnded;
            fire(&owner);
            owner.lighting.frame = 29;
            fire(&owner);
            assert(owner.phase == 2 && !actorBodyCount);
            owner.lighting.frame = 30;
            fire(&owner);
            assert(actorBodyCount == 1);
            auto *shot = static_cast<AttackPulse *>(actorBodies[0]);
            assert(!shot->direction.x && shot->direction.z == -1);
            assert(absoluteValue(shot->direction.y - 0.6f) < 0.00001f);
            assert(shot->damage == 10 && shot->damageFlags == 0x800100);
            runTasks(0);
            assert(step.z == (pal ? -36 : -30) && absoluteValue(step.y + 0.6f * step.z) < 0.00001f);
            impact = 1;
            runTasks(0);
            assert(itemLights == 1 && sounds == 1 && !actorBodyCount);
            for (int i = 0; i < 3; ++i)
                runTasks(0);
            owner.lighting.frame = 39;
            if (fire == em11Volley) {
                chosenPoint = 0;
                fire(&owner);
                assert(owner.phase == 2);
                chosenPoint = 1;
                fire(&owner);
                assert(owner.phase == 3 && turns == 5);
            } else {
                assert(!turns);
                owner.flags |= AnimationEnded;
            }
            fire(&owner);
            assert(owner.animation == 118);
            owner.flags |= AnimationEnded;
            fire(&owner);
            assert(owner.action == 3 && taskCount == 2);
        }
    }
    em11Firing = false;
}

static void em23Shots()
{
    for (bool pal : {false, true}) {
        for (int path : {0, 1, 2}) {
            resetCaster(pal);
            owner.playerIndex = path ? 0 : 2;
            owner.action = 57;
            aimed = hits = homingReleases = 0;
            em23Hadou(&owner);
            assert(aimed == 1 && owner.animation == 125);
            owner.flags |= AnimationEnded;
            em23Hadou(&owner);
            assert(owner.animation == 123 && actorBodyCount == 1);
            auto *shot = static_cast<AttackPulse *>(actorBodies[0]);
            assert(shot->flags9a == !path && shot->radius == 20 && shot->damage == 10);
            int wait = pal ? 39 : 47;
            for (int i = 1; i < wait; ++i) {
                runTasks(0);
                em23Hadou(&owner);
                assert(!contacts && !shot->phase);
            }
            assert(owner.animation == 124);
            if (!path)
                owner.action = 0;
            if (path == 2)
                impact = 1;
            runTasks(0);
            if (!path) {
                assert(shot->phase == 2 && !contacts && !hits);
            } else if (path == 1) {
                assert(shot->timer == wait + 1 && step.z == (pal ? -38.4f : -32));
                while (actorBodyCount)
                    runTasks(0);
                assert(!hits && contacts == (pal ? 18 : 22));
            } else {
                assert(hits == 1 && shot->phase == 3);
            }
            for (int i = 0; i < 4; ++i)
                runTasks(0);
            assert(taskCount == 2 && !actorBodyCount && homingReleases == (path == 2 ? 1 : 2));
        }
    }
}

static void em25Shots()
{
    for (bool pal : {false, true}) {
        for (int sample = -1; sample < 8; ++sample) {
            resetCaster(pal);
            ActorAction fire = sample < 0 ? em25SingleShot : em25Burst;
            chosenPoint = sample;
            fire(&owner);
            assert(owner.animation == 116 && !actorBodyCount);
            owner.flags |= AnimationEnded;
            for (int i = 0; i < (pal ? 25 : 30); ++i)
                fire(&owner);
            assert(!actorBodyCount && owner.phase == 2);
            int count = sample < 0 ? 1 : (sample & 5) + 1;
            for (int i = 1; i <= count; ++i) {
                fire(&owner);
                assert(owner.animation == 117 && actorBodyCount == i && sounds == i);
                owner.flags |= AnimationEnded;
                fire(&owner);
            }
            assert(owner.animation == 118 && !(owner.lighting.motionFlags & 1));
            owner.flags |= AnimationEnded;
            fire(&owner);
            assert(owner.action == 3);
            auto *shot = static_cast<AttackPulse *>(actorBodies[0]);
            assert(shot->height == -10 && shot->radius == 10 && shot->damage == 10);
            assert(absoluteValue(shot->direction.x - 0.6f) < 0.00001f);
            assert(absoluteValue(shot->direction.z - 0.8f) < 0.00001f);
            hits = 0;
            impact = sample >= 0;
            for (int i = 0; i < (pal ? 57 : 68) && actorBodyCount; ++i)
                runTasks(0);
            assert(!actorBodyCount && hits == (impact ? count : 0));
            assert(contacts == (impact ? count : pal ? 56 : 67));
            for (int i = 0; i < 3; ++i)
                runTasks(0);
            assert(taskCount == 2);
        }
    }
    resetCaster(false);
    em25Strike(&owner);
    assert(owner.animation == 119 && selectedEvents[1].frame == 36);
    owner.flags |= AnimationEnded;
    em25Strike(&owner);
    assert(owner.action == 3);
}

int main()
{
    delayed();
    spread();
    dive();
    counterAttack();
    gunshots();
    enchantAttack();
    bs00Spells();
    bs04Shots();
    em08Shots();
    em10Shots();
    em11Attacks();
    em23Shots();
    em25Shots();
}
