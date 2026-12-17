#include "actor_events.h"
#include "actor_fall.h"
#include "enemy_responses.h"
#include "guard_stance.h"
#include "item_manager.h"
#include "results.h"
#include "screen.h"
#include "test_vectors.h"
#include "test_view.h"

unsigned gameFlags, missionFlags;
StageActors stageActors;
MissionStats missionStats[2];
static Actor guard, target;
static ActorType type;
static ActorAnimation clips[224];
static ActorAction actions[105], behaviors[4];
static unsigned short voices[20];
static ActorFrameEvent *eventLists[17];
static int samples[8], draws, sound, voice, clip, attachment, events, noises;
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

void setAttachmentVisibility(ModelLighting *, int visible, int alternate)
{
    assert(!alternate);
    attachment = visible;
}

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
void jointPosition(Vec4 *, ModelLighting *, int) { assert(false); }
int playFrameEvents(Actor *, ActorFrameEvent *) { ++events; return 0; }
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
    sound = voice = clip = attachment = -1;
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
    assert(!bossStartSearch(&guard) && attachment == 1 && guard.combatFlags & AlertStance);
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
    assert((guard.combatFlags & AlertStance) && attachment == -1);
    guard.lighting.frame = 17;
    guard.flags |= AnimationBlending;
    guardAlertStance(&guard);
    assert(attachment == -1);
    guard.flags &= ~AnimationBlending;
    guardAlertStance(&guard);
    assert(guard.phase == 51 && sound == 41 && attachment == 1);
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
    assert(attachment == 1 && guard.phase == 50);
    ++guard.lighting.frame;
    guardIdleStance(&guard);
    assert(attachment == 0 && sound == 45 && guard.phase == 51);
    guard.flags |= AnimationEnded;
    guardIdleStance(&guard);
    guardIdleStance(&guard);
    assert(clip == 12 && guard.phase == 3 && !guard.combatFlags);
    type.attachmentId = 17;
    guard.phase = 50;
    attachment = -1;
    guardAlertStance(&guard);
    assert(guard.phase == 51 && attachment == -1);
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

int main()
{
    initView();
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
