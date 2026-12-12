#include "actor_events.h"
#include "block_pool.h"
#include "body_list.h"
#include "doors.h"
#include "enemy.h"
#include "model_draw.h"
#include "screen.h"
#include "stage_resources.h"
#include <cassert>

unsigned repeatButtons[2], renderFrame, gameFlags;
char debugText[256];
ActorType *actorTypes[256];
ActorAction enemyExitActions[116];
extern EnemyCommand *stage16Scripts[][2];

static int roll, draws, exits, registrations, removals, turns, noises, objectChecks, fallenChecks;
static bool visible;
static float drop;

int randomBelow(int limit) { return roll % limit; }
int randomInt() { return roll; }
void updateEnemyMaster(void *) {}
void updateEnemy(void *) {}
void runEnemy(void *) {}
void releaseActorModel(ModelLighting *) {}
void unregisterActor(Actor *) { ++removals; }
void freeAttachment(ActorAttachment *) {}
void removeAttachedItems(ModelLighting *) {}
void removeItemsByCode(int) {}
void playActorAnimation(Actor *, int, int) {}
void playActorSound(unsigned short, CollisionBody *) {}
void playModelChannel(ModelLighting *, int, int, int) {}
void recordNoise(const Vec4 *, float radius) { assert(radius == 2250000); ++noises; }
int registerActor(Actor *) { ++registrations; return 0; }
int drawActorModel(ModelLighting *, int mode) { assert(mode == 3); return ++draws; }
int blendModelChannel(ModelLighting *, int, int, float) { return 0; }
signed char areaIsActive(const Vec4 *, const int *) { return visible; }
float floorHeightAhead(Actor *actor, float distance)
{
    assert(distance == 120);
    return actor->position.y - drop;
}
int checkEnemyTarget(Actor *) { return 0; }
int checkEnemyLight(Actor *) { return 0; }
int findNearbyObject(Vec4 *, Actor *) { ++objectChecks; return 1; }
int findNearbyFallen(Vec4 *, Actor *) { ++fallenChecks; return 1; }
short itemEffectActive() { return 0; }
void turnTowardTarget(Actor *) { ++turns; }

static int scripts, commands;

static void checkRoutes(EnemyCommand **pair)
{
    if (!pair)
        return;
    for (int slot = 0; slot < 2; ++slot) {
        if (!pair[slot])
            continue;
        ++scripts;
        for (int i = 0; ; ++i) {
            assert(i < 48);
            ++commands;
            auto &step = pair[slot][i];
            Actor actor = {};
            actor.enemyScripts = pair;
            actor.scriptIndex = slot;
            actor.commandIndex = i;
            startEnemyCommand(&actor);
            assert((actor.scriptFlags & CommandStarted) && actor.commandId >= 1 && actor.commandId <= 23);
            assert(actor.scriptIndex < 2 && pair[actor.scriptIndex] && actor.commandIndex < 48);
            auto &target = pair[actor.scriptIndex][actor.commandIndex];
            if (step.action == 18)
                assert(actor.scriptIndex == step.angle);
            if (target.action == 5 || target.action == 11) {
                assert(actor.routeTarget.x == target.x * 10 && actor.routeTarget.z == target.z * 10);
            }
            if (step.flags & EndOfScript)
                break;
        }
    }
}

static void freeRoster()
{
    for (Task *task = taskHead->next; task->next; task = task->next)
        destroyTask(task);
    runTasks(0);
    assert(taskCount == 2);
    Task *tail = taskHead->next;
    resourcePool.release((void **)&tail);
    resourcePool.release((void **)&taskHead);
}

void checkEnemyBank()
{
    int placements = enemyBank.header->placementCount;
    assert(stageEnemyPlacements() == enemyBank.placements);
    for (int i = 0; i < placements; ++i)
        checkRoutes(enemyBank.placements[i].scripts);
    initTasks();
    initEnemies();
    int initial = !stageLayout && currentStage == 2 ? 14 : placements;
    assert(stageActors.activeEnemies == initial && stageActors.count == initial && taskCount == 3 + initial);
    for (int i = 0; i < initial; ++i) {
        Actor *actor = stageActors.actors[i];
        assert(actor && actor->actorIndex == i && !actor->phase && actor->update == updateEnemy);
        assert(actor->enemyDelay >= 10 && actor->enemyDelay < 50);
    }
    int spawned = initial, skipped = 0;
    for (int i = initial; i < placements; ++i) {
        assert(spawnPlacedEnemy(i));
        Actor *actor = stageActors.actors[spawned];
        if (!enemyBank.placements[i].id) {
            // Retail drops the task, leaves the slot free and subtracts one
            // active actor even though this task was never counted.
            ++skipped;
            assert(!actor && stageActors.count == spawned);
            continue;
        }
        ++spawned;
        assert(actor && actor->phase == 1 && actor->enemyScripts == enemyBank.placements[i].scripts);
    }
    assert(stageActors.count == spawned && stageActors.activeEnemies == spawned - skipped);
    freeRoster();
    if (currentStage == 30 && stageLayout == 2 && enemyLayout == 2)
        assert(scripts == 1996 && commands == 23091);
}

static void checkPlacements()
{
    int enemies = 0;
    auto check = [&enemies](int stage, auto &placements) {
        currentStage = stage;
        if (stage >= 0)
            assert(stageEnemyPlacements() == placements);
        for (auto &enemy : placements) {
            assert(enemy.id);
            checkRoutes(enemy.scripts);
            ++enemies;
        }
    };
    check(-1, unassignedEnemies);
    check(12, stage12Enemies);
    check(13, stage13Enemies);
    check(14, stage14Enemies);
    check(15, stage15Enemies);
    check(16, stage16Enemies);
    checkRoutes(stage16Scripts[6]);
    check(17, stage17Enemies);
    check(20, stage20Enemies);
    check(21, stage21Enemies);
    check(22, stage22Enemies);
    check(23, stage23Enemies);
    check(24, stage24Enemies);
    check(25, stage25Enemies);
    check(26, stage26Enemies);
    stageLayout = 1;
    check(26, stage26AlternateEnemies);
    stageLayout = 0;
    check(28, stage28Enemies);
    assert(enemies == 142 && scripts == 79 && commands == 941);
    scripts = commands = 0;
}

static void checkMovement()
{
    EnemyCommand path[] = {
        {5, 0, 0, 1, HasPosition, 0, -50}, {8, 90}, {1, 0, 0, 1}, {38, 0, 0, 0, EndOfScript}
    };
    EnemyCommand *pair[] = {path, nullptr};
    Actor actor = {};
    actor.actorIndex = 1;
    actor.targetDistance = 5000;
    actor.enemyScripts = pair;
    assert(playEnemyScript(&actor) == 1 && actor.routeTarget.z == -500);
    actor.position.z = -460;
    assert(playEnemyScript(&actor) == 1);
    actor.position.z = -461;
    assert(!playEnemyScript(&actor) && !actor.commandTime);
    assert(!playEnemyScript(&actor) && actor.commandIndex == 1);
    assert(playEnemyScript(&actor) == 8);
    actor.lighting.rotation.y = 1.56f;
    assert(!playEnemyScript(&actor) && actor.commandIndex == 2 && actor.lighting.rotation.y == actor.routeHeading);
    assert(!playEnemyScript(&actor) && actor.commandIndex == 2);
    assert(!playEnemyScript(&actor) && actor.commandIndex == 3);
    actor.position.z = 0;
    actor.lighting.rotation.y = 0;
    assert(playEnemyScript(&actor) == 1 && actor.commandIndex == 0);
    actor.flags = 0x8000;
    for (int pal = 0; pal <= 1; ++pal) {
        gameFlags = pal ? Timing50Hz : 0;
        for (int shortWait = 0; shortWait <= 1; ++shortWait) {
            actor.enemyFlags = shortWait;
            actor.combatFlags = 0;
            actor.recoveryFrames = 0;
            for (int i = 0; i < (shortWait ? 15 : 91); ++i)
                assert(playEnemyScript(&actor) == 1 && !actor.recoveryFrames);
            assert(playEnemyScript(&actor) == 1 && actor.recoveryFrames == (pal ? 300 : 360));
            assert(!actor.blockedFrames && (actor.combatFlags & 0x80000));
        }
    }
    gameFlags = 0;
    actor.combatFlags = 0;
    actor.blockedFrames = 15;
    drop = 340;
    assert(playEnemyScript(&actor) == 0x101);
    drop = 0;
    actor.flags = 0;
    actor.combatFlags = 0x1000000;
    assert(playEnemyScript(&actor) == 64 && actor.alertState == 2 && actor.alertRange == 500);
    assert(!actor.behaviorPhase && turns == 1 && noises == 1);
    actor.combatFlags = 0;
    for (renderFrame = 0; renderFrame < 64; ++renderFrame) {
        playEnemyScript(&actor);
        assert(objectChecks == (renderFrame >= 31) && fallenChecks == (renderFrame == 63));
    }
    assert((actor.combatFlags & 0xc00000) == 0xc00000);
}

static void checkRoster()
{
    static ActorType type = {};
    for (auto &p : actorTypes)
        p = &type;
    enemyExitActions[0] = [](Actor *) { ++exits; };
    initTasks();
    currentStage = 21;
    initEnemies();
    assert(!stageActors.count && taskCount == 3 && !enemyShutdown && stageActors.groupActive[3]);
    for (int i = 0; i < 10; ++i) {
        assert(spawnPlacedEnemy(i));
        Actor *actor = stageActors.actors[i];
        auto &placement = stage21Enemies[i];
        assert(actor->enemyUpdate == runEnemy && actor->enemyAlternate == drawEnemy);
        assert(actor->enemyId == placement.id && actor->enemyScripts == placement.scripts);
        assert(actor->homePosition.x == placement.homeX * 10 && actor->stagePosition.z == placement.position.z);
    }
    Vec4 position = {50, 30, 100, 0};
    assert(spawnEnemy(3, 4, 0.25f, &position));
    Actor *actor = stageActors.actors[10];
    assert(actor->stagePosition.w == 1 && actor->viewHeading == 0.25f && actor->enemyId == 4);
    visible = true;
    drawEnemy(actor);
    visible = false;
    for (int i = 0; i < 10; ++i)
        drawEnemy(actor);
    assert(draws == 11 && !removals);
    drawEnemy(actor);
    drawEnemy(actor);
    assert(draws == 11 && removals == 1 && exits == 1);
    visible = true;
    setGameplaySuspension(1);
    drawEnemy(actor);
    assert(draws == 11 && registrations == 1);
    currentStage = 3;
    drawEnemy(actor);
    assert(draws == 12);
    setGameplaySuspension(0);
    actor->playerDistance[0] = actor->playerDistance[1] = 3501;
    actor->alertState = 4;
    assert(enemyInRange(actor, 3500, 1) && !enemyInRange(actor, 3500, 0));
    assert(!removeEnemy(actor));
    actor->flags |= ActorReady;
    stageActors.nearbyEnemies[1][2] = actor;
    assert(removeEnemy(actor) && !stageActors.actors[10] && !stageActors.nearbyEnemies[1][2]);
    runTasks(0);
    assert(stageActors.activeEnemies == 11);
    runTasks(0);
    assert(stageActors.count == 11 && stageActors.activeEnemies == 10 && removals == 2);
    stopEnemies();
    assert(enemyShutdown);
    freeRoster();
}

void checkPatrol()
{
    EnemyCommand choice = {9};
    EnemyCommand *script = &choice;
    Actor actor = {};
    actor.enemyScripts = &script;
    for (roll = 0; roll < 100; ++roll) {
        assert(rollFunds(ItemCodeBase + 56) == (roll < 40 ? 0 : roll < 70 ? 5 : roll < 90 ? 10 : 30));
        assert(rollFunds(ItemCodeBase + 57) == (roll < 50 ? 100 : roll < 80 ? 150 : roll < 95 ? 200 : 300));
        startEnemyCommand(&actor);
        assert(actor.commandId == (roll < 40 ? 3 : roll < 80 ? 4 : roll < 95 ? 6 : 7));
    }
    roll = 0;
    checkPlacements();
    checkMovement();
    checkRoster();
    Actor fallen[64] = {};
    for (int i = 0; i < 64; ++i) {
        fallen[i].position.x = (float)i;
        assert(!registerFallenActor(&fallen[i]));
    }
    assert(registerFallenActor(&actor) == -1);
    unregisterFallenActor(&fallen[0]);
    assert(fallenCount == 63 && fallenActors[63] == &fallen[63]);
    Actor **list;
    float *distances;
    assert(findFallenActors(&list, &distances, &actor, 9) == 3 && list[2] == &fallen[3] && distances[2] == 9);
    resetFallenActors();
    assert(!findFallenActors(&list, &distances, &actor, 9));
}
