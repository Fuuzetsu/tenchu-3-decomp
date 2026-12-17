#include "bo_blood.h"
#include "bs11_actions.h"
#include "model_motion.h"
#include "actor_profiles.h"
#include "attack_target.h"
#include "block_pool.h"
#include "bs10_actions.h"
#include "gatotu.h"
#include "results.h"
#include "weapon_effects.h"
#include "actor_contact.h"
#include "arrow_fire.h"
#include "attack_selection.h"
#include "audio.h"
#include "enemy_behavior.h"
#include "item_actions.h"
#include "knockdown.h"
#include "player_camera.h"
#include "screen.h"
#include "test_vectors.h"
#include "test_view.h"
#include <initializer_list>

unsigned inputCodes, stageSignals, repeatButtons[2];
short currentStage;
MissionStats missionStats[2];
int enemyMode;
ActorAnimation bs10Type94Animations[ActorAnimationCount];
static Actor actor, target;
static ActorType type;
static ActorAction actions[100], behaviors[8];
static ActorFrameEvent events[20], *lists[20], *played;
static ActionBlend blends[80];
static int roll, turns, hits, fire, dust, voice, shot, restores, volume, volumeChanges;
static int channels[2], itemCode, placed;
static WorldItem item;

static void reset(bool player = false)
{
    actor = {};
    target = {};
    actor.type = &type;
    actor.actionBlends = blends;
    type.actions = actions;
    type.behaviors = behaviors;
    for (int i = 0; i < 20; ++i)
        lists[i] = &events[i];
    type.eventLists = lists;
    actor.enemyTarget = &target;
    target.position.z = -100;
    actor.playerIndex = player ? 0 : 2;
    actor.action = 18;
    controlLocks = gameFlags = stageSignals = 0;
    roll = turns = hits = fire = dust = voice = shot = restores = volumeChanges = itemCode = placed = 0;
    volume = 0x3fff;
    played = nullptr;
}
int randomBelow(int limit)
{
    assert(roll >= 0 && roll < limit);
    return roll;
}
void playActorAnimation(Actor *current, int clip, int)
{
    current->animation = clip;
    current->flags &= ~AnimationEnded;
    current->lighting.frame = 0;
}
int playFrameEvents(Actor *, ActorFrameEvent *list)
{
    played = list;
    return 0;
}
void approachEnemyHeading(Actor *, float limit) { assert(limit == 1.5707964f); ++turns; }
void turnTowardTarget(Actor *) { ++turns; }
int hitPlayerBody(Actor *) { return hits; }
void playActorVoice(Actor *, int id) { voice = id; }
void playModelChannel(ModelLighting *, int channel, int sequence, int option)
{
    assert((channel == 0 || channel == 1) && option == 1);
    channels[channel] = sequence;
}
void oppositeMotionOffset(Actor *, int, float *, float *) { assert(false); }
void spawnMaterialEffect(Actor *current, const Vec4 *at)
{
    assert(at == &current->position);
    ++dust;
}
ArrowFire *startArrowFire(ModelLighting *model, float seconds, short side)
{
    assert(model == &actor.lighting && seconds == 3 && side == 1);
    ++fire;
    return nullptr;
}
void switchEnemyBehavior(Actor *current, int id, int behavior)
{
    assert(id == 34 && behavior == 18);
    current->enemyId = behavior;
}
void bindCameraSubject(short player, Actor *current, int mode, int id)
{
    assert(!player && current == &actor && mode == 49 && !(gameFlags & SplitScreen));
    shot = id;
}
void restoreCameraSubject(short player)
{
    assert(!player && !(gameFlags & SplitScreen));
    shot = 0;
    ++restores;
}
void limitMusicVolume(unsigned short left, unsigned short right)
{
    assert(left == right);
    volume = left;
    ++volumeChanges;
}
WorldItem *spawnItem(Actor *owner, int code, int mode)
{
    assert(owner == &actor && !mode && !itemCode);
    itemCode = code;
    return &item;
}
void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    assert(model == &actor.lighting && (joint == 1 || joint == 2 || joint == 3 || joint == 4 || joint == 7 || joint == 29));
    *out = {3, -75, 8, 1};
}
void placeWorldItem(WorldItem *world, const Vec4 *position)
{
    assert(world == &item && position->x == 3 && position->z == 8);
    assert(position->y == actor.position.y - 5);
    ++placed;
}

static void midpointInput()
{
    reset();
    actor.buttons = ButtonB;
    enemyMode = 1;
    clearBs11Input(&actor);
    assert(actor.buttons == ButtonB);
    enemyMode = 0;
    clearBs11Input(&actor);
    assert(!actor.buttons);
    for (auto read : {readBs08Swings, readBs10Swings, readEm08Swings}) {
        reset();
        actor.lighting.lastFrame = 41;
        read(&actor);
        assert(actor.behaviorPhase == 2);
        actor.behaviorPhase = 0;
        roll = 2;
        read(&actor);
        assert(actor.behaviorPhase == 1);
        actor.lighting.motionFrame = 20;
        read(&actor);
        assert(!actor.buttons);
        actor.lighting.motionFrame = 20.5f;
        read(&actor);
        assert(actor.buttons == ButtonX && actor.behaviorPhase == 2);
        actor.buttons = 0;
        actor.animation = read == readEm08Swings ? 118 : 117;
        read(&actor);
        assert(actor.behaviorPhase == 3);
        roll = 0;
        read(&actor);
        read(&actor);
        assert(actor.behaviorPhase == 5 && actor.buttons == ButtonX && turns == 7);
        actor.behaviorPhase = 3;
        roll = 1;
        actor.buttons = 0;
        read(&actor);
        assert(!actor.buttons && actor.behaviorPhase == 5);
    }
}

static void bs08Moves()
{
    reset();
    int list = 8;
    for (int clip : {116, 118, 120, 121, 122, 123, 124, 125, 173, 175, 189}) {
        actor.animation = clip;
        playBs08Events(&actor);
        assert(played == lists[list++]);
    }
    actor.animation = 174;
    played = nullptr;
    playBs08Events(&actor);
    assert(!played);
    bs08Grab(&actor);
    assert(actor.animation == 189);
    actor.flags |= AnimationEnded;
    bs08Grab(&actor);
    assert(played == lists[18] && actor.action == 3);

    for (int frame : {88, 89, 97, 98}) {
        reset(true);
        bs08DirectionalAttack(&actor);
        assert(actor.animation == 121);
        actor.lighting.frame = frame;
        actor.recentButtons = ButtonA | ButtonB;
        bs08DirectionalAttack(&actor);
        assert((actor.action == 57) == (frame == 89 || frame == 97));
    }
    for (int hit : {0, 1}) {
        reset();
        bs08Attack59(&actor);
        assert(actor.animation == 122);
        for (int frame : {109, 110, 133}) {
            actor.lighting.frame = frame;
            bs08Attack59(&actor);
            assert(turns == 1 && !fire && actor.phase == 1 && played == lists[12]);
        }
        hits = hit;
        actor.lighting.frame = hit ? 136 : 134;
        bs08Attack59(&actor);
        assert(actor.phase == 2 && dust == hit && fire == !hit);
        assert(actor.animation == (hit ? 123 : 122));
        actor.flags |= AnimationEnded;
        bs08Attack59(&actor);
        assert(actor.action == 3 && !actor.stateFlags && !(actor.flags & AnchorsSet));
        assert(channels[0] == 1 && channels[1] == 2);
    }
    for (unsigned keys : {0u, (unsigned)ButtonB, (unsigned)(ButtonB | ButtonX)}) {
        reset(true);
        bs08Special(&actor);
        actor.flags |= AnimationEnded;
        actor.pressedButtons = keys;
        bs08Special(&actor);
        if (!keys) {
            assert(actor.animation == 174 && actor.stanceTime == 599);
            for (int i = 0; i < 599; ++i)
                bs08Special(&actor);
            assert(!actor.stanceTime && actor.phase == 2);
            bs08Special(&actor);
        }
        assert(actor.animation == (keys & ButtonX ? 124 : 175) && actor.phase == 3);
        actor.flags |= AnimationEnded;
        bs08Special(&actor);
        assert(actor.action == 3);
    }
}

static void bs08Items()
{
    for (int split : {0, 1}) {
        for (int choice : {-1, 0, 35, 36, 45, 46, 80, 81, 99}) {
            reset();
            gameFlags = split ? SplitScreen : 0;
            actor.position.y = -20;
            actor.targetDistance = choice < 0 ? 249 : 250;
            bs08ItemStance(&actor);
            assert(controlLocks == 29 && actor.enemyId == 18 && volume == 1);
            assert(shot == (split ? 0 : 28));
            bs08ItemStance(&actor);
            actor.flags |= AnimationEnded;
            bs08ItemStance(&actor);
            if (choice < 0) {
                assert(actor.phase == 30 && actor.animation == 124);
                hits = 1;
                bs08ItemStance(&actor);
                assert(actor.phase == 50 && shot == (split ? 0 : 25) && !controlLocks);
                assert(volume == 0x3fff);
            } else {
                assert(actor.phase == 3 && actor.animation == 174);
                actor.flags |= AnimationEnded;
                bs08ItemStance(&actor);
                assert(actor.phase == 10 && actor.animation == 176);
                roll = choice;
                for (int frame : {158, 159, 180, 181, 195, 196}) {
                    actor.lighting.frame = frame;
                    bs08ItemStance(&actor);
                    assert(!!itemCode == (frame > 158) && (voice == 22) == (frame > 180));
                    assert(placed == (frame > 195));
                }
                assert(itemCode == (choice > 80 ? 3 : choice > 45 ? 9 : choice > 35 ? 14 : 11));
                assert(!actor.interactionItem && actor.phase == 3 && controlLocks == 16);
                for (int i = 2; i <= 8; ++i) {
                    actor.flags |= AnimationEnded;
                    bs08ItemStance(&actor);
                    assert(actor.attack.holdTime == i && actor.phase == (i == 8 ? 50 : 3));
                }
                assert(actor.animation == 175 && volume == 1);
            }
            actor.flags |= AnimationEnded;
            bs08ItemStance(&actor);
            assert(actor.action == 3 && !actor.stateFlags && !controlLocks && restores == !split);
            assert(volumeChanges == 2 && volume == 0x3fff);
        }
    }
}

static int charges, releases, arrows, directional, replacements;
static ActorAttachment equipment;
static WeaponEffect arrow;
Gatotu *createGatotu(Actor *owner, int slot)
{
    assert(owner == &actor && slot == actor.playerIndex);
    ++charges;
    return nullptr;
}
void releaseGatotu(int slot)
{
    assert(slot == actor.playerIndex);
    ++releases;
}
void turnTowardStick(Actor *, float limit) { assert(limit == 0.013962635f); ++turns; }
int useDirectionalAttack(Actor *) { return directional; }
void bs08Combo(Actor *) {}
void alternateCombo(Actor *) {}
float randomUnit() { return 0.5f; }
ActorAttachment *replaceAttachment(int id, int mode, ActorAttachment *current)
{
    assert(current == &equipment && mode == (id == 18 ? 4 : 5));
    ++replacements;
    equipment.id = id;
    return &equipment;
}
WeaponEffect *allocateWeaponEffect(int preset, unsigned short joint, ModelLighting *model, Actor *owner)
{
    assert(preset == 23 && joint == 7 && model == &actor.lighting && owner == &actor);
    ++arrows;
    arrow = {};
    return &arrow;
}

static void chargeAttack()
{
    struct ChargeCase { bool player; int mode, roll, ticks; };
    const ChargeCase cases[] = {
        {true, 0, 0, 119}, {true, 0, 0, 120},
        {false, 0, 65, 1}, {false, 0, 66, 120}, {false, 2, 66, 1}
    };
    for (int timing : {0, 1}) {
        for (const auto &test : cases) {
            bool player = test.player, full = test.ticks == 120;
            reset(player);
            if (timing)
                gameFlags |= Timing50Hz;
            enemyMode = test.mode;
            roll = test.roll;
            actor.buttons = player ? ButtonA | ButtonB : 0;
            charges = releases = 0;
            bs10Gatotu(&actor);
            assert(actor.animation == 122 && voice == 21 && !charges);
            assert(actor.behaviorTimer == (!player && full ? 120 : 0));
            actor.flags |= AnimationEnded;
            int ticks = test.ticks;
            for (int i = 1; i <= ticks; ++i) {
                if (player && i == ticks && !full)
                    actor.buttons = ButtonA;
                bs10Gatotu(&actor);
                assert(actor.attack.timer == i && actor.phase == (i < ticks ? 2 : 3));
            }
            assert(charges == 1 && releases == !full && actor.animation == 124);
            assert(actor.damage == (full ? 30 : 20) && actor.impactTime == actor.damage * 8);
            assert(voice == (full ? 23 : 22) && turns == (player ? 0 : ticks));
            assert(played == lists[12] && (actor.flags & AttackActive));
            for (int frame = 1; frame <= 26; ++frame) {
                actor.lighting.frame = frame;
                bs10Gatotu(&actor);
                assert(actorBodyCount == (full && frame >= 10 && frame < 23));
                assert(!!(actor.flags & AttackActive) == (frame < 23));
                assert((actor.movement.z < 0) == (frame > 6));
                if (actorBodyCount) {
                    assert(actorBodies[0] == &actor.attackBody && actor.attackBody.owner == &actor);
                    assert(actor.attackBody.damage == 20 && actor.attackBody.radius == 30);
                    assert(actor.attackBody.position.z == -92 - (frame - 10) * (timing ? 18 : 15));
                }
            }
            actor.flags |= AnimationEnded;
            bs10Gatotu(&actor);
            assert(actor.action == 3 && !actorBodyCount && !(actor.combatFlags & InhibitPatrolAction));
        }
    }
    reset();
    bs10Attack59(&actor);
    assert(actor.events == lists[7] && actor.animation == 128);
    for (int frame = 1; frame <= 80; ++frame) {
        float before = actor.movement.z;
        actor.lighting.frame = frame;
        bs10Attack59(&actor);
        assert((actor.movement.z < before) == (frame >= 30 && frame <= 45));
        assert(played != actor.events && played->type == FrameVisibility);
    }
    assert(!actor.slideSpeed);
    actor.flags |= AnimationEnded;
    bs10Attack59(&actor);
    assert(actor.action == 3 && channels[0] == 1 && channels[1] == 2);
}

static void bowAttack()
{
    for (int id : {16, 17, 21}) {
        reset(true);
        actor.attachment = &equipment;
        equipment.id = id;
        selectBs10Attack(&actor);
        assert(actor.updateAction == (id == 16 ? bs08Combo : alternateCombo));
    }
    for (int count : {0, 1, 2, 3}) {
        reset(true);
        actor.attachment = &equipment;
        equipment.id = 17;
        type.attachmentId = 9;
        if (count == 2)
            actor.animations = bs10Type94Animations;
        actor.buttons = RightTrigger;
        directional = 1;
        replacements = arrows = 0;
        roll = 29;
        selectBs10Attack(&actor);
        assert(actor.updateAction == bs10Bow && actor.phase == 2 && taskCount == 3);
        assert(actor.animation == 132 && equipment.id == 18 && arrows == 1);
        runTasks(0);
        assert(replacements == 1 && taskCount == 3);
        for (int i = 1; i <= count; ++i) {
            if (i > 1) {
                assert(actor.phase == 1);
                bs10Bow(&actor);
            }
            actor.flags |= AnimationEnded;
            bs10Bow(&actor);
            assert(actor.animation == 133 && actor.phase == 3 && arrows == i);
            actor.lighting.frame = 29;
            bs10Bow(&actor);
            assert(!arrow.flags);
            actor.lighting.frame = 30;
            bs10Bow(&actor);
            assert(arrow.flags == 2 && arrow.target.z == -492 && voice == 15);
            actor.pressedButtons = i < count || count == 3 ? ButtonX : 0;
            bs10Bow(&actor);
            bs10Bow(&actor);
            actor.flags |= AnimationEnded;
            bs10Bow(&actor);
        }
        if (!count)
            stageSignals = EndStage;
        else
            assert(actor.action == 3 && !actor.phase && arrows == count);
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2 && replacements == (count ? 2 : 1));
        assert(equipment.id == (!count ? 18 : count == 2 ? 9 : 17));
    }
}

static int sprays, splashes;
void playActorSound(unsigned short id, CollisionBody *owner)
{
    assert(owner == &actor && (id == 0xd0b || id == 1 || id == 26 || id == 62 ||
                              id == 0xc74 || id == 0xcac || id == 0xcad || id == 0xcae));
    if (id == 1)
        ++splashes;
}
BoBlood *createBoBlood(ModelLighting *model)
{
    assert(model == &actor.lighting);
    ++sprays;
    return nullptr;
}
void attachmentMatrix(Matrix4 *out, ModelLighting *parent, int joint, int mode)
{
    assert(parent == &actor.lighting && joint == 9 && mode == 1);
    *out = identity;
    out->rows[3] = {100, 200, 300, 1};
}

static void bs11Attacks()
{
    for (auto attack : {bs11Combo, bs11DirectionalAttack, bs11Attack58}) {
        reset();
        int list = attack == bs11Combo ? 8 : attack == bs11DirectionalAttack ? 10 : 12;
        attack(&actor);
        assert(played == lists[list] && (actor.flags & AnchorsSet));
        if (list < 12) {
            int first = actor.animation;
            actor.flags |= AnimationEnded;
            attack(&actor);
            assert(actor.animation == first + 1 && actor.phase == 2);
            played = nullptr;
            attack(&actor);
            assert(!played);
            actor.flags |= AnimationEnded;
            attack(&actor);
            assert(actor.animation == first + 2 && played == lists[list + 1]);
        }
        actor.flags |= AnimationEnded;
        attack(&actor);
        assert(actor.action == 3 && !(actor.flags & AnchorsSet));
    }

    for (int timing : {0, 1}) {
        reset();
        if (timing)
            gameFlags |= Timing50Hz;
        actor.flags |= AnimationBlending;
        sprays = splashes = 0;
        bs11BloodAttack(&actor);
        assert(actor.animation == 122 && !sprays && !actorBodyCount);
        actor.flags &= ~AnimationBlending;
        for (int frame = 1; frame <= 24; ++frame) {
            actor.lighting.frame = frame;
            bs11BloodAttack(&actor);
            assert(sprays == frame / 16 && splashes == sprays);
            assert(actorBodyCount == (frame == 24));
        }
        AttackPulse *body = (AttackPulse *)actorBodies[0];
        assert(body->owner == &actor && body->damage == 5 && body->radius == 100);
        assert(body->position.x == -297 && body->position.y == -75);
        int life = timing ? 8 : 10;
        for (int i = 0; i < life; ++i)
            runTasks(0);
        assert(actorBodyCount == 1 && body->timer == life);
        runTasks(0);
        assert(!actorBodyCount && body->phase == 3);
        for (int i = 0; i < 3; ++i)
            runTasks(0);
        assert(taskCount == 2);
        actor.lighting.frame = 32;
        bs11BloodAttack(&actor);
        assert(sprays == 2 && actorBodyCount == 1);
        ((AttackPulse *)actorBodies[0])->hit = 1;
        runTasks(0);
        assert(!actorBodyCount);
        stageSignals = EndStage;
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2);
    }
}

#include "bs04_attacks.cpp"

int main()
{
    initView();
    midpointInput();
    bs08Moves();
    bs08Items();
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initBodyLists();
    chargeAttack();
    bowAttack();
    bs11Attacks();
    bs04Attacks();
}
