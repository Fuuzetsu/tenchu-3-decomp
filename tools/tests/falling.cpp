// Shared with ledges.cpp to exercise the handoff to both action 28 callbacks.
#include "actor_fall.h"
#include "body_list.h"
#include "camera_control.h"
#include "character.h"
#include "frame_effects.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "stealth.h"

unsigned gameFlags, inputCodes;
unsigned short activeSkills[2];
MissionStats missionStats[2];
SaveBuffer gameSave;
CollisionBody *playerBodies[2], **actorBodies;
short actorBodyCount;

static ActorAttachment attachment;
static ActorType otherType;
static CollisionBody *bodies[3];
static int buzz, noise, attempts, dust, shakes, footstep, voice;
static Actor *stealthTarget;

Actor *tryStealthAttack(Actor *owner, Actor **list, int count)
{
    assert(owner == &actor && (void *)list == bodies && count == actorBodyCount);
    ++attempts;
    return stealthTarget;
}

void vibrate(int player, short small, short large, int frames)
{
    assert(player == actor.playerIndex && small == 1 && large == 100 && frames == 30);
    ++buzz;
}

void recordNoise(const Vec4 *position, float range)
{
    assert(position == &actor.lighting.position && range == 4000000);
    ++noise;
}

void dustyJointEffect(Actor *owner, unsigned short joint)
{
    assert(owner == &actor && joint == 3);
    ++dust;
}

void shakeCamera(int player, int index, int type, const Vec4 *source)
{
    assert(player == -1 && index == 1 && type == 0 && source == &actor.stagePosition);
    ++shakes;
}

void playFootstep(Actor *owner, int step)
{
    assert(owner == &actor);
    footstep = step;
}

void playActorVoice(Actor *owner, int index)
{
    assert(owner == &actor);
    voice = index;
}

static void setupFall(bool enemy = false)
{
    reset();
    actions[20] = wallKickAction;
    actions[28] = enemy ? enemyFallAction : playerFallAction;
    type.behaviors = actions;
    type.height = 180;
    actor.animations = animations;
    actor.actionBlends = blends;
    actor.playerIndex = enemy ? 2 : 0;
    actor.position = actor.stagePosition = {0, 0, 0, 1};
    actor.lighting.localMin.y = -130;
    actor.attachment = &attachment;
    actor.flags = AttackActive | GuardActive;
    actor.lighting.renderFlags = 0x100000;
    gameFlags = 0;
    gameSave.data = {};
    activeSkills[0] = 0;
    attachment.id = 1;
    actorBodies = bodies;
    actorBodyCount = 0;
    playerBodies[0] = playerBodies[1] = nullptr;
    root = {0, -50, 0, 1};
    attempts = buzz = noise = eventFrame = dust = voice = shakes = footstep = 0;
    stealthTarget = nullptr;
    setActorAction(&actor, 28);
}

static void checkGravity()
{
    for (unsigned rate : {0u, unsigned(Timing50Hz)}) {
        setupFall();
        gameFlags = rate;
        actor.lighting.rotation.x = 0.5f;
        actor.updateAction(&actor);
        assert(actor.phase == 1 && actor.animation == 63 && actor.cameraMode == 12);
        assert(actor.postAction == advanceFall && actor.fallDelay == -1);
        assert(actor.preAction == levelGrapplePitch && actor.turnGoal == 0.5f);
        assert(actor.dropSpeed == 7.7f && actor.dropAcceleration == 0.2f);
        assert(!(actor.flags & (ActorLanded | GuardActive | AttackActive)));
        actor.stickSpeed = 1;
        actor.postAction(&actor);
        assert(std::fabs(actor.movement.y - (rate ? 9.48f : 7.9f)) < 1e-5f);
        assert(actor.movement.z == -3.6f && (actor.flags & 0x40000));
        actor.flags &= ~0x40000;
        actor.movement = {};
        actor.dropSpeed = -60;
        actor.postAction(&actor);
        assert(actor.dropSpeed == (rate ? -35 : -45) && actor.movement.y == (rate ? -42 : -45));
        assert(!(actor.flags & 0x40000));
    }

    setupFall();
    actor.flags |= 0x200400;
    actor.dropSpeed = 6;
    actor.dropAcceleration = 1;
    actor.buttons = ButtonX;
    actor.stagePosition.y = 1;
    actor.updateAction(&actor);
    assert(actor.cameraMode == 11 && actor.postAction == delayFall && actor.fallDelay == 10);
    for (int i = 0; i < 10; ++i) {
        actor.postAction(&actor);
        actor.updateAction(&actor);
        assert(actor.action == 28 && actor.movement.y == 0 && actor.position.y == -50);
    }
    actor.postAction(&actor);
    assert(actor.fallDelay == -1 && actor.movement.y == 7);
    actor.updateAction(&actor);
    assert(actor.action == 54);

    placePlatform(0x40000, 50, 0);
    platform.top.a.x = 50;
    platform.top.c.x = -50;
    platform.top.normal.y = -1;
    root = {0, 30, 20, 1};
    assert(clearFallCeiling(&actor, -80));
    // The trace starts one normal behind the joint, 31 units from this plane.
    assert(work.lineDistance == 31 && actor.movement.y == 49 && actor.position.y == 30);
}

static void checkLandings()
{
    for (bool enemy : {false, true}) {
        for (bool trigger : {false, true}) {
            for (int difficulty : {1, 2}) {
                for (int distance : {600, 601}) {
                    setupFall(enemy);
                    gameSave.data.difficulty = difficulty;
                    actor.stateFlags = 32;
                    actor.lighting.rotation.x = 0.25f;
                    actor.updateAction(&actor);
                    assert(!(actor.lighting.renderFlags & 0x100000));
                    assert(actor.lighting.rotation.x == (enemy ? 0.25f : 0));
                    actor.flags |= ActorLanded;
                    actor.buttons = trigger ? LeftTrigger : 0;
                    actor.lighting.position.y = distance == 600 ? 181 : 180;
                    actor.landingPosition.y = distance;
                    actor.updateAction(&actor);
                    bool hard = !trigger && distance > 600;
                    assert(actor.phase == 2 && actor.animation == (hard ? 84 : 70));
                    assert(actor.landingBlend == (hard ? 68 : 10));
                    assert(actor.events == (distance == 600 ? longFallEvents : landingEvents));
                    assert(actor.lighting.position.y == distance && actor.postAction == idleActor);
                    assert(bool(actor.flags & AnchorsSet) == hard);
                    assert(buzz == (hard && !enemy) && noise == (hard && !enemy && difficulty == 2));
                    actor.updateAction(&actor);
                    if (!enemy && trigger) {
                        assert(actor.action == 16 && actor.animation == 135 && !eventFrame);
                    } else {
                        assert(eventFrame == 2);
                        actor.flags |= AnimationEnded;
                        actor.updateAction(&actor);
                        assert(actor.action == 3 && actor.animation == 12 && !(actor.flags & AnchorsSet));
                    }
                }
            }
        }
    }

    setupFall();
    type.character = 86;
    actor.flags |= ActorLanded;
    actor.lighting.modelId = 43;
    actor.buttons = LeftTrigger;
    actor.updateAction(&actor);
    assert(actor.phase == 2 && (actor.lighting.renderFlags & 0x100000));
    actor.updateAction(&actor);
    assert(actor.action == 28 && eventFrame == 2);

    startHang();
    actions[28] = playerFallAction;
    actor.ledge.canRelease = 1;
    actor.buttons = Down;
    hangLedgeAction(&actor);
    assert(actor.action == 27);
    actor.updateAction(&actor);
    assert(actor.phase == 1 && actor.fall.startHeight == 60 && (actor.flags & 0x80));
    // The next release tick interprets 60.0f as two 16-bit counters.
    actor.updateAction(&actor);
    assert(!(actor.flags & 0x80) && actor.ledge.dropPhase == 1 && actor.ledge.dropTime == 0x4271);
}

static void setupKick()
{
    setupFall();
    target = {};
    target.type = &otherType;
    target.position = {0, 200, 200, 1};
    target.health = 1;
    target.category = 1000;
    competitor = target;
    competitor.category = 2;
    actor.contactNormal.z = 1;
    actor.flags |= MovementBlocked;
    actor.buttons = actor.recentButtons = ButtonX;
    activeSkills[0] = WallKick;
    bodies[0] = nullptr;
    bodies[1] = &target;
    bodies[2] = &competitor;
    actorBodyCount = 3;
    playerBodies[1] = &competitor;
}

static void checkTargeting()
{
    setupKick();
    assert(findWallTarget(&actor, 0) == &target);
    for (int stage = 9; stage <= 16; ++stage) {
        currentStage = stage;
        bool versus = stage >= 10 && stage < 16;
        assert(isVersusStage() == versus);
        assert(findWallTarget(&actor, 0) == (versus ? &competitor : &target));
    }
    currentStage = 10;
    competitor.combatFlags = 0x4000;
    assert(findWallTarget(&actor, 0) == &target);
    assert(!findWallTarget(&actor, pi));
    float distance = 0;
    for (int category : {0, 1, 9, 10, 999, 1000, 9999, 10000}) {
        target.category = category;
        bool allowed = (category > 0 && category < 10) || (category >= 1000 && category < 10000);
        assert(wallTargetInRange(&actor, &target, &distance, 360000) == allowed);
    }
    target.category = 1000;
    target.position = {600, -300, 0, 1};
    assert(wallTargetInRange(&actor, &target, &distance, 360000) && distance == 360000);
    target.position.x = 601;
    assert(!wallTargetInRange(&actor, &target, &distance, 360000) && distance == 361201);
    target.position.y = 301;
    assert(!wallTargetInRange(&actor, &target, &distance, 360000) && distance == 301);

    setupKick();
    stealthTarget = &target;
    assert(!tryAirStealthAttack(&actor) && !attempts);
    currentStage = 22;
    assert(tryAirStealthAttack(&actor) == &target && attempts == 1);
    currentStage = 0;
    gameSave.data.settings[0] = 1;
    gameFlags = SplitScreen;
    type.character = 3;
    assert(!tryAirStealthAttack(&actor));
    type.character = Tesshu;
    for (int id : {17, 21}) {
        attachment.id = id;
        assert(!tryAirStealthAttack(&actor));
    }
    attachment.id = 1;
    actor.updateAction(&actor);
    assert(attempts == 2 && actor.action == 28);
    stealthTarget = nullptr;
    actor.updateAction(&actor);
    assert(attempts == 3 && actor.action == 20);

    setupKick();
    actor.changeFlags = 2;
    assert(!prepareWallKick(&actor));
    actor.changeFlags = 0;
    actor.rotation.y = pi;
    assert(!prepareWallKick(&actor));
    actor.rotation.y = 0;
    actorBodyCount = 0;
    assert(prepareWallKick(&actor));
    assert(std::fabs(actor.wallKick.pitch - std::sin(pi / 4)) < 1e-5f);
    actorBodyCount = 2;
    for (int height : {0, 200, 300}) {
        target.position.y = height;
        target.position.z = height == 300 ? 10 : 200;
        assert(prepareWallKick(&actor));
        float pitch = height == 0 ? 0.5f : height == 200 ? pi / 4 : std::sin(1.3962635f);
        assert(std::fabs(actor.wallKick.pitch - pitch) < 1e-5f);
        assert(std::fabs(actor.wallKick.direction.y - std::sin(pitch)) < 1e-5f);
    }
}

static void checkKickMotion()
{
    for (unsigned rate : {0u, unsigned(Timing50Hz)}) {
        for (int model : {1, 6}) {
            setupKick();
            gameFlags = rate;
            animations[75].modelId = model;
            actor.updateAction(&actor);
            assert(actor.updateAction == wallKickAction && actor.action == 20);
            assert(actor.preAction == idleActor && actor.postAction == idleActor);
            actor.updateAction(&actor);
            assert(actor.animation == 73 && actor.phase == 1 && actor.lighting.position.y == -50);
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(eventFrame == 4 && sound == 24 && actor.animation == 74 && actor.cameraMode == 5);
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(actor.animation == 75 && voice == 17 && (actor.flags & AttackActive));
            assert(actor.damage == 10 && actor.damageFlags == (model == 6 ? 0x1040 : 0xa11041));
            assert(actor.impactTime == 80 && (actor.combatFlags & 64));
            actor.updateAction(&actor);
            assert(std::fabs(actor.movement.y - (8 * std::sqrt(0.5f) + 2)) < 1e-5f);
            assert(actor.wallKick.speed == 8.8f);
            actor.wallKick.speed = 70;
            actor.updateAction(&actor);
            assert(actor.movement.y == (rate ? 35 : 45) && actor.wallKick.speed == actor.movement.y);
            actor.flags |= ActorLanded;
            actor.landingPosition.y = 300;
            actor.updateAction(&actor);
            assert(actor.phase == 4 && actor.animation == 76 && actor.lighting.position.y == 300);
            assert(!(actor.flags & AttackActive) && !(actor.combatFlags & 64));
            assert(shakes == 1 && footstep == 7 && actor.slideSpeed == 9);
            for (int i = 0; i < (rate ? 11 : 13); ++i) {
                assert(actor.phase == 4 && actor.slideTime == i);
                actor.updateAction(&actor);
            }
            assert(dust == (rate ? 4 : 5) && actor.animation == 77 && (actor.flags & AnchorsSet));
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(actor.action == 3 && actor.animation == 12 && !(actor.flags & AnchorsSet));
        }
    }
}

static void checkFalling()
{
    checkGravity();
    checkLandings();
    checkTargeting();
    checkKickMotion();
}
