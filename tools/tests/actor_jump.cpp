#include "actor_events.h"
#include "actor_fall.h"
#include "actor_terrain.h"
#include "attack_selection.h"
#include "camera_control.h"
#include "character.h"
#include "enemy.h"
#include "item_use.h"
#include "player_motion.h"
#include "save.h"
#include "item_manager.h"
#include "results.h"
#include "screen.h"
#include "test_view.h"
#include <cassert>
#include <initializer_list>

unsigned gameFlags, inputCodes;
short currentStage;
MissionStats missionStats[2];
unsigned short activeSkills[2];
static Actor actor;
static ActorType type;
static ActorAttachment weapon;
static ActorAnimation animations[240];
static ActionBlend blends[80];
static ActorAction actions[90], behaviors[10];
static ActorFrameEvent tracks[17], *lists[17], *played;
static int sound, shake, ceiling, correct, kick, stealth, effect;
static float clearance;

void idleActor(Actor *) {}
int clearActorFloor(Actor *, float distance) { clearance = distance; return 1; }
int clearActorCeiling(Actor *) { ++ceiling; return 1; }
int clearFallCeiling(Actor *, float distance) { clearance = distance; return 1; }
int correctActorCeiling(Actor *, const Vec4 *at, short mode)
{
    assert(at->y == 95 && mode == 1);
    ++correct;
    return 1;
}
void jointPosition(Vec4 *out, ModelLighting *, int index)
{
    out->y = index == 1 ? 10 : 15;
}
int tryWallKick(Actor *source)
{
    if (kick)
        setActorAction(source, 20);
    return kick;
}
Actor *tryAirStealthAttack(Actor *) { return stealth ? &actor : nullptr; }
void shakeCamera(int player, int index, int mode, const Vec4 *at)
{
    assert(player == -1 && index == 1 && mode == 0 && at == &actor.lighting.position);
    ++shake;
}
void playActorSound(unsigned short id, CollisionBody *) { sound = id; }
void setModelEffect(ModelLighting *, short first, short second)
{
    assert(!first && !second);
    ++effect;
}
void playActorAnimation(Actor *source, int id, int blend)
{
    source->animation = id;
    source->lighting.frame = 0;
    source->lighting.motionFrame = 0;
    source->flags &= ~(AnimationEnded | AnimationBlending);
    if (blend)
        source->flags |= AnimationBlending;
}
int playFrameEvents(Actor *, ActorFrameEvent *events) { played = events; return 0; }

static void reset(int action)
{
    actor = {};
    type = {};
    weapon.id = 1;
    type.actions = actions;
    type.behaviors = behaviors;
    type.eventLists = lists;
    type.height = 160;
    actor.type = &type;
    actor.animations = animations;
    actor.attachment = &weapon;
    actor.actionBlends = blends;
    actor.stagePosition.y = 100;
    actor.health = 2;
    setActorAction(&actor, action);
    activeSkills[0] = gameFlags = 0;
    shake = sound = ceiling = correct = kick = stealth = effect = 0;
    played = nullptr;
    clearance = 0;
}

static bool near(float a, float b) { return a - b < 0.0001f && b - a < 0.0001f; }

static void takeoff()
{
    for (int running : {0, 1}) {
        reset(30 + running);
        actor.stickSpeed = running;
        actor.flags |= 64;
        actor.forwardOffset = 3;
        animations[68 + running].modelId = running ? 6 : 0;
        ActorAction jump = running ? runningJump : standingJump;
        jump(&actor);
        assert(actor.jump.profile == &playerJumps[running]);
        assert(actor.jump.startHeight == 100 && actor.lighting.position.z == -3);
        assert(actor.animation == 68 + running && actor.phase == 1 + running);
        assert(actor.events == (running ? ayameJumpEvents : jumpEvents));
        if (!running) {
            jump(&actor);
            assert(actor.phase == 1);
            actor.flags |= AnimationEnded;
            jump(&actor);
            assert(actor.animation == 69 && actor.phase == 2);
        }
        jump(&actor);
        assert(actor.postAction == advanceJump && actor.cameraMode == 14);
        actor.postAction(&actor);
        assert(near(actor.movement.y, -13.7f) && near(actor.dropSpeed, 13));
        assert(near(actor.movement.z, running ? -2.4f - 3.6f * 0.994f : 0));
        actor.lighting.frame = 10;
        actor.recentButtons = ButtonA;
        actor.lighting.position.y = 0;
        jump(&actor);
        assert(actor.phase == 3 && actor.action == 30 + running);
        actor.lighting.frame = 11;
        actor.lighting.position.y = -1;
        jump(&actor);
        assert(actor.phase == 0 && actor.action == 35 && !(actor.flags & 0x100000));
        doubleJump(&actor);
        assert(actor.jump.profile == &playerJumps[2] && actor.animation == 79);
        assert(sound == 1010 && ceiling == 1 && near(actor.speedDecay, running ? 8.4f : 0));
        doubleJump(&actor);
        actor.flags |= ActorLanded;
        doubleJump(&actor);
        assert(actor.phase == 5 && actor.events == longFallEvents && actor.animation == 80);
        actor.recentButtons = 0;
        actor.flags |= AnimationEnded;
        doubleJump(&actor);
        assert(actor.action == 3 && played == longFallEvents && (actor.lighting.motionFlags & 0x200));
    }
    reset(31);
    weapon.id = 5;
    runningJump(&actor);
    assert(near(actor.dropSpeed, 13.7f * 0.8f));
    reset(32);
    backJump(&actor);
    assert(clearance == -50 && near(cosine(actor.launchHeading), -1));
    backJump(&actor);
    assert(actor.cameraMode == 12 && !(actor.flags & 0x100000));
}

static void flight()
{
    for (int pal : {0, 1}) {
        reset(36);
        gameFlags = pal ? Timing50Hz : 0;
        flipJump(&actor);
        flipJump(&actor);
        actor.dropSpeed = -80;
        actor.postAction(&actor);
        float limit = pal ? 35 : 45;
        assert(actor.movement.y == limit && near(actor.dropSpeed, -limit - (pal ? 0.45f : 0.375f)));
        assert((actor.flags & 0x440080) == 0x440000);
        actor.lighting.frame = 38;
        flipJump(&actor);
        assert(actor.jump.turnPhase == 0);
        actor.lighting.frame = 39;
        flipJump(&actor);
        assert(actor.jump.turnPhase == 1 && near(cosine(actor.viewHeading), -1));
        actor.flags |= ActorLanded;
        actor.landingPosition.y = 280 + pal;
        flipJump(&actor);
        assert(near(cosine(actor.lighting.rotation.y), -1));
        assert(actor.events == (pal ? longFallEvents : landingEvents));
    }
    for (auto jump : {standingJump, runningJump, flipJump}) {
        reset(30);
        actor.preAction = actor.postAction = advanceJump;
        actor.stateFlags = 0x200;
        actor.recentButtons = ButtonA | ButtonB;
        activeSkills[0] = WrathOfHeaven;
        jump(&actor);
        assert(actor.action == 57 && !actor.stateFlags);
        assert(actor.preAction == idleActor && actor.postAction == idleActor);
    }
    reset(35);
    doubleJump(&actor);
    actor.pressedButtons = ButtonA;
    actor.flags |= MovementBlocked;
    actor.contactNormal.z = -1;
    actor.lighting.frame = 7;
    doubleJump(&actor);
    assert(actor.action == 35);
    actor.lighting.frame = 8;
    actor.changeFlags = 2;
    doubleJump(&actor);
    assert(actor.action == 35);
    actor.changeFlags = 0;
    doubleJump(&actor);
    assert(actor.action == 37 && actor.postAction == idleActor);
    wallRebound(&actor);
    assert(near(cosine(actor.launchHeading), 1) && clearance == 50 && actor.animation == 56);
    actor.flags |= AnimationEnded;
    wallRebound(&actor);
    assert(actor.phase == 2 && actor.animation == 83 && actor.postAction == advanceWallRebound);
    actor.dropSpeed = -1;
    actor.postAction(&actor);
    assert(near(actor.movement.z, -1.5f - 4.5f * 0.98f));
    actor.buttons = ButtonX;
    stealth = 1;
    wallRebound(&actor);
    assert(actor.action == 37);
    stealth = 0;
    wallRebound(&actor);
    assert(actor.action == 54);

    reset(31);
    runningJump(&actor);
    actor.lighting.frame = 8;
    actor.flags |= MovementBlocked;
    actor.pressedButtons = ButtonA;
    runningJump(&actor);
    assert(actor.action == 31);
    kick = 1;
    runningJump(&actor);
    assert(actor.action == 20);
}

static void landing()
{
    reset(30);
    actor.buttons = LeftTrigger;
    assert(tryLandingInput(&actor) && actor.action == 16);
    actor.buttons = RightTrigger;
    assert(!tryLandingInput(&actor));
    actor.recentButtons = ButtonA;
    assert(tryLandingInput(&actor) && actor.action == 36);
    actor.stickSpeed = 1;
    assert(tryLandingInput(&actor) && actor.action == 19);
    actor.buttons = 0;
    actor.stickHeading = 2;
    assert(tryLandingInput(&actor) && actor.action == 31 && actor.lighting.rotation.y == 2);
    actor.stickSpeed = 0;
    assert(tryLandingInput(&actor) && actor.action == 30);

    actor.playerIndex = 2;
    actor.stateFlags = 2;
    actor.queuedInput = 0x300;
    actor.buttons = LeftTrigger | Up;
    assert(tryLandingInput(&actor) && actor.action == 17 && !actor.stateFlags);
    actor.buttons = Up | Down;
    assert(tryLandingInput(&actor) && actor.action == 35);
    enemyDoubleJump(&actor);
    assert(actor.jump.profile == &enemyJumps[2] && actor.events == enemyDoubleJumpEvents);
    actor.queuedInput = 0x200;
    assert(tryLandingInput(&actor) && actor.action == 36);
    enemyFlipJump(&actor);
    assert(actor.jump.profile == &playerJumps[4]);
    actor.queuedInput = 0;
    assert(tryLandingInput(&actor) && actor.action == 31);
    enemyRunningJump(&actor);
    assert(actor.jump.profile == &enemyJumps[1] && actor.animation == 69);
    actor.buttons = Down;
    assert(tryLandingInput(&actor) && actor.action == 32);
    enemyBackJump(&actor);
    assert(actor.jump.profile == &enemyJumps[3]);
    actor.buttons = 0;
    assert(tryLandingInput(&actor) && actor.action == 30);
    enemyStandingJump(&actor);
    assert(actor.jump.profile == enemyJumps);
    setActorAction(&actor, 30);
    actor.buttons = Up;
    enemyStandingJump(&actor);
    assert(actor.jump.profile == &enemyJumps[1] && actor.animation == 68);
    setActorAction(&actor, 33);
    sideJump(&actor);
    assert(actor.jump.profile == &enemyJumps[1] && actor.animation == 69);
}

static void strike()
{
    for (int i = 0; i < 17; ++i)
        lists[i] = &tracks[i];
    for (int appearance = 0; appearance <= 112; ++appearance) {
        for (int id : {1, 5}) {
            reset(54);
            type.appearance = appearance;
            weapon.id = id;
            bool heavy = appearance < 3 && id == 5;
            airAttack(&actor);
            assert(actor.animation == (heavy ? 127 : 105) && correct == 1);
            if (appearance == 59 || appearance == 60)
                assert(actor.events == lists[13] && !(actor.lighting.motionFlags & 1));
            if (appearance == 36 || appearance == 38 || appearance == 39)
                assert(actor.events == lists[16]);
            if (appearance == 102)
                assert(actor.events == lists[12]);
            actor.flags |= ActorLanded;
            airAttack(&actor);
            assert(ceiling == 1 && shake == 1 && actor.phase == 3 && actor.animation == (heavy ? 128 : 106));
            switch (appearance) {
            case 0: case 1: case 2:
                assert(actor.damageFlags == (heavy ? 73u : 0u));
                assert(actor.damage == 10 && actor.impactTime == (heavy ? 240 : 80));
                break;
            case 3: case 5: case 6: case 7: case 15: case 20: case 23: case 25:
            case 30: case 31: case 36: case 37: case 38: case 39:
                assert((actor.flags & AttackActive) && actor.damageFlags == 9);
                break;
            default:
                assert(!(actor.flags & AttackActive));
            }
            airAttack(&actor);
            assert(actor.phase == 3);
            actor.flags &= ~AnimationBlending;
            airAttack(&actor);
            assert(actor.phase == 4 && !(actor.flags & AttackActive));
            actor.flags |= AnimationEnded;
            airAttack(&actor);
            assert(actor.action == 3);
        }
    }
    reset(54);
    actor.previousAction = 22;
    actor.lighting.modelId = 17;
    airAttack(&actor);
    assert(!correct);
    actor.lighting.motionFrame = 5;
    airAttack(&actor);
    assert(actor.phase == 2);
    beginAttack(&actor, 18, 73, 0x10000, 30);
    actor.flags |= ActorLanded;
    airAttack(&actor);
    assert(actor.damage == 18 && actor.damageFlags == 73);
    airAttack(&actor);
    assert(effect == 1);
}

SaveBuffer gameSave;
float healthBeforeChange[2], healthAfterChange[2];
static int calls, items, cuts, recovery, warnings, strength, duration, noise;
static float charge;

int applyActorDamage(Actor *target, float damage, CollisionBody *source, unsigned flags)
{
    assert(&actor == target && source == &actor && !flags);
    charge = damage;
    target->health -= damage;
    return target->health < 1;
}
void createCutEffect(Actor *target, ModelLighting *model, unsigned short joint, Vec4 *v, short mode)
{
    assert(target == &actor && model == &actor.lighting && joint == 9 && mode == 2);
    assert(!v->x && !v->y && v->z == -1 && !v->w);
    ++cuts;
}
void playerKnockdown(Actor *) { recovery = 1; }
void enemyKnockdown(Actor *) { recovery = 2; }
void advanceFall(Actor *) {}
int playItemAlert(CollisionBody *source, short index) { assert(source == &actor && !index); return ++calls; }
int useActorItem(Actor *a)
{
    assert(a->itemMotion.animation == 169 && a->itemMotion.resumeAnimation == 168);
    assert(a->itemMotion.resumeState == 2 && a->itemMotion.side == 8);
    return ++items;
}
void vibrate(int player, short small, short large, int time)
{
    assert(!player);
    if (small)
        assert(small == 1 && large == 100 && time == 30);
    else if (large)
        ++warnings;
    strength = large;
    duration = time;
}
void recordNoise(const Vec4 *at, float range)
{
    assert(at == &actor.lighting.position && range == 4000000);
    ++noise;
}

static void feigning()
{
    for (int bank : {5, 6, 9}) {
        for (int protect : {0, 1}) {
            reset(21);
            cuts = recovery = 0;
            charge = 0;
            gameFlags = protect ? Timing50Hz : 0;
            animations[164].bank = animations[165].bank = bank;
            actor.statusFlags = protect;
            actor.health = 100;
            feignDeath(&actor);
            assert(actor.phase == 1 && actor.animation == 164 && actor.cameraMode == 49);
            actor.lighting.frame = 41;
            feignDeath(&actor);
            assert(!cuts && !charge);
            actor.lighting.frame = 42;
            feignDeath(&actor);
            assert(cuts == 1 && charge == (protect ? 10.5f : 15.0f) && sound == 1);
            assert(actor.lastAttacker == &actor && actor.phase == 2);
            actor.lighting.frame = 151;
            feignDeath(&actor);
            assert(actor.phase == 3 && actor.stateFlags == 0x80000000 && cuts == 1);
            actor.flags |= AnimationEnded;
            feignDeath(&actor);
            assert(actor.phase == 4 && actor.animation == 41 && actor.cameraMode == 0);
            float initial = actor.health;
            feignDeath(&actor);
            assert(near(actor.health, initial - (protect ? 0.04f : 0.033333335f)));
            assert(healthBeforeChange[0] == initial && healthAfterChange[0] == actor.health);
            actor.health = 1.01f;
            feignDeath(&actor);
            assert(actor.health == 1 && actor.phase == 4);
            actor.recentButtons = protect ? ButtonB | ButtonX : ButtonX;
            feignDeath(&actor);
            if (protect) {
                assert(actor.phase == 6 && actor.impact.downAnimation == 41 && actor.impact.getUpAnimation == 42);
                feignDeath(&actor);
                assert(recovery == 1);
                actor.playerIndex = 2;
                feignDeath(&actor);
                assert(recovery == 2);
            } else {
                assert(actor.phase == 5 && actor.animation == 165);
                actor.flags |= AnimationEnded;
                feignDeath(&actor);
                assert(actor.action == 3 && !actor.stateFlags);
                assert(near(actor.lighting.rotation.y, bank == 9 ? 0.0f : 2.2299898f - 2.268928f));
            }
        }
    }
}

static void hanging()
{
    for (int pal : {0, 1}) {
        int rate = pal ? 50 : 60;
        int cost = pal ? 6 : 5;
        reset(22);
        gameFlags = pal ? Timing50Hz : 0;
        actor.buttons = LeftTrigger;
        actor.ceilingStamina = 6000;
        actor.stickAxes.all = 0x04040404;
        warnings = noise = 0;
        ceilingCling(&actor);
        assert(actor.animation == 166 && actor.phase == 1 && actor.warningDelay == 14 * rate);
        actor.flags |= AnimationEnded;
        for (int frame = 1; frame <= 20 * rate; ++frame) {
            rechargeActor(&actor);
            ceilingCling(&actor);
            assert(actor.phase == 2 && actor.ceilingStamina == 6000 - frame * cost);
            int pulses = frame <= rate * 14 ? 0 : 1 + (frame - rate * 14 - 1) / (rate + 1);
            assert(warnings == pulses);
            if (warnings)
                assert(duration == rate && strength == 50 + 15 * (warnings - 1));
        }
        ceilingCling(&actor);
        assert(actor.phase == 20 && actor.animation == 167 && sound == 67 && !strength && duration == 1);
        actor.flags |= AnimationEnded;
        ceilingCling(&actor);
        assert(actor.phase == 21 && actor.postAction == advanceFall);
        rechargeActor(&actor);
        assert(actor.ceilingStamina == 5 * cost);
        gameSave.data.difficulty = 2;
        actor.buttons = pal ? LeftTrigger : 0;
        actor.flags |= ActorLanded;
        actor.stagePosition.y = 350;
        actor.landingPosition.y = 701;
        ceilingCling(&actor);
        assert(actor.phase == 22 && actor.events == longFallEvents && actor.animation == (pal ? 70 : 84));
        assert(noise == !pal);
        actor.flags |= AnimationEnded;
        ceilingCling(&actor);
        assert(actor.action == (pal ? 16 : 3));
    }

    reset(22);
    actor.buttons = LeftTrigger;
    actor.ceilingStamina = 6000;
    ceilingCling(&actor);
    actor.flags |= AnimationEnded;
    actor.recentButtons = ButtonB;
    activeSkills[0] = MimicAnimals;
    ceilingCling(&actor);
    assert(actor.phase == 100);
    actor.recentButtons = 0;
    ceilingCling(&actor);
    assert(actor.phase == 101 && actor.animation == 171);
    actor.lighting.frame = 32;
    ceilingCling(&actor);
    assert(!calls);
    ++actor.lighting.frame;
    ceilingCling(&actor);
    assert(calls == 1 && actor.phase == 102);
    actor.flags |= AnimationEnded;
    ceilingCling(&actor);
    assert(actor.phase == 2 && actor.animation == 168);
    actor.recentButtons = ButtonY;
    actor.stickSpeed = 1;
    actor.lastStickHeading = 1.5707964f;
    ceilingCling(&actor);
    assert(items == 1 && actor.lighting.rotation.y > 0);
    actor.buttons = 0;
    ceilingCling(&actor);
    assert(actor.phase == 20 && actor.ceilingStamina > 0);
}

int main()
{
    takeoff();
    flight();
    landing();
    strike();
    feigning();
    hanging();
}
