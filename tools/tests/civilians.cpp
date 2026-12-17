#include "actor_events.h"
#include "civilian.h"
#include "screen.h"
#include "test_vectors.h"
#include "test_view.h"
unsigned gameFlags, renderFrame;
StageActors stageActors;
Actor *playerActors[2];

static Actor player, npc;
static ActorType type;
static ActorAction actions[105], behaviors[10];
static ActionBlend blends[80];
static ActorFrameEvent *events[3];
static int clip, blend, voice, channel[2], eventCalls, pathBlocked, spotted;
static int samples[4], consumed, scans;
static float floorY;

int randomInt()
{
    assert(consumed < 4);
    return samples[consumed++];
}

int randomBelow(int limit)
{
    int value = randomInt();
    assert(value >= 0 && value < limit);
    return value;
}

void playActorAnimation(Actor *actor, int animation, int frames)
{
    clip = actor->animation = animation;
    blend = frames;
    actor->flags &= ~AnimationEnded;
}

void playModelChannel(ModelLighting *, int index, int sequence, int)
{
    assert(index == 0 || index == 1);
    channel[index] = sequence;
}

int playFrameEvents(Actor *, ActorFrameEvent *)
{
    ++eventCalls;
    return 0;
}

void resetActionState(Actor *) {}
void jointPosition(Vec4 *, ModelLighting *, int) { assert(false); }
void playActorVoice(Actor *, int value) { voice = value; }
int checkForwardPath(Actor *, float, Vec4 *) { return pathBlocked; }
int checkEnemyTarget(Actor *) { return spotted; }
int findNearbyFallen(Vec4 *, Actor *) { scans |= 1; return 1; }
int findNearbyObject(Vec4 *, Actor *) { scans |= 2; return 1; }
float floorHeightAhead(Actor *, float) { return floorY; }
int canSeeActor(float *, Actor *, Actor *, unsigned) { return spotted; }

static void reset()
{
    stageActors = {};
    player = {};
    npc = {};
    npc.type = &type;
    npc.actionBlends = blends;
    npc.enemyTarget = &player;
    type.actions = actions;
    type.behaviors = behaviors;
    type.eventLists = events;
    type.turnRate = 0.04f;
    type.walkSpeed = 1.2f;
    type.runSpeed = 2.5f;
    npc.maxHealth = npc.health = 20;
    npc.targetDistance = 500;
    playerActors[0] = &player;
    playerActors[1] = 0;
    clip = blend = voice = channel[0] = channel[1] = -1;
    consumed = scans = eventCalls = pathBlocked = spotted = gameFlags = 0;
    samples[0] = samples[1] = samples[2] = samples[3] = 0;
    renderFrame = 1;
}

static void input()
{
    reset();
    npc.buttons = Up | Left;
    assert(tryCivilianPatrol(&npc) && npc.action == 4);
    assert(tryCivilianEscape(&npc) && npc.action == 5);
    npc.buttons |= BlackButton;
    assert(tryCivilianPatrol(&npc) && npc.action == 5);
    assert(tryCivilianEscape(&npc) && npc.action == 4);
    assert(tryNpc00Patrol(&npc) && npc.action == 4);
    assert(tryNpc00Escape(&npc) && npc.action == 4);
    npc.recentButtons = ButtonA;
    int directions[] = {0, Up, Left, Right, Down, LeftTrigger | Up};
    int jumps[] = {30, 30, 33, 34, 32, 17};
    npc.stateFlags = 2;
    for (int i = 0; i < 6; ++i) {
        npc.buttons = directions[i];
        assert(tryCivilianPatrol(&npc) && npc.action == jumps[i]);
    }
    assert(!(npc.stateFlags & 2));
    npc.recentButtons = 0;
    backAwayCivilian(&npc);
    assert(!tryCivilianPatrol(&npc));
    assert(tryCivilianEscape(&npc) && npc.action == 1);
    stopCivilian(&npc);
    assert(!npc.buttons && !tryNpc00Escape(&npc));
}

static void gestures()
{
    int clips[] = {167, 168, 169, 170, 171, 172, -1, -1, 1, 165, 166, -1, 164};
    for (int i = 0; i < 13; ++i) {
        reset();
        npc.buttons = Back;
        samples[0] = i;
        assert(tryCivilianGesture(&npc) == (clips[i] != -1));
        assert(consumed == 1 && clip == clips[i]);
        if (clip != -1)
            assert(npc.action == 3 && npc.phase == 4 && (npc.combatFlags & InhibitPatrolAction));
    }
    reset();
    npc.buttons = 0x30000000;
    assert(tryCivilianGesture(&npc) && clip == 165 && channel[0] == 7 && channel[1] == 6);
    npc.buttons = 0;
    npc.flags |= AnimationEnded;
    idleCivilian(&npc);
    assert(npc.phase == 2 && clip == 12 && channel[0] == 0 && channel[1] == 2);
}

static void movementActions()
{
    reset();
    npc.buttons = Up | Left;
    walkCivilian(&npc);
    assert(npc.phase == 1 && clip == 13 && eventCalls == 1 && npc.movement.z == -type.walkSpeed);
    assert(npc.lighting.rotation.y == -type.turnRate * 0.8f);
    npc.buttons = 0;
    walkCivilian(&npc);
    assert(npc.action == 3 && (npc.combatFlags & ChangingMovement));

    npc.combatFlags = CivilianAlarmed;
    npc.buttons = Up | BlackButton;
    walkCivilian(&npc);
    assert(clip == 2 && npc.walk.speed == type.walkSpeed * 0.66f);
    npc.buttons = Up;
    walkCivilian(&npc);
    assert(npc.action == 5 && npc.phase == 0);
    npc.lighting.rotation.y = 0;
    npc.movement = {};
    runCivilian(&npc);
    assert(clip == 6 && npc.movement.z == 0);
    runCivilian(&npc);
    assert(npc.movement.z == -type.runSpeed);
    npc.buttons = 0;
    runCivilian(&npc);
    assert(npc.action == 0);
    runNpc00(&npc);
    assert(npc.cameraMode == 2 && clip == 6);

    reset();
    npc.buttons = Right;
    turnCivilianRight(&npc);
    float step = 1.66f * type.turnRate;
    assert(clip == 21 && npc.lighting.rotation.y == step);
    npc.buttons = 0;
    turnCivilianRight(&npc);
    assert(npc.lighting.rotation.y == step && npc.action == 3);
    turnNpc00Left(&npc);
    assert(clip == 20 && npc.lighting.rotation.y == 0);
    npc.buttons = LeftThumb;
    turnNpc00Left(&npc);
    assert(npc.action == 0 && npc.lighting.rotation.y == -step);
    assert(npc.flags & AnchorsSet);
    npc.buttons = 0;
    alarmedNpc00(&npc);
    assert(npc.phase == 5 && clip == 9);
    npc.flags |= AnimationEnded;
    alarmedNpc00(&npc);
    assert(npc.phase == 2 && !(npc.flags & AnchorsSet));
    npc.buttons = LeftThumb;
    alarmedNpc00(&npc);
    assert(npc.action == 3);
    idleNpc00(&npc);
    assert(clip == 10 && npc.phase == 5);
}

static void alarm()
{
    reset();
    npc.buttons = LeftThumb;
    idleCivilian(&npc);
    assert(npc.action == 0 && (npc.flags & AnchorsSet));
    npc.buttons = 0;
    alarmedCivilian(&npc);
    assert(clip == 176 && npc.phase == 5);
    npc.flags |= AnimationEnded;
    alarmedCivilian(&npc);
    assert(clip == 0 && (npc.combatFlags & CivilianAlarmed));
    npc.buttons = 0x2000000;
    alarmedCivilian(&npc);
    assert(clip == 173 && voice == 4 && npc.phase == 20);
    npc.flags |= AnimationEnded;
    samples[0] = 359;
    alarmedCivilian(&npc);
    assert(clip == 174 && npc.behaviorTimer == 599 && npc.phase == 21);
    for (int i = 0; i < 599; ++i)
        alarmedCivilian(&npc);
    assert(npc.phase == 21 && npc.behaviorTimer == 0);
    alarmedCivilian(&npc);
    assert(clip == 175 && npc.phase == 22 && npc.behaviorTimer == -1);
    alarmedCivilian(&npc);
    assert(npc.phase == 22);
    npc.flags = AnimationEnded;
    alarmedCivilian(&npc);
    assert(npc.phase == 22);
    npc.flags |= AnchorsSet;
    alarmedCivilian(&npc);
    assert(npc.phase == 2 && clip == 0 && !(npc.flags & AnchorsSet));
    npc.buttons = LeftThumb;
    alarmedCivilian(&npc);
    idleCivilian(&npc);
    assert(clip == 1 && npc.phase == 5);
    npc.flags |= AnimationEnded;
    idleCivilian(&npc);
    assert(!(npc.combatFlags & CivilianAlarmed) && clip == 12);
}

static void route()
{
    reset();
    playerActors[0] = 0;
    assert(!followCivilianRoute(&npc) && npc.behaviorPhase == 0);
    playerActors[1] = &player;
    npc.position = civilianRoute[0];
    npc.position.x += 45;
    assert(followCivilianRoute(&npc) == (Up | Right));
    npc.lighting.rotation.y = 1.5707964f;
    assert(followCivilianRoute(&npc) == Up);
    for (int i = 0; i < 8; ++i) {
        npc.position = civilianRoute[i];
        npc.position.y += 1000;
        assert(!followCivilianRoute(&npc) && npc.commandIndex == i + 1);
    }
    assert(npc.behaviorPhase == 100 && !followCivilianRoute(&npc));
    npc.behaviorPhase = 10;
    npc.flags = AnimationEnded;
    assert(!followCivilianRoute(&npc) && npc.behaviorPhase == 1 && clip == 12);
}

static void patrol()
{
    reset();
    npc.combatFlags = InhibitPatrolAction | 0x2000000;
    samples[0] = 43;
    samples[1] = 1;
    samples[2] = 17;
    assert(!wanderCivilian(&npc) && consumed == 3);
    assert(npc.behaviorTimer == 137 && npc.behaviorInput == Left && npc.behaviorPhase == 20);
    npc.combatFlags = 0;
    npc.behaviorTimer = 0;
    assert(!wanderCivilian(&npc) && channel[1] == 2 && npc.behaviorPhase == 10);
    npc.flags = MovementBlocked;
    assert(wanderCivilian(&npc) == Left && npc.behaviorTimer == 45);
    renderFrame = 32;
    wanderCivilian(&npc);
    assert(scans == 2 && (npc.combatFlags & FoundObject));
    renderFrame = 64;
    npc.behaviorPhase = 10;
    wanderCivilian(&npc);
    assert(scans == 3 && (npc.combatFlags & FoundFallen));

    reset();
    npc.behaviorPhase = 1;
    npc.behaviorTimer = 4;
    npc.flags = MovementBlocked;
    npc.enemyFlags = 1;
    floorY = -340;
    assert(wanderCivilian(&npc) == (Up | ButtonA));
    floorY = -341;
    gameFlags = Timing50Hz;
    assert(wanderCivilian(&npc) == Up && npc.behaviorPhase == 10);
    assert(npc.behaviorTimer == 37 && npc.behaviorInput == (Up | Right));
    stageActors.alertLevel = 8;
    assert(wanderCivilian(&npc) == LeftThumb && npc.alertState == 2 && voice == 0);
}

static void proximity()
{
    reset();
    Actor enemies[6] = {};
    float distances[] = {40, 40, 80, 90, 32, 51};
    player.playerIndex = 1;
    for (int i = 0; i < 6; ++i) {
        enemies[i].actorIndex = i;
        enemies[i].enemyTarget = &player;
        enemies[i].targetDistance = distances[i];
    }
    Actor **list = stageActors.nearbyEnemies[1];
    for (int i = 0; i < 3; ++i)
        assert(rankNearbyEnemy(&enemies[i]) && list[i] == &enemies[i]);
    assert(!rankNearbyEnemy(&enemies[3]));
    assert(rankNearbyEnemy(&enemies[4]) && list[0] == &enemies[4]);
    assert(list[1] == &enemies[1] && list[2] == &enemies[0]);
    assert(rankNearbyEnemy(&enemies[0]) && list[2] == &enemies[0]);
    list[2]->targetDistance = -1;
    assert(rankNearbyEnemy(&enemies[5]) && list[2] == &enemies[5]);
    assert(enemies[0].targetDistance == 100000 && !stageActors.nearbyEnemies[0][0]);

    reset();
    assert(startCivilianSearch(&npc) == LeftThumb && npc.alertState == 2);
    npc.combatFlags = TargetVisible;
    assert(!watchCivilianTarget(&npc) && voice == 17 && npc.behaviorTimer == 473);
    npc.behaviorTimer = 0;
    assert(watchCivilianTarget(&npc) == LeftThumb && npc.alertState == 8 && voice == 0);
    npc.combatFlags = 0;
    npc.behaviorPhase = 1;
    npc.behaviorTimer = 0;
    npc.scriptFlags = CommandStarted;
    assert(searchCivilianArea(&npc) == LeftThumb && !npc.alertState && !npc.scriptFlags);
    npc.combatFlags = TargetVisible;
    npc.behaviorPhase = 1;
    npc.behaviorTimer = 0;
    assert(!checkCivilianThreat(&npc) && npc.alertState == 8 && voice == 1);
}

static void escape()
{
    reset();
    npc.combatFlags = TargetVisible;
    npc.targetDistance = 299;
    assert(!fleeCivilianTarget(&npc) && npc.behaviorPhase == 10);
    samples[0] = 65;
    assert(fleeCivilianTarget(&npc) == 0x2000000);
    npc.health = 19;
    samples[1] = 65;
    assert(!fleeCivilianTarget(&npc) && npc.behaviorPhase == 50);
    assert(npc.behaviorTimer == 600);
    npc.flags = MovementBlocked;
    npc.contactNormal.z = 1;
    npc.blockedFrames = 30;
    assert(fleeCivilianTarget(&npc) == Up && npc.blockedFrames == 31);
    assert(fleeCivilianTarget(&npc) == (Up | ButtonA) && !npc.blockedFrames);
    npc.blockedFrames = 31;
    player.stateFlags = 0x200;
    assert(fleeCivilianTarget(&npc) == Up && !(npc.combatFlags & TargetVisible));
    assert(!fleeCivilianTarget(&npc) && npc.alertState == 2);

    reset();
    npc.combatFlags = TargetVisible;
    npc.behaviorPhase = 40;
    npc.behaviorTimer = 50;
    npc.flags = MovementBlocked;
    npc.contactNormal.x = 1;
    npc.blockedFrames = 31;
    assert(fleeCivilianTarget(&npc) == (Up | BlackButton) && npc.blockedFrames == 31);
    player.position.x = 10;
    gameFlags = Timing50Hz;
    turnAwayFromTarget(&npc);
    assert(absoluteValue(npc.lighting.rotation.y - 0.18849556f) < 0.00001f);
}

int main()
{
    initView();
    input();
    gestures();
    movementActions();
    alarm();
    route();
    patrol();
    proximity();
    escape();
}
