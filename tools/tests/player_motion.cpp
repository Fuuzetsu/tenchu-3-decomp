#include "em08_actions.h"
#include "player_motion.h"
#include "stage_ripple.h"
#include "actor_contact.h"
#include "actor_fall.h"
#include "actor_movement.h"
#include "attack_target.h"
#include "character.h"
#include "enemy.h"
#include "item_use.h"
#include "screen.h"
#include "test_view.h"
#include "wall_cling.h"
#include "test_vectors.h"
#include <initializer_list>

unsigned gameFlags, displayFlags;
unsigned short activeSkills[2];
static Actor player, victim;
static ActorAttachment weapon;
static ActorType type;
static ActorAction actions[100], behaviors[10];
static ActorFrameEvent events[6], *lists[12], *played;
static ActionBlend blends[64];
static int camera, viewFlags, grabbed, force, jump, cling, item, restored, channel;
static constexpr float pi = 3.1415927f;

int cameraState(int) { return camera; }
unsigned short playerCameraFlags(short) { return viewFlags; }
void addPlayerCameraFlags(short, unsigned short flags) { viewFlags |= flags; }
void idleActor(Actor *) {}
static void specialGrab(Actor *) {}
static void specialVictim(Actor *) {}
int tryRunningGrab(Actor *actor, int command)
{
    force = command;
    if (grabbed) {
        actor->shotTarget = actor;
        actor->shotSubject = &victim;
        setActorAction(actor, 76);
    }
    return grabbed;
}
int tryJumpAttack(Actor *) { return jump; }
int tryWallCling(Actor *, int, float) { return cling; }
int useActorItem(Actor *) { return item; }
Actor *tryAirStealthAttack(Actor *) { return jump ? &victim : nullptr; }
void updateFallAttachment(Actor *) { ++restored; }
void playModelChannel(ModelLighting *, int id, int clip, int count)
{
    assert(id == 1 && count == 1);
    channel = clip;
}

void playActorAnimation(Actor *actor, int clip, int)
{
    actor->animation = clip;
    actor->lighting.frame = 0;
    actor->flags &= ~AnimationEnded;
    actor->flags |= AnimationBlending;
}
int playFrameEvents(Actor *, ActorFrameEvent *list)
{
    played = list;
    return 0;
}

static void reset()
{
    player = victim = {};
    type = {};
    camera = viewFlags = grabbed = force = jump = cling = item = restored = channel = 0;
    played = nullptr;
    activeSkills[0] = gameFlags = displayFlags = 0;
    player.type = &type;
    player.actionBlends = blends;
    player.attachment = &weapon;
    weapon.id = 1;
    player.health = 2;
    type.actions = actions;
    type.behaviors = behaviors;
    type.eventLists = lists;
    type.walkSpeed = 2;
    type.runSpeed = 6;
    type.turnRate = 0.5f;
    type.strideOffset = 9;
    type.ledgeInset = 17;
    type.lockedForwardSpeed = 3;
    type.lockedBackSpeed = 1;
    type.strafeSpeed = 4;
    actions[1] = actions[59] = actions[76] = idleActor;
    actions[52] = specialGrab;
    actions[53] = specialVictim;
    for (int i = 0; i < 6; ++i)
        lists[i] = &events[i];
}

static void skills()
{
    for (int character = 0; character <= 112; ++character) {
        for (int id : {1, 5, 17, 20}) {
            reset();
            type.character = character;
            weapon.id = id;
            player.recentButtons = ButtonA | ButtonB;
            activeSkills[0] = WrathOfHeaven | Enrage;
            bool expected = character < 2 ? id == 1 || id == 20 :
                character == 2 || character == 91 || character == 96 ||
                (id != 17 && (character == 87 || (character >= 90 && character <= 94) ||
                (character >= 98 && character <= 100) || character == 102 || character == 104));
            assert(tryDualButtonSkill(&player) == expected);
            assert(player.action == (expected ? character == Tesshu ? 56 : 57 : 0));
            player.recentButtons = ButtonA;
            assert(!tryDualButtonSkill(&player));
        }
    }
    reset();
    player.recentButtons = ButtonA | ButtonB;
    assert(!tryDualButtonSkill(&player));
    activeSkills[0] = WrathOfHeaven;
    player.health = 1;
    assert(!tryDualButtonSkill(&player));
    player.health = 2;
    heldBlock(&player);
    assert(player.action == 57 && channel == 3);

    for (int id : {1, 17}) {
        reset();
        type.character = 87;
        weapon.id = id;
        player.recentButtons = player.buttons = ButtonB | LeftTrigger;
        player.queuedInput = 0x20000;
        activeSkills[0] = FeignDeath;
        grabbed = 1;
        assert(tryMovementInput(&player, 0) && force == 0x20000 && player.action == 76);
        assert(player.updateAction == (id == 17 ? idleActor : specialGrab));
        assert(victim.updateAction == (id == 17 ? nullptr : specialVictim));
        grabbed = 0;
        assert(tryMovementInput(&player, 0) && player.action == 1);
        player.buttons = LeftTrigger;
        assert(tryMovementInput(&player, 0) && player.action == 21);
    }
}

static void idling()
{
    reset();
    playerIdle(&player);
    assert(player.phase == 2 && player.phaseFrame == 1);
    player.phaseFrame = 360;
    playerIdle(&player);
    assert(player.phaseFrame == 361 && player.animation == 0);
    playerIdle(&player);
    assert(player.phase == 3 && player.animation == 1);
    camera = 1;
    playerIdle(&player);
    assert(player.phase == 2 && !player.phaseFrame && !player.animation && played->frame == 26);
    camera = 0;
    viewFlags = LockView;
    player.phaseFrame = 361;
    playerIdle(&player);
    assert(!player.phaseFrame);
    player.stickSpeed = 1;
    player.recentButtons = ButtonX;
    playerIdle(&player);
    assert(player.action == 5);
    reset();
    type.character = 86;
    player.buttons = RightTrigger;
    player.recentButtons = ButtonA;
    versusIdle(&player);
    assert(player.action == 36 && restored == 1);
}

static void gait()
{
    reset();
    player.stickSpeed = 2;
    player.stickHeading = 0.5f;
    movePlayerAction(&player);
    assert(player.updateAction == freeMovement && player.phase == 2 && player.animation == 6);
    assert(player.lighting.rotation.y == 0.5f && played->frame == 6);
    freeMovement(&player);
    assert(player.phase == 3 && player.offsetGoal == 9 && player.postAction == advanceForwardOffset);
    freeMovement(&player);
    assert(player.stride.slowerFrames == 0);
    player.stickSpeed = 1;
    for (int i = 0; i < 6; ++i) {
        freeMovement(&player);
        assert(player.animation == 6);
    }
    freeMovement(&player);
    assert(player.animation == 2 && player.stride.speed == 2);
    player.stickSpeed = 2;
    freeMovement(&player);
    assert(player.animation == 6);
    player.buttons = RightTrigger;
    freeMovement(&player);
    assert(!player.phase && player.updateAction == lockedMovement);
    player.stickAxes.axis[0] = 4;
    player.lockTarget = &victim;
    victim.position.z = -5;
    lockedMovement(&player);
    assert(player.phase == 2 && player.animation == 8);
    lockedMovement(&player);
    assert(player.phase == 1);
    player.buttons = 0;
    lockedMovement(&player);
    assert(player.updateAction == freeMovement && !player.phase);
}

static void directions()
{
    struct Example { float heading; int dodge, stride, speed, list; };
    for (auto move : {Example{0, 16, 2, 3, 2}, {pi / 4, 19, 4, 4, 4},
                      {-pi / 4, 18, 3, 4, 5}, {2.3561945f, 17, 8, 1, 3},
                      {-2.3561945f, 17, 8, 1, 3}}) {
        reset();
        player.buttons = RightTrigger;
        player.stickSpeed = 2;
        player.stickHeading = move.heading;
        player.stickAxes.axis[0] = 4;
        movePlayerAction(&player);
        assert(player.animation == move.stride && player.stride.speed == move.speed);
        assert(played == lists[move.list]);
        player.phase = 0;
        evadeAction(&player);
        assert(player.animation == move.dodge && player.phase == 2 && player.grabGrace == 10);
        assert(player.dodge.speed == 12 * 0.96f);
        player.lighting.frame = 22;
        player.recentButtons = ButtonX;
        evadeAction(&player);
        if (move.dodge == 16) {
            assert(player.action == 59);
        } else {
            assert(player.phase == 2);
            player.lighting.frame = 23;
            evadeAction(&player);
            assert(player.action == 60);
        }
    }
    reset();
    player.recentButtons = ButtonA;
    player.stickSpeed = 1;
    assert(tryModel43Input(&player, 1) && player.action == 30);
    assert(tryMovementInput(&player, 1) && player.action == 19);
    assert(tryMovementInput(&player, 0) && player.action == 31);
    reset();
    gameFlags = Timing50Hz;
    runIntoLeap(&player);
    player.flags |= AnimationEnded;
    runIntoLeap(&player);
    assert(player.phase == 2 && player.slideTime == 25);
    player.recentButtons = ButtonB;
    runIntoLeap(&player);
    assert(player.phase == 3 && player.movement.z == -13 && player.animation == 22);
    player.flags |= AnimationEnded;
    runIntoLeap(&player);
    assert(player.action == 3);
}

static int alignment, canDrag;
int checkStageAlignment(Actor *) { return alignment; }
int tryDragBody(Actor *, int unused)
{
    assert(!unused);
    return canDrag;
}
void oppositeMotionOffset(Actor *, int clip, float *x, float *z)
{
    assert(clip == 135);
    *x = 3;
    *z = -7;
}

static void sneak()
{
    struct Direction { float heading; int action; };
    Direction directions[] = {
        {-pi, 65}, {-2.3561945f, 66}, {-0.7853982f, 64}, {0, 64},
        {0.7853982f, 64}, {2.3561945f, 67}, {pi, 65}
    };
    for (auto d : directions) {
        reset();
        player.stickAxes.axis[0] = 4;
        player.lastStickHeading = pi;
        player.stickHeading = d.heading;
        player.buttons = LeftTrigger;
        player.recentButtons = ButtonA;
        player.stickSpeed = 2;
        crouchWalk(&player);
        assert(player.action == d.action && player.movement.z == -2.2f);
        assert(played && player.cameraMode == 7 && player.animation == 136);
    }

    reset();
    player.buttons = LeftTrigger;
    player.stickAxes.axis[0] = 4;
    crouchWalk(&player);
    assert(player.animation == 135 && player.action == 16);
    player.recentButtons = ButtonB;
    activeSkills[0] = MimicAnimals;
    canDrag = 1;
    crouchIdle(&player);
    assert(player.action == 16);
    canDrag = 0;
    crouchIdle(&player);
    assert(player.action == 55);
    player.recentButtons = ButtonA;
    player.stickSpeed = 2;
    player.buttons |= RightTrigger;
    crouchIdle(&player);
    assert(player.action == 12);
    player.lastStickHeading = pi;
    alignment = 2;
    crouchWalk(&player);
    assert(player.action == 8);
    alignment = 0;
    player.recentButtons = 0;
    player.lastStickHeading = 1;
    crouchWalk(&player);
    assert(player.cameraMode == 7 && player.animation == 139);
    player.buttons &= ~RightTrigger;
    crouchWalk(&player);
    assert(player.cameraMode == 8 && player.animation == 137);
    player.lastStickHeading = -1.57f;
    crouchWalk(&player);
    assert(player.animation == 138);
    player.lighting.frame = 49;
    player.movement = {};
    crouchWalk(&player);
    assert(player.movement.x > 2.56f);
    player.lighting.frame = 50;
    player.movement = {};
    crouchWalk(&player);
    assert(!player.movement.x && !player.movement.z);

    ActorAction move[] = {crouchForward, crouchBack, crouchLeft, crouchRight};
    for (int i = 0; i < 4; ++i) {
        reset();
        player.playerIndex = 2;
        player.buttons = LeftTrigger | (1 << i);
        move[i](&player);
        assert(player.animation == 136 + i && player.phase == 1);
        player.flags &= ~AnimationBlending;
        move[i](&player);
        assert(player.phase == 2 && played);
        player.recentButtons = ButtonA;
        move[i](&player);
        assert(player.action == 64 + i);
    }
    reset();
    player.buttons = LeftTrigger;
    player.recentButtons = ButtonX;
    enemyCrouchIdle(&player);
    assert(player.action == 18 && player.cameraMode == 6);
    player.buttons = 0;
    enemyCrouchIdle(&player);
    assert(player.action == 3);
}

static void flip()
{
    static ActorAnimation animation[141];
    for (int model : {5, 6}) {
        for (int airborne : {0, 1}) {
            reset();
            player.animations = animation;
            animation[140].modelId = model;
            setActorAction(&player, 17);
            crouchFlip(&player);
            assert(player.animation == 140 && (player.flags & AnchorsSet));
            player.lighting.frame = model == 6 ? 14 : 22;
            crouchFlip(&player);
            assert(player.phase == 1);
            ++player.lighting.frame;
            crouchFlip(&player);
            assert(player.phase == 2 && (player.flags & 0x400000));
            player.lighting.frame = model == 6 ? 23 : 30;
            crouchFlip(&player);
            assert(player.phase == 3 && player.cameraMode == 10 && (player.flags & 0x100));
            player.flags |= AnimationEnded;
            if (airborne)
                player.stateFlags |= 0x200;
            crouchFlip(&player);
            if (airborne) {
                assert(player.action == 28);
            } else {
                assert(player.action == 16 && player.animation == 135 && !(player.flags & AnchorsSet));
                assert(player.lighting.position.x == -3 && player.lighting.position.z == 7);
            }
        }
    }
}

static int rolls, lastRoll, joint24, joint29;
int randomBelow(int limit)
{
    assert(limit == 30);
    return rolls++ ? lastRoll : 0;
}
void jointPosition(Vec4 *position, ModelLighting *model, int joint)
{
    assert(model == &player.lighting && (joint == 24 || joint == 29));
    position->x = (float)joint;
}
StageRipple *createStageRipple(const Vec4 *position)
{
    if (position->x == 24)
        ++joint24;
    else
        ++joint29;
    return nullptr;
}
int tryGrabActor(Actor *) { return grabbed; }

int useEnemyItem(Actor *) { return item; }

static void retreat()
{
    for (int crouching : {0, 1}) {
        for (int side : {0, (int)Left, (int)Right}) {
            reset();
            ActorAction turn = crouching ? turnCrouchingBack : turnBackward;
            player.buttons = (crouching ? LeftTrigger : 0) | side | Down;
            turn(&player);
            assert(player.animation == (crouching ? 137 : 8) && player.phase == 1);
            turn(&player);
            assert(played == (crouching ? sneakTurnEvents : lists[3]));
            if (!side) {
                assert(player.action == (crouching ? 13 : 1));
                continue;
            }
            float rate = crouching ? 0.02617994f : 0.091629788f;
            assert(player.lighting.rotation.y == (side == Left ? -rate : rate));
            player.buttons &= ~Down;
            turn(&player);
            assert(player.stanceTime == 8 && player.action == (crouching ? 14 : 9) + (side == Right));
            assert(player.animation == (crouching ? 138 : 20) + (side == Right));
        }
    }
    reset();
    player.buttons = Left | Right | Down;
    turnBackward(&player);
    turnBackward(&player);
    assert(player.lighting.rotation.y < 0);
    player.buttons = ButtonB | Right;
    turnBackward(&player);
    assert(player.action == 7);

    reset();
    player.buttons = Down;
    player.flags = AnimationBlending;
    walkBackward(&player);
    assert(!player.phase && player.movement.z == -1);
    player.flags = 0;
    walkBackward(&player);
    assert(player.phase == 2 && player.animation == 8);
    player.buttons = 0;
    walkBackward(&player);
    assert(player.action == 3 && player.movement.z == -3);
}

static void runInput()
{
    reset();
    player.buttons = Up | Left | Right;
    directionalRun(&player);
    assert(player.animation == 6 && player.phase == 1);
    player.postAction(&player);
    directionalRun(&player);
    assert(!player.lighting.rotation.y && player.movement.z == -6 && played == lists[1]);
    player.buttons = 0;
    directionalRun(&player);
    assert(player.action == 3 && player.movement.z == -8 && !(player.flags & 0x40));

    reset();
    directionalRun(&player);
    player.postAction(&player);
    player.buttons = LeftTrigger;
    directionalRun(&player);
    assert(player.lighting.position.z == -2 && player.action == 16 && !(player.flags & 0x40));

    reset();
    directionalRun(&player);
    player.recentButtons = ButtonA | ButtonX;
    directionalRun(&player);
    assert(player.action == 60 && !(player.flags & 0x40));
    player.buttons = WhiteButton;
    assert(tryStrideInput(&player) && player.action == 30);
    player.buttons |= LeftTrigger;
    player.stateFlags = 2;
    assert(tryStrideInput(&player) && player.action == 17 && !player.stateFlags);
    player.buttons = 0;
    assert(tryCrouchStrideInput(&player) && player.action == 18);
}

static void directionalDodges()
{
    ActorAction step[] = {directionalStepForward, directionalStepBack, directionalStepRight, directionalStepLeft};
    ActorFrameEvent *list[] = {stepForwardEvents, stepBackEvents, stepRightEvents, stepLeftEvents};
    for (int i = 0; i < 4; ++i) {
        reset();
        player.lighting.modelId = 17;
        step[i](&player);
        assert(player.animation == i + 16 && player.landingBlend == i + 22);
        assert((player.flags & (ActorInEvent | 32)) == (ActorInEvent | 32));
        player.lighting.frame = 9;
        step[i](&player);
        assert(played == list[i] && (player.flags & ActorInEvent));
        assert((i < 2 ? player.movement.z : player.movement.x) == (i == 1 || i == 2 ? 12 : -12));
        assert(player.dodge.speed == (i == 1 ? -12 : 12) * 0.96f);
        player.lighting.frame = 10;
        step[i](&player);
        assert(!(player.flags & ActorInEvent) && (player.flags & 32));
        player.lighting.frame = 23;
        step[i](&player);
        assert(!(player.flags & 32) && player.phase == 1);
        player.movement = {};
        player.lighting.frame = 25;
        player.flags |= AnimationEnded;
        player.recentButtons = ButtonX;
        step[i](&player);
        assert(!player.movement.x && !player.movement.z && player.action == 60);
    }
    for (int mask : {2, 0x102, 4, 5}) {
        reset();
        player.queuedInput = mask;
        player.buttons = Up | Down;
        step[!(mask & 2)](&player);
        assert(player.action == (mask == 2 ? 59 : mask == 0x102 ? 35 : mask == 4 ? 57 : 58));
    }
}


static void standby(int rate)
{
    reset();
    gameFlags = rate == 50 ? Timing50Hz : 0;
    rolls = joint24 = joint29 = 0;
    lastRoll = 29;
    player.stateFlags = 1;
    standByAction(&player);
    assert(!player.stateFlags && player.phase == 1);
    standByAction(&player);
    assert(player.ripples.time24 == 80 && player.ripples.time29 == 109);
    for (int i = 0; i < 81; ++i)
        standByAction(&player);
    assert(!joint24 && !joint29);
    standByAction(&player);
    assert(joint24 == 1 && !joint29);
    for (int i = 0; i < 29; ++i)
        standByAction(&player);
    assert(joint24 == 1 && joint29 == 1);
    player.viewType = 1;
    player.ripples.time24 = -1;
    standByAction(&player);
    assert(!player.ripples.active24 && joint24 == 1);
    player.phaseFrame = 360;
    standByAction(&player);
    assert(player.phase == 1);
    standByAction(&player);
    assert(player.phase == 2 && player.animation == 1);
    player.flags |= AnimationEnded;
    standByAction(&player);
    assert(played == idleShiftEvents && player.phase == 1 && !player.phaseFrame);
    for (int side : {Left, Right}) {
        for (int id : {0, 2}) {
            reset();
            player.playerIndex = id;
            player.buttons = side | ButtonB;
            player.flags = AnimationBlending;
            player.recentButtons = ButtonX;
            standByAction(&player);
            assert(player.action == (id ? 9 : 6) + (side == Right));
        }
    }
    reset();
    player.buttons = Up;
    player.recentButtons = ButtonX | ButtonA;
    assert(tryStandInput(&player) && player.action == 60);
    player.recentButtons = ButtonA;
    assert(tryStandInput(&player) && player.action == 30);
    player.recentButtons = 0;
    assert(tryStandInput(&player) && player.action == 5);
    player.buttons = Down;
    assert(tryStandInput(&player) && player.action == 1);
    player.buttons = LeftTrigger;
    assert(tryStandInput(&player) && player.action == 16 && player.animation == 135);
}

static void airAnimation()
{
    for (int rate : {50, 60}) {
        reset();
        gameFlags = rate == 50 ? Timing50Hz : 0;
        player.flags = AnimationEnded;
        player.stateFlags = 0x200;
        assert(stepAirAnimation(&player, -50, 5));
        float limit = rate == 50 ? -35 : -45;
        assert(player.movement.y == limit && player.dropSpeed == limit + (rate == 50 ? 6 : 5));
        assert(player.releasePhase == 1 && player.dropAcceleration == 5);
        player.flags = ActorLanded;
        player.stagePosition.y = 15;
        player.landingPosition.y = 12;
        player.lighting.position.y = 2;
        assert(!stepAirAnimation(&player, 7, 1));
        assert(player.dropSpeed == 7 && !player.stateFlags && !player.flags);
        assert(player.lighting.position.y == -1 && player.stagePosition.y == 12);
    }
}

ActorFrameEvent landingEvents[1];
static int shots, thrustSounds;
int playItemSound(CollisionBody *body, unsigned short sound, short channel, short delay)
{
    assert(body == &player && sound == 7 && channel == 2 && delay == 18);
    return ++thrustSounds;
}

void fireEm08Shot(Actor *actor, int joint)
{
    assert(actor == &player && joint == (shots % 2 ? 19 : 15));
    ++shots;
}

static void em08Movement()
{
    for (int axis : {0, 1, 6, 7}) {
        reset();
        player.buttons = RightTrigger;
        player.stickAxes.axis[0] = axis;
        player.animation = 1;
        em08Idle(&player);
        assert(player.animation == (axis == 0 ? 3 : axis == 7 ? 4 : 1));
        player.stickSpeed = 5;
        player.buttons = WhiteButton;
        em08Idle(&player);
        assert(player.action == 0);
        player.buttons = 0;
        em08Idle(&player);
        assert(player.action == 5);
    }
    for (int locked : {0, 1}) {
        reset();
        shots = thrustSounds = 0;
        lists[11] = &events[0];
        em08Flight(&player);
        assert(player.thrustTime == 400 && player.lighting.rotation.x > 0.52f);
        em08Flight(&player);
        assert(player.thrustTime == 400 && player.movement.y == -2);
        player.buttons = ButtonA;
        player.pressedButtons = ButtonX;
        em08Flight(&player);
        assert(player.thrustTime == 398 && player.dropSpeed == 2 && thrustSounds == 1);
        assert(player.animation == 118 && player.jump.firePhase == 1);
        player.flags |= AnimationEnded;
        player.pressedButtons = 0;
        player.buttons = locked ? RightTrigger : 0;
        em08Flight(&player);
        assert(player.thrustTime == 397 && played == lists[11] && player.animation == 119);
        player.stickSpeed = 5;
        player.stickHeading = -1;
        for (int i = 0; i <= 20; ++i) {
            em08Flight(&player);
            assert(shots == 2 * (1 + i / 10));
            if (!i)
                assert(player.lighting.rotation.y == (locked ? 0 : -0.05235988f));
        }
        assert(player.movement.x > 0 && player.movement.y > 0 && (player.flags & 0x40000));
        if (!locked) {
            player.flags |= AnimationEnded;
            em08Flight(&player);
            assert(player.animation == 120);
            player.flags |= AnimationEnded;
            em08Flight(&player);
            assert(!player.animation && !player.jump.firePhase);
            player.thrustTime = 1;
            player.buttons = ButtonA;
            em08Flight(&player);
            em08Flight(&player);
            assert(player.thrustTime == -1 && thrustSounds == 2);
        }
        player.flags |= ActorLanded;
        em08Flight(&player);
        assert(player.phase == 2 && player.animation == 70 && !player.lighting.rotation.x);
        assert(!(player.flags & 0x60000) && !(player.stateFlags & 0x200));
        player.flags |= AnimationEnded;
        em08Flight(&player);
        assert(player.action == 3 && played == landingEvents && shots == 6);
    }
}

int main()
{
    em08Movement();
    retreat();
    runInput();
    directionalDodges();
    standby(50);
    standby(60);
    airAnimation();
    skills();
    idling();
    gait();
    directions();
    sneak();
    flip();
}
