#include "em12_actions.h"
#include "actor_events.h"
#include "actor_fall.h"
#include "enemy_responses.h"
#include "guard_stance.h"
#include "em06_actions.h"
#include "weapon_effects.h"
#include "item_manager.h"
#include "results.h"
#include "screen.h"
#include "test_vectors.h"
#include "test_view.h"
#include <initializer_list>

unsigned gameFlags, missionFlags, inputCodes;
short currentStage;
StageActors stageActors;
MissionStats missionStats[2];
static Actor guard, target;
static ActorType type;
static ActorAnimation clips[224];
static ActorAction actions[105], behaviors[7];
static unsigned short voices[20];
static ActorFrameEvent *eventLists[18], eventSlots[18], *played;
static ActionBlend blends[70];
static int samples[8], draws, sound, voice, clip, events, noises;
static int itemAlert, interrupt, blocked, zone, sight, sightChecks, jump, grab;
static float ground, probeDistance;

int randomInt()
{
    assert(draws < 8);
    return samples[draws++];
}

int randomBelow(int limit)
{
    int n = randomInt();
    assert(n >= 0 && n < limit);
    return n;
}

void idleActor(Actor *) {}

static unsigned attachmentFlags() { return guard.lighting.renderFlags & 0x300000; }

void playActorAnimation(Actor *actor, int animation, int)
{
    clip = actor->animation = animation;
    actor->flags &= ~AnimationEnded;
    actor->lighting.frame = 0;
}

void playModelChannel(ModelLighting *, int, int, int) {}
void playActorVoice(Actor *, int value) { voice = value; }
void playActorSound(unsigned short value, CollisionBody *) { sound = value; }
void resetActionState(Actor *) {}
static WeaponEffect arrow;
static int arrows;
WeaponEffect *allocateWeaponEffect(int preset, unsigned short joint, ModelLighting *parent, Actor *owner)
{
    assert(preset == 23 && joint == 7 && parent == &guard.lighting && owner == &guard);
    ++arrows;
    arrow = {};
    return &arrow;
}
void jointPosition(Vec4 *point, ModelLighting *model, int joint)
{
    assert(model == &target.lighting && joint == 1);
    point->y = -64;
}
int playFrameEvents(Actor *, ActorFrameEvent *list) { played = list; ++events; return 0; }
int tryGrabActor(Actor *) { return grab; }
int tryJumpAttack(Actor *) { return jump; }
int useEnemyItem(Actor *) { return 1; }
int checkPatrolInterrupts(Actor *) { return interrupt; }
int checkEnemyTarget(Actor *) { return interrupt; }
int checkForwardPath(Actor *, float, Vec4 *) { return blocked; }
int fallZoneAhead(Actor *, float) { return zone; }
int itemAlertSoundActive() { return itemAlert; }
int holdEnemyPosition(Actor *) { return 0; }
int canSeeActor(float *, Actor *, Actor *, unsigned) { ++sightChecks; return sight; }
float floorHeightAhead(Actor *, float distance) { probeDistance = distance; return ground; }
void recordNoise(const Vec4 *where, float radiusSquared)
{
    assert(where == &guard.position && radiusSquared == 2250000.0f);
    ++noises;
}

static void reset(unsigned timing)
{
    guard = {};
    target = {};
    type = {};
    type.actions = actions;
    type.behaviors = behaviors;
    type.character = 52;
    type.voices = voices;
    type.attachmentId = 1;
    type.eventLists = eventLists;
    guard.type = &type;
    guard.actionBlends = blends;
    for (int i = 0; i < 18; ++i)
        eventLists[i] = &eventSlots[i];
    played = nullptr;
    guard.animations = clips;
    guard.enemyTarget = &target;
    guard.category = 1000;
    guard.contactNormal.z = 1;
    guard.targetDistance = 500;
    target.position.z = -500;
    stageActors = {};
    missionStats[0] = {};
    gameFlags = timing;
    missionFlags = 0;
    for (int i = 0; i < 8; ++i)
        samples[i] = 0;
    draws = events = noises = sightChecks = sight = jump = grab = 0;
    itemAlert = interrupt = zone = blocked = 0;
    ground = probeDistance = 0;
    sound = voice = clip = -1;
    guard.lighting.renderFlags = 0x300000;
}

static void assess(unsigned timing)
{
    reset(timing);
    Actor rivals[3] = {};
    for (int i = 0; i < 3; ++i) {
        rivals[i].actorIndex = i + 1;
        rivals[i].targetDistance = 100.0f + i;
        stageActors.nearbyEnemies[0][i] = &rivals[i];
    }
    guard.combatFlags = TargetVisible | HasSearchPoint;
    guard.alertState = 4;
    for (int i = 0; i < (timing ? 8 : 10); ++i)
        assert(!guardAssessThreat(&guard));
    assert(draws == 1 && !guard.behaviorTimer && guard.behaviorPhase == 1);
    assert(!guardAssessThreat(&guard) && guard.alertState == 4);
    assert(bossAssessThreat(&guard) == (BlackButton | Up) && guard.alertState == 4);
    guard.targetDistance = 90;
    assert(!guardAssessThreat(&guard) && guard.alertState == 8 && voice == 1);
    assert(!(guard.combatFlags & HasSearchPoint) && stageActors.nearbyEnemies[0][0] == &guard);
    guard.combatFlags = 0;
    guard.alertState = 4;
    guard.behaviorPhase = 1;
    assert(!guardAssessThreat(&guard) && guard.alertState == 2);
    assert(guardStartSearch(&guard) == LeftThumb && noises == 1);
    assert(!bossStartSearch(&guard) && !attachmentFlags() && guard.combatFlags & AlertStance);
    guard.combatFlags = TurnOnLoss;
    assert(!bossWatchTarget(&guard) && voice == 0 && guard.combatFlags == AlertStance);
    guard.combatFlags = PlayerContact;
    guard.alertState = 0;
    stageActors.playerEventFlags = 4;
    assert(!patrolBoss(&guard) && !guard.alertState);
    stageActors.playerEventFlags = 0;
    assert(!patrolBoss(&guard) && guard.alertState == 8 && guard.alertRange == 500);
}

static void pursue(unsigned timing)
{
    reset(timing);
    guard.position.y = target.position.y = 100;
    ground = 40;
    guard.flags = MovementBlocked;
    int delay = timing ? 25 : 30;
    guard.blockedFrames = delay;
    assert(pursueAsGuard(&guard, 1, 200) == Up);
    assert(pursueAsGuard(&guard, 1, 200) == (Up | ButtonA));
    assert(guard.combatFlags == TargetVisible && !guard.blockedFrames && !sightChecks);
    guard.blockedFrames = delay + 1;
    assert(pursueAsBoss(&guard, 1, 200) == Up);
    assert(!guard.combatFlags && sightChecks == 1);
    ground = -30;
    guard.blockedFrames = delay + 1;
    assert(pursueAsBoss(&guard, 1, 200) == (Up | ButtonA));
    guard.blockedFrames = delay + 1;
    assert(pursueAsBoss(&guard, 0, 200) == Up && sightChecks == 2);
    target.position.z = -119;
    assert(pursueAsBoss(&guard, 1, 200) == (BlackButton | Right));
    assert(guard.behaviorPhase == 30 && guard.behaviorTimer == (timing ? 100 : 120));
    target.stateFlags = 0x200;
    assert(pursueAsGuard(&guard, 1, 200) == Up);
    guard.combatFlags = TargetVisible;
    guard.blockedFrames = 2;
    assert(!pursueAsGuard(&guard, 1, 501) && guard.blockedFrames == 2);
    assert(!pursueAsBoss(&guard, 1, 501) && !guard.blockedFrames);
}

static void patrol(unsigned timing)
{
    reset(timing);
    samples[0] = 81;
    assert(patrolGuard(&guard) == 0x10000000 && draws == 1);
    guard.combatFlags = OtherActorContact | HeadOnContact;
    guard.behaviorPhase = 2;
    guard.behaviorTimer = 1;
    samples[1] = 5;
    samples[2] = 1;
    samples[3] = 18;
    assert(patrolGuard(&guard) == 0x200000 && draws == 4);
    assert(guard.behaviorTimer == (timing ? 115 : 138));
    assert(guard.behaviorInput == Left && guard.behaviorPhase == 20);
    guard.combatFlags = OtherActorContact;
    assert(!patrolGuard(&guard) && draws == 7);
    assert(guard.behaviorInput == (Up | Right) && guard.behaviorPhase == 10);
    guard.combatFlags = 0;
    guard.flags = MovementBlocked;
    int before = guard.behaviorTimer;
    assert(patrolGuard(&guard) == (Up | Right) && guard.behaviorTimer == before);
    guard.flags = 0;
    guard.behaviorPhase = 1;
    guard.behaviorTimer = 9;
    guard.enemyFlags = 1;
    blocked = 1;
    ground = -50;
    assert(patrolGuard(&guard) == ButtonA);
    guard.flags = MovementBlocked;
    assert(patrolGuard(&guard) == (ButtonA | Up));

    reset(timing);
    guard.behaviorPhase = 1;
    guard.behaviorTimer = 12;
    zone = 1;
    guard.enemyFlags = 2;
    assert(!patrolGuard(&guard) && guard.behaviorPhase == 30);
    assert(patrolGuard(&guard) == Down);
    guard.combatFlags = PlayerContact;
    assert(patrolGuard(&guard) == Down && guard.combatFlags & TurnOnLoss);
    assert(guard.alertRange == 500 && guard.alertState == 4);
    guard.combatFlags |= TargetVisible | InhibitPatrolAction;
    assert(!patrolGuard(&guard) && guard.alertRange == 800);
    guard.combatFlags = TargetVisible;
    guard.enemyFlags = 0;
    int delay = timing ? 16 : 20;
    assert(!guardWatchTarget(&guard) && guard.behaviorPhase == 2);
    assert(guard.behaviorTimer == delay);
    guard.combatFlags = 0;
    for (int i = 1; i < delay; ++i)
        assert(!guardWatchTarget(&guard));
    assert(guardWatchTarget(&guard) == LeftThumb && guard.alertState == 8);
    assert(guard.combatFlags & HasSearchPoint);
    assert(guard.routeTarget.z == target.position.z && voice == 0);
    guard.behaviorPhase = 1;
    interrupt = 1;
    assert(!guardWatchTarget(&guard) && !guard.alertState && guard.combatFlags & FollowingTarget);
}

static void search(unsigned timing)
{
    reset(timing);
    samples[1] = 2;
    assert(guardSearchArea(&guard) == (BlackButton | Down) && draws == 3);
    assert(guard.behaviorTimer == (timing ? 400 : 480) && guard.behaviorPhase == 1);
    assert(guardSearchArea(&guard) == (BlackButton | Down) && probeDistance == -120);
    ground = 101;
    assert(!guardSearchArea(&guard) && guard.behaviorPhase == 151);
    assert(guard.resumeSearchPhase == 1);
    for (int i = 0; i <= (timing ? 25 : 30); ++i)
        assert(guardSearchArea(&guard) == Right);
    assert(!guardSearchArea(&guard) && guard.behaviorPhase == 150);
    for (int i = 0; i <= (timing ? 50 : 60); ++i)
        assert(!guardSearchArea(&guard) && guard.behaviorPhase == 150);
    assert(!guardSearchArea(&guard) && guard.behaviorPhase == 1);
    itemAlert = 1;
    guard.combatFlags = HasSearchPoint | RecoverMovement;
    guard.scriptFlags = CommandStarted;
    assert(guardSearchArea(&guard) == LeftThumb && voice == 7);
    assert(!guard.combatFlags && !guard.behaviorPhase && !guard.scriptFlags);

    reset(timing);
    guard.behaviorPhase = 100;
    guard.enemyFlags = 4;
    guard.routeTarget.z = -300;
    assert(!guardSearchArea(&guard) && guard.behaviorPhase == 50);
    guard.flags = MovementBlocked;
    assert(guardSearchArea(&guard) == (Up | Left) && guard.behaviorPhase == 51);
    guard.blockedFrames = 61;
    assert(guardSearchArea(&guard) == (Up | Left) && guard.behaviorPhase == 151);
    assert(guard.resumeSearchPhase == 51 && !guard.blockedFrames);
    guard.obstacleTimer = -1;
    assert(!guardSearchArea(&guard) && guard.behaviorPhase == 150);
    guard.obstacleTimer = -1;
    assert(!guardSearchArea(&guard) && guard.behaviorPhase == 51);
    target.position.z = -100;
    assert(!guardSearchArea(&guard) && guard.behaviorPhase == 1);
    guard.combatFlags = PlayerContact;
    assert(!guardSearchArea(&guard) && voice == 1 && guard.alertState == 8);
    assert(guard.combatFlags & TargetVisible);

    reset(timing);
    samples[1] = 1;
    assert(!bossSearchArea(&guard) && draws == 3);
    assert(guard.routeStep == (timing ? 150 : 180));
    assert(bossSearchArea(&guard) == (BlackButton | Up));
    guard.combatFlags = TargetVisible;
    assert(!bossSearchArea(&guard) && guard.alertState == 8 && voice == 1);
}

static void stances()
{
    reset(0);
    guard.combatFlags = 1;
    guard.playerDistance[0] = 100;
    guardAlertStance(&guard);
    assert(clip == 9 && guard.phase == 50 && noises == 1 && (guard.flags & AnchorsSet));
    guard.lighting.frame = 9;
    guardAlertStance(&guard);
    assert(!(guard.combatFlags & AlertStance));
    guard.lighting.frame = 10;
    guardAlertStance(&guard);
    assert((guard.combatFlags & AlertStance) && attachmentFlags() == 0x300000);
    guard.lighting.frame = 17;
    guard.flags |= AnimationBlending;
    guardAlertStance(&guard);
    assert(attachmentFlags() == 0x300000);
    guard.flags &= ~AnimationBlending;
    guardAlertStance(&guard);
    assert(guard.phase == 51 && sound == 41 && !attachmentFlags());
    guard.flags |= AnimationEnded;
    guardAlertStance(&guard);
    assert(guard.phase == 2 && !(guard.flags & AnchorsSet));
    guardAlertStance(&guard);
    assert(clip == 223 && guard.phase == 60);
    guard.lighting.frame = 30;
    guardAlertStance(&guard);
    assert(guard.phase == 60 && sound == 41);
    ++guard.lighting.frame;
    guardAlertStance(&guard);
    assert(guard.phase == 61 && sound == 78);
    guard.flags |= AnimationEnded;
    guardAlertStance(&guard);
    guardAlertStance(&guard);
    assert(guard.phase == 3 && guard.combatFlags == AlertStance);
    guard.buttons = LeftThumb;
    guardAlertStance(&guard);
    assert(guard.action == 3 && !guard.phase);
    guard.buttons = 0;
    guardIdleStance(&guard);
    assert(guard.phase == 50 && clip == 10);
    guard.lighting.frame = 39;
    guardIdleStance(&guard);
    assert(!attachmentFlags() && guard.phase == 50);
    ++guard.lighting.frame;
    guardIdleStance(&guard);
    assert(attachmentFlags() == 0x100000 && sound == 45 && guard.phase == 51);
    guard.flags |= AnimationEnded;
    guardIdleStance(&guard);
    guardIdleStance(&guard);
    assert(clip == 12 && guard.phase == 3 && !guard.combatFlags);
    type.attachmentId = 17;
    guard.phase = 50;
    guard.lighting.renderFlags = 0x300000;
    guardAlertStance(&guard);
    assert(guard.phase == 51 && attachmentFlags() == 0x300000);
    guard.phase = 2;
    guard.combatFlags = AlertStance | 1;
    guard.playerDistance[0] = 99;
    guardAlertStance(&guard);
    assert(guard.combatFlags == AlertStance && guard.phase == 3);
}

static void inputs()
{
    reset(0);
    guard.buttons = BlackButton | Up;
    assert(tryPatrolInput(&guard) && guard.action == 5);
    assert(tryAlertInput(&guard) && guard.action == 4);
    guard.recentButtons = ButtonA | ButtonX;
    assert(tryPatrolInput(&guard) && guard.action == 30);
    assert(tryAlertInput(&guard) && guard.action == 60);
    guard.buttons |= LeftTrigger;
    assert(tryAlertInput(&guard) && guard.action == 18);
    jump = 1;
    guard.action = 0;
    assert(tryGuardAttack(&guard) && !guard.action);
    guard.recentButtons = ButtonB;
    assert(!tryGuardAttack(&guard));
    grab = 1;
    assert(tryGuardAttack(&guard));
    guard.recentButtons = 0;
    guard.buttons = 0x10000000;
    assert(tryPatrolGesture(&guard) && clip == 165 && voice == 6);
    guard.lighting.modelId = 21;
    guard.buttons = 0x40000000;
    assert(tryAlertGesture(&guard) && clip == 121 && guard.phase == 10);
    guardAlertStance(&guard);
    assert(events == 1);
    samples[1] = 1;
    voices[16] = 333;
    assert(tryAlertGesture(&guard) && clip == 11 && sound == 333 && guard.phase == 4);
}

static void guardMovement()
{
    for (int alert : {0, 1}) {
        for (int side : {Left, Right}) {
            reset(0);
            ActorAction turn = side == Left ? guardTurnLeft : guardTurnRight;
            type.turnRate = 0.125f;
            guard.buttons = side;
            guard.combatFlags = alert ? AlertStance : 0;
            turn(&guard);
            assert(guard.phase == (alert ? 1 : 2));
            assert(clip == (alert ? 20 : 14) + (side == Right));
            assert(guard.lighting.rotation.y == (side == Left ? -1.66f : 1.66f) * type.turnRate);
            guard.recentButtons = ButtonA;
            turn(&guard);
            assert(guard.action == (side == Left ? 33 : 34) && (guard.combatFlags & MovementChanging));

            reset(0);
            guard.combatFlags = AlertStance;
            type.walkSpeed = 3;
            type.strafeSpeed = 5;
            guard.buttons = side | BlackButton | Up;
            turn(&guard);
            assert(clip == (side == Left ? 3 : 4));
            assert(played == eventLists[side == Left ? 5 : 4]);
            assert((side == Left ? guard.movement.x : -guard.movement.x) > 7.9f);
        }

        reset(0);
        type.lockedForwardSpeed = 4;
        type.walkSpeed = 2;
        guard.combatFlags = alert ? AlertStance : 0;
        guard.buttons = alert ? Up | BlackButton : Up;
        guard.action = 4;
        guardWalk(&guard);
        assert(guard.movement.z == (alert ? -4 : -2) && played == eventLists[0]);
        guard.buttons = 0;
        guardWalk(&guard);
        assert(guard.action == (alert ? 5 : 3));

        for (int retreat : {0, 1}) {
            reset(0);
            type.runSpeed = 8;
            type.strideOffset = 5;
            guard.buttons = Up;
            guard.combatFlags = alert ? AlertStance : 0;
            guard.retreatState = retreat;
            guardRun(&guard);
            assert(clip == (!alert ? 7 : retreat ? 199 : 6));
            guard.postAction(&guard);
            guardRun(&guard);
            assert(played == eventLists[alert ? 1 : 17] && guard.movement.z == -8);
            guard.buttons = 0;
            guardRun(&guard);
            assert(guard.movement.z == -10 && !(guard.flags & 0x40));
        }
    }
    for (int id = 45; id < 50; ++id) {
        reset(0);
        type.character = id;
        guard.action = 4;
        guard.buttons = Up | BlackButton;
        guardWalk(&guard);
        assert(guard.action == (id >= 46 && id <= 48 ? 5 : 4));
    }
    reset(0);
    guardForwardStrike(&guard);
    assert((guard.flags & AnchorsSet) && clip == 115 && (guard.combatFlags & InhibitPatrolAction));
    guard.flags |= AnimationEnded;
    guardForwardStrike(&guard);
    assert(played == eventLists[7] && !attachmentFlags() && !(guard.flags & AnchorsSet));
    assert(!(guard.combatFlags & InhibitPatrolAction) && guard.action == 3);
}

static void archery()
{
    for (int height : {-201, -200, -199, 199, 200, 201}) {
        reset(0);
        arrows = 0;
        target.position.y = height;
        guardBow(&guard);
        bool high = height <= -200 || height >= 200;
        assert(guard.phase == (high ? 50 : 1));
        guardBow(&guard);
        if (high) {
            assert(clip == (height > 200 ? 118 : height < 0 ? 117 : 116));
            guard.lighting.frame = 12;
            guardBow(&guard);
            assert(!arrows && guard.phase == 51);
            guard.lighting.frame = 13;
            guardBow(&guard);
            assert(arrows == 1 && (arrow.flags & 2) && arrow.target.y == height - 80);
            guard.lighting.frame = 44;
            guardBow(&guard);
            assert(sound == 3003 && guard.phase == 53);
            guard.lighting.frame = 84;
            guardBow(&guard);
            assert((guard.lighting.renderFlags & 0x20000000) && guard.phase == 1000);
            guard.flags |= AnimationEnded;
            guardBow(&guard);
        } else {
            assert(arrows == 1 && clip == 120 && (arrow.flags & 2) && arrow.target.y == -64);
            for (int shot = 0; shot < 4; ++shot) {
                guard.flags |= AnimationEnded;
                guardBow(&guard);
                assert(guard.phase == 4 && clip == 121 && sound == 3003);
                if (shot)
                    assert(arrow.target.y == height - 80);
                guard.lighting.frame = 30;
                guardBow(&guard);
                assert(guard.phase == 5 && (guard.lighting.renderFlags & 0x20000000));
                guard.flags |= AnimationEnded;
                guardBow(&guard);
            }
            assert(draws == 3 && arrows == 4);
        }
        assert(guard.action == 3 && !(guard.combatFlags & InhibitPatrolAction));
    }
    reset(0);
    guard.attackVariant = 100;
    guardBow(&guard);
    guardBow(&guard);
    assert(clip == 119 && (guard.flags & AnchorsSet));
    guard.flags |= AnimationEnded;
    guardBow(&guard);
    assert(played == eventLists[8] && guard.action == 3 && !(guard.flags & AnchorsSet));
}

static void em06Movement()
{
    for (int alert : {0, 1}) {
        reset(0);
        guard.combatFlags = alert ? AlertStance : 0;
        guard.buttons = Up;
        assert(tryEm06PatrolInput(&guard) && guard.action == 4);
        assert(tryEm06AlertInput(&guard) && guard.action == 5);
        guard.buttons |= BlackButton;
        assert(tryEm06PatrolInput(&guard) && guard.action == 5);
        assert(tryEm06AlertInput(&guard) && guard.action == 4);
        guard.buttons = Left;
        assert(tryEm06AlertInput(&guard) && guard.action == 9 && guard.enemyDelay == 10);
        em06TurnLeft(&guard);
        assert(clip == (alert ? 20 : 14));
        guard.buttons = Down;
        em06TurnLeft(&guard);
        assert(guard.action == (alert ? 2 : 3));
        assert(tryEm06AlertInput(&guard) && guard.action == 1);
        type.lockedBackSpeed = -4;
        em06Back(&guard);
        assert(guard.movement.z == 4 && guard.phase == 2 && guard.animation == 8);
        guard.recentButtons = ButtonX;
        guard.buttons = LeftTrigger;
        assert(tryEm06AlertInput(&guard) && guard.action == 18);
    }

    for (ActorAction move : {em06Walk, em06Run}) {
        reset(0);
        type.walkSpeed = type.runSpeed = 10;
        guard.buttons = Up;
        guard.action = move == em06Walk ? 4 : 5;
        move(&guard);
        assert(guard.walk.brakingFrames == 10 && guard.walk.speed == 10);
        for (int i = 9; i >= 0; --i) {
            guard.buttons = 0;
            guard.movement = {};
            move(&guard);
            assert(guard.movement.z == -i && guard.walk.brakingFrames == i);
            if (i == 6) {
                guard.buttons = Up;
                move(&guard);
                assert(guard.movement.z == -12 && guard.walk.brakingFrames == 6);
            }
        }
        assert(guard.phase == 1);
        move(&guard);
        assert(guard.action == 3 && !(guard.flags & 0x40));
    }
    for (int id : {1, 19}) {
        reset(0);
        type.attachmentId = id;
        guard.buttons = Back | LeftThumb;
        samples[0] = 12;
        em06PatrolStance(&guard);
        assert(guard.action == 0 && (guard.buttons & 0x80000000));
        guard.buttons = 0;
        em06AlertStance(&guard);
        assert(guard.phase == 5 && clip == 9);
        guard.lighting.frame = 20;
        em06AlertStance(&guard);
        assert(sound == -1);
        ++guard.lighting.frame;
        em06AlertStance(&guard);
        assert(guard.phase == 6 && sound == 41 && !attachmentFlags());
        guard.flags |= AnimationEnded;
        em06AlertStance(&guard);
        assert(guard.phase == 2 && clip == 0);
        guard.buttons = LeftThumb;
        em06AlertStance(&guard);
        assert(guard.action == 3);
        guard.buttons = 0;
        em06PatrolStance(&guard);
        assert(guard.phase == 5 && clip == 10);
        guard.lighting.frame = 102;
        em06PatrolStance(&guard);
        assert(guard.phase == 6 && sound == (id == 19 ? 41 : 45));
        assert(attachmentFlags() == (id == 19 ? 0u : 0x100000u));
        guard.flags |= AnimationEnded;
        em06PatrolStance(&guard);
        assert(clip == 12 && !(guard.combatFlags & AlertStance));
    }
    reset(0);
    target.category = 1;
    em06Attack(&guard);
    assert(clip == 116 && guard.phase == 1 && played[3].type == FrameDamage);
    guard.contact = &target;
    em06Attack(&guard);
    assert(guard.phase == 2 && clip == 23 && !(guard.flags & AnchorsSet));
    guard.flags |= AnimationEnded;
    em06Attack(&guard);
    assert(guard.action == 3 && !(guard.stateFlags & 0x300));
}

static void em12Movement()
{
    for (int state : {0, AlertStance + 0}) {
        reset(0);
        guard.combatFlags = state;
        type.walkSpeed = 10;
        guard.buttons = Up | Right;
        em12Walk(&guard);
        assert(played == eventLists[0] && guard.movement.z == (state ? -10 : -8));
        assert(guard.lighting.rotation.y == (state ? 0.02617994f : 0.020943953f));
        guard.buttons = LeftThumb;
        em12Walk(&guard);
        assert(guard.action == (state ? 3 : 0));

        for (int side : {Left, Right}) {
            ActorAction turn = side == Left ? em12TurnLeft : em12TurnRight;
            reset(0);
            guard.combatFlags = state;
            type.strafeSpeed = 6;
            type.walkSpeed = 2;
            type.turnRate = 1;
            guard.buttons = side | Up | BlackButton;
            turn(&guard);
            assert(played == eventLists[side == Left ? 5 : 4]);
            assert((side == Left ? 1 : -1) * guard.movement.x > 7.9f);
            guard.buttons = side;
            turn(&guard);
            assert(guard.lighting.rotation.y == (side == Left ? -1.66f : 1.66f));
            guard.buttons = 0;
            turn(&guard);
            assert(guard.action == (state ? 0 : 3) && (guard.combatFlags & MovementChanging));
        }
    }

    reset(0);
    guard.buttons = Up;
    type.runSpeed = 7;
    em12Run(&guard);
    em12Run(&guard);
    assert(guard.movement.z == -7 && played == eventLists[1]);
    guard.flags |= 64;
    guard.recentButtons = ButtonX;
    em12Run(&guard);
    assert(guard.action == 60 && !(guard.flags & 64));

    reset(0);
    em12AlertStance(&guard);
    assert(guard.phase == 5 && clip == 9 && (guard.combatFlags & AlertStance));
    guard.flags |= AnimationEnded;
    em12AlertStance(&guard);
    assert(guard.phase == 2 && !clip);
    guard.buttons = 0x40000000;
    em12AlertStance(&guard);
    assert(guard.phase == 4 && clip == 11 && voice == 4 && (guard.flags & AnchorsSet));
    guard.buttons = LeftThumb;
    em12AlertStance(&guard);
    assert(!(guard.flags & AnchorsSet) && guard.action == 3);
    guard.buttons = 0;
    em12PatrolStance(&guard);
    assert(clip == 10 && !(guard.combatFlags & AlertStance));
    guard.flags |= AnimationEnded;
    em12PatrolStance(&guard);
    assert(clip == 12 && guard.phase == 2);
    guard.buttons = 0x8000000;
    em12PatrolStance(&guard);
    assert(clip == 11 && guard.phase == 4);
    guard.buttons = Up;
    assert(tryEm12PatrolInput(&guard) && guard.action == 4);
    assert(tryEm12AlertInput(&guard) && guard.action == 5);
    guard.recentButtons = ButtonB;
    grab = 1;
    assert(tryEm12AlertInput(&guard));
    guard.recentButtons |= ButtonX;
    assert(tryEm12AlertInput(&guard) && guard.action == 60);
}

static void em12Leaps()
{
    for (ActorAction leap : {em12Leap, em12Type68Leap}) {
        for (int pal : {0, 1}) {
            reset(pal ? Timing50Hz : 0);
            guard.playerIndex = 2;
            behaviors[6] = idleActor;
            leap(&guard);
            assert(clip == 116 && guard.behaviorId == 6);
            guard.flags |= AnimationEnded;
            leap(&guard);
            assert(clip == 117 && guard.damage == 10 && voice == 15 && sound == 65);
            assert(guard.movement.z == -6 && (guard.flags & AttackActive));
            for (int frame = 0; frame <= (pal ? 16 : 19); ++frame) {
                leap(&guard);
                bool falling = frame == (pal ? 16 : 19);
                assert((guard.movement.y > 0) == falling && guard.phaseFrame == falling);
                assert(!!(guard.flags & 0x40000) == falling);
            }
            guard.flags |= ActorLanded;
            guard.landingPosition = {100, 50, 30, 1};
            leap(&guard);
            assert(clip == 118 && !(guard.flags & AttackActive) && guard.phase == 3);
            assert(guard.lighting.position.y == 50);
            guard.movement = {};
            guard.flags |= AnimationEnded;
            leap(&guard);
            assert(guard.action == 3 && guard.movement.z == -12 * 0.89f);
            assert(!guard.movement.y && guard.lighting.rotation.y == 1.5707964f);
        }
    }
}

int main()
{
    initView();
    guardMovement();
    archery();
    em06Movement();
    em12Movement();
    em12Leaps();
    stances();
    inputs();
    assess(0);
    assess(Timing50Hz);
    pursue(0);
    pursue(Timing50Hz);
    patrol(0);
    patrol(Timing50Hz);
    search(0);
    search(Timing50Hz);
}
