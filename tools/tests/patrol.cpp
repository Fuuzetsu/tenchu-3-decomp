#include "attachment_dust.h"
#include "oni_effect.h"
#include "eye_glow.h"
#include "model_effects.h"
#include "actor_events.h"
#include "block_pool.h"
#include "body_list.h"
#include "doors.h"
#include "enemy.h"
#include "flying_effects.h"
#include "model_draw.h"
#include "model.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "stage_resources.h"
#include <cassert>
#include <cstddef>

unsigned repeatButtons[2], renderFrame, gameFlags;
char debugText[256];
ActorType *actorTypes[256];
ActorAction enemyExitActions[116];
extern EnemyCommand *stage16Scripts[][2];

static int roll, draws, exits, registrations, removals, objectChecks, fallenChecks;
static Mission session;
static Actor player;
struct TestArea {
    AreaMap map;
    signed char area;
};

static TestArea zones[8];

static void setupZones()
{
    session.player = &player;
    mission = &session;
    for (int i = 0; i < 8; ++i) {
        auto &map = zones[i].map;
        map.width = map.cellSize = map.layerHeight = 40000;
        map.minZ = -40000;
        map.originX = map.zOffset = -10000;
        map.layers = 1;
        map.layerOffsets[0] = offsetof(TestArea, area);
        areaMaps[i] = &map;
    }
}
static float drop;

MissionStats missionStats[2];
SaveBuffer gameSave;
Actor *playerActors[2];
unsigned char *enemyPatterns[32];
static bool online, sessionHost, modelAvailable, loadComplete;
static int modelLoads, flies, rain, breath, bubbles, eyes, arms, auras, auraBreaths;
static unsigned color;

int onlineSessionActive() { return online; }
int isSessionHost() { return sessionHost; }
int modelReady(int) { return modelAvailable; }
int loadActorModel(ModelLighting *model, int id, int option)
{
    assert(!option);
    ++modelLoads;
    if (loadComplete)
        model->modelId = id;
    return loadComplete;
}
void initModelAnimation(ModelLighting *, int, int) {}
int advanceModelAnimation(ModelLighting *) { return 1; }
void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    if (joint == 9 || joint == 11) {
        *out = model->position;
        return;
    }
    if (joint == 10) {
        *out = {0, -140, 15, 1};
        return;
    }
    assert(joint == 1 && !model->position.x && !model->rotation.y);
    *out = {2, 10, 20, 1};
}
ActorAttachment *createAttachment(int, int mode, ModelLighting *, Actor *)
{
    assert(mode == 5);
    return nullptr;
}
void setAttachmentVisibility(ModelLighting *, int, int) {}
void idleActor(Actor *) {}
void waitForMission(void *) {}
Task *createRain(int amount, ModelLighting *) { assert(amount == 8); ++rain; return taskHead; }
Breath *createBreath(ModelLighting *, float *) { ++breath; return nullptr; }
Bubbles *createBubbles(ModelLighting *, float *) { ++bubbles; return nullptr; }
void createOniEffects(ModelLighting *, float *) {}
OniAura *createOniAura(ModelLighting *) { return nullptr; }
EyeGlow *createEyeEffect(ModelLighting *, float *) { ++eyes; return nullptr; }
Task *createArmEffect(ModelLighting *, float *) { ++arms; return 0; }
AttachmentDust *createAttachmentDust(EquipmentAttachment *, unsigned *, float) { return nullptr; }
Task *createAura(ModelLighting *, float *, unsigned tint) { color = tint; ++auras; return nullptr; }
Task *createAuraBreath(ModelLighting *, float *, unsigned tint) { assert(tint == color); ++auraBreaths; return nullptr; }
Task *createSecondAura(ModelLighting *, float *) { return nullptr; }
Task *createHeadEffect(ModelLighting *, float *) { return nullptr; }
Task *createSkullAura(ModelLighting *, float *) { return nullptr; }
FlyEffect *createFly(ModelLighting *) { ++flies; return nullptr; }

static void checkLayers()
{
    Vec4 p = {4260, -800, -1460, 1};
    assert(enemyAreaLayer(&p, 5) == 5);
    selectEnemyLayer = stage2EnemyLayer;
    assert(enemyAreaLayer(&p, 0) == 1);
    p.y = -799;
    assert(enemyAreaLayer(&p, 0) == 2);
    zones[0].area = 80;
    p.x = 3810;
    assert(enemyAreaLayer(&p, 1) == 1);
    p.x = 3811;
    assert(enemyAreaLayer(&p, 1) == 2);
    zones[2].area = 85;
    assert(enemyAreaLayer(&p, 2) == 2);
    p.x = 3810;
    assert(enemyAreaLayer(&p, 2) == 1);
    zones[0].area = 0;
    selectEnemyLayer = stage9EnemyLayer;
    p.z = -4200;
    assert(enemyAreaLayer(&p, 0) == 2);
    --p.z;
    assert(enemyAreaLayer(&p, 0) == 1);
    zones[0].area = 21;
    assert(enemyAreaLayer(&p, 1) == 2);
    zones[0].area = 20;
    assert(enemyAreaLayer(&p, 2) == 1);
    selectEnemyLayer = nullptr;
}

static void checkAreaActivation()
{
    Vec4 p = {};
    int layer = 0;
    currentStage = 0;
    setStageActive(0);
    assert(!positionIsActive(&p));
    missionFlags = 1;
    assert(positionIsActive(&p));
    missionFlags = 0;
    setStageActive(1);
    for (int area = 1; area <= 5; ++area) {
        zones[1].area = area;
        for (int slot = 0; slot < 6; ++slot) {
            loadedAreas[0] = 0x80 | slot;
            assert(positionIsActive(&p) == (area <= 3 ? slot == area - 1 : slot == 1 || slot == 4));
        }
    }
    currentStage = 1;
    activeAreaMask = ~0u;
    assert(!positionIsActive(&p));
    zones[2].area = -1;
    assert(positionIsActive(&p));
    activeAreaMask = 1 << 5;
    assert(!positionIsActive(&p));
    zones[2].area = 5;
    assert(positionIsActive(&p));
    currentStage = 2;
    layer = 2;
    zones[3].area = 3;
    assert(positionIsActive(&p) && !areaIsActive(&p, &layer));
    currentStage = 3;
    zones[2].area = 3;
    // Falling through to stage 4 admits a second area at exactly 3000.
    p.x = 3000;
    assert(positionIsActive(&p));
    ++p.x;
    assert(!positionIsActive(&p));
    setGameplaySuspension(1);
    for (int area = 0; area < 32; ++area) {
        zones[2].area = area;
        assert(positionIsActive(&p) == (area == 21 || area == 25));
    }
    setGameplaySuspension(0);
    p.x = 10500;
    zones[3].area = 5;
    assert(!positionIsActive(&p));
    player.position = p;
    assert(positionIsActive(&p));
    currentStage = 4;
    player.position = {};
    assert(!positionIsActive(&p));
    currentStage = 5;
    activeAreaMask = 1 << 7;
    assert(positionIsActive(&p));
    activeAreaMask = 1 << 3;
    assert(!positionIsActive(&p));
    currentStage = 6;
    zones[2].area = 9;
    p = {5730, -3700, -1200, 1};
    activeAreaMask = 1 << 10;
    assert(positionIsActive(&p));
    ++p.y;
    assert(!positionIsActive(&p));
    currentStage = 7;
    p = {740, -1240, -1920, 1};
    layer = 0;
    zones[4].area = 10;
    zones[5].area = 7;
    zones[6].area = 16;
    zones[7].area = 4;
    assert(positionIsActive(&p));
    assert(!areaIsActive(&p, &layer) && layer == 5);
    p.y = -2940;
    assert(stage7Area(&p, &layer) == 7 && layer == 6);
    p.y = -5500;
    assert(stage7Area(&p, &layer) == 16 && layer == 7);
    p.y = 0;
    assert(stage7Area(&p, &layer) == 4 && layer == 4);
    p = {3600, -1459, -1920, 1};
    assert(!stage7Floor(&p));
    --p.y;
    assert(stage7Floor(&p) == 1);
    currentStage = 8;
    assert(positionIsActive(&p) && !areaIsActive(&p, &layer));
    currentStage = 9;
    activeAreaMask = 1 << 9;
    assert(positionIsActive(&p) && !areaIsActive(&p, &layer));
    layer = 1;
    assert(areaIsActive(&p, &layer));
    for (int stage = 17; stage <= 29; stage += 12) {
        currentStage = stage;
        p.x = stage == 17 ? 10500 : 6100;
        assert(!positionIsActive(&p));
        player.position = p;
        assert(positionIsActive(&p));
        player.position = {};
    }
    currentStage = 30;
    const Vec4 ring[6] = {{0, 0, -3900}, {3699, 0, -3901}, {3700, 0, -4500},
                          {5700, 0, -5001}, {8300, 0, -5000}, {5690, 0, -3900}};
    for (int i = 0; i < 6; ++i) {
        player.position = ring[i];
        for (int j = 0; j < 6; ++j)
            assert(positionIsActive(&ring[j]) == ((j - i + 7) % 6 < 3));
    }
    player.position = {};
    activeAreaMask = 0;
}

static void checkEffects()
{
    Actor actor = {};
    currentStage = 1;
    actor.lighting.modelId = 44;
    startEnemyEffects(&actor);
    assert(!breath && bubbles == 1);
    actor.lighting.modelId = 31;
    startEnemyEffects(&actor);
    assert(breath == 1 && eyes == 1 && arms == 1);
    currentStage = 16;
    actor.lighting.modelId = 13;
    gameFlags = SplitScreen;
    startEnemyEffects(&actor);
    assert(!auras && rain == 1);
    gameFlags = 0;
    startEnemyEffects(&actor);
    assert(auras == 1 && auraBreaths == 1 && color == 0x30500a && rain == 2);
    actor.lighting.modelId = 40;
    for (roll = 0; roll < 4; ++roll)
        startEnemyEffects(&actor);
    assert(flies == 10 && rain == 6 && bubbles == 8);
    roll = 0;
}

int randomBelow(int limit) { return roll % limit; }
int randomInt() { return roll; }
void releaseActorModel(ModelLighting *) {}
void unregisterActor(CollisionBody *) { ++removals; }
void freeAttachment(ActorAttachment *) {}
void removeAttachedItems(ModelLighting *) {}
void removeItemsByCode(int) {}
void playActorSound(unsigned short, CollisionBody *) {}
void playModelChannel(ModelLighting *, int, int, int) {}
int registerActor(CollisionBody *) { ++registrations; return 0; }
int drawActorModel(ModelLighting *, int mode) { assert(mode == 3); return ++draws; }
int blendModelChannel(ModelLighting *, int, int, float) { return 0; }
float floorHeightAhead(Actor *actor, float distance)
{
    assert(distance == 120);
    return actor->position.y - drop;
}
int findNearbyObject(Vec4 *, Actor *) { ++objectChecks; return 1; }
int findNearbyFallen(Vec4 *, Actor *) { ++fallenChecks; return 1; }
short itemEffectActive() { return 0; }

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

static void checkStartup()
{
    static ActorAction actions[95];
    static ActorAnimation motions[13];
    for (auto &action : actions)
        action = idleActor;
    ActorType &type = *actorTypes[0];
    type.animations = motions;
    type.actions = type.behaviors = actions;
    type.appearance = 71;
    type.health = 75;
    type.guardDuration = 6;
    type.impactDuration = 4;
    type.category = 5100;
    type.radius = 50;
    type.height = -170;
    currentStage = 21;
    initTasks();
    initEnemies(currentStage);
    Vec4 point = {5, -40, -3, 1};
    assert(spawnEnemy(0, 3, 0.25f, &point));
    Actor *actor = stageActors.actors[0];
    updateEnemy(actor);
    assert(!modelLoads && actor->phase == 1);
    modelAvailable = true;
    updateEnemy(actor);
    assert(modelLoads == 1 && actor->phase == 1);
    loadComplete = true;
    updateEnemy(actor);
    assert(modelLoads == 2 && actor->phase == 3 && actor->guardTime == 48 && !actor->flags);
    updateEnemy(actor);
    assert(actor->phase == 0 && actor->flags == ActorReady && actor->action == 0 && actor->behaviorId == 6);
    assert(actor->alertState == 8 && actor->flags9c && actor->actorSerial == actor->serial);
    assert(actor->impactDuration == 32 && actor->position.y == -40 && actor->rotation.y == 0.25f);
    assert(actor->health == 75 && actor->maxHealth == 75 && actor->previousHealth == 75);
    assert(actor->localAnchor.z == 20 && actor->inputHistory.patterns == enemyPatterns);
    assert(addCollectedFunds(actor, 1200) == 1000 && !missionStats[0].collectedFunds);
    actor->playerIndex = 1;
    assert(addCollectedFunds(actor, 25) == 1000 && missionStats[1].collectedFunds == 1000);
    clearCollectedFunds(actor);
    assert(!actor->collectedFunds && !missionStats[1].collectedFunds);
    stopEnemies(0);
    assert(spawnEnemy(0, 4, 0, &point));
    updateEnemy(stageActors.actors[1]);
    assert(stageActors.activeEnemies == 1 && !stageActors.actors[1] && modelLoads == 2);
    freeRoster();

    type.appearance = 69;
    currentStage = 28;
    initTasks();
    initEnemies(currentStage);
    assert(stageActors.count == 5);
    runTasks(0);
    runTasks(0);
    for (int i = 0; i < 5; ++i) {
        Actor *enemy = stageActors.actors[i];
        assert(enemy->update == waitForMission && enemy->alternate == waitForMission);
        assert(enemy->lighting.textureSet == i % 3);
    }
    freeRoster();
}

static void checkDifficulty(int initial)
{
    static int totals[3];
    for (int level = 0; level < 3; ++level) {
        initTasks();
        initEnemies(currentStage);
        gameSave.data.difficulty = level;
        online = level != 0;
        sessionHost = level == 2;
        runTasks(0);
        int accepted = 0;
        for (int i = 0; i < initial; ++i) {
            auto &entry = enemyBank.placements[i];
            Actor *actor = stageActors.actors[i];
            if (!entry.id || !(entry.difficultyMask & (1 << level))) {
                assert(!actor);
                continue;
            }
            ++accepted;
            assert(actor && actor->phase == 3 && actor->enemyId == entry.id);
            assert(actor->enemyScripts == entry.scripts && actor->enemyGroup == entry.group);
            assert(actor->stagePosition.x == entry.position.x && actor->stagePosition.w == 1);
            assert(actor->homeRadiusSquared == entry.radius * entry.radius);
            assert(!!(actor->combatFlags & HasPatrol) == (!!entry.scripts[0] && !entry.mode));
        }
        assert(stageActors.activeEnemies == accepted);
        runTasks(0);
        assert(taskCount == accepted + 3);
        for (int i = 0; i < initial; ++i) {
            Actor *actor = stageActors.actors[i];
            if (!actor)
                continue;
            auto &entry = enemyBank.placements[i];
            assert(actor->flags == ActorReady && actor->group == (entry.mode ? 128 : 16));
            assert(actor->animation == 12 && actor->action == 3 && actor->behaviorId == 6);
            if (entry.waitForMission)
                assert(actor->update == waitForMission && actor->alternate == waitForMission);
            else if (level == 1)
                assert(actor->update == runRemoteEnemy && actor->alternate == drawRemoteEnemy);
            else
                assert(actor->update == runEnemy && actor->alternate == drawEnemy);
        }
        totals[level] += accepted;
        freeRoster();
    }
    if (currentStage == 30 && stageLayout == 2 && enemyLayout == 2)
        assert(totals[0] == 2392 && totals[1] == 2400 && totals[2] == 2411);
}

void checkEnemyBank()
{
    int placements = enemyBank.header->placementCount;
    assert(stageEnemyPlacements() == enemyBank.placements);
    for (int i = 0; i < placements; ++i)
        checkRoutes(enemyBank.placements[i].scripts);
    initTasks();
    initEnemies(currentStage);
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
    checkDifficulty(initial);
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
    Actor player = {};
    actor.enemyTarget = &player;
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
    assert(!actor.behaviorPhase && stageActors.noiseIndex == 1 && stageActors.noiseRangeSquared[0] == 2250000);
    stageActors = {};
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
    initEnemies(currentStage);
    assert(!stageActors.count && taskCount == 3 && !enemyShutdown && stageActors.groupActive[3]);
    for (int i = 0; i < 10; ++i) {
        assert(spawnPlacedEnemy(i));
        Actor *actor = stageActors.actors[i];
        auto &placement = stage21Enemies[i];
        assert(actor->normalUpdate == runEnemy && actor->normalAlternate == drawEnemy);
        assert(actor->enemyId == placement.id && actor->enemyScripts == placement.scripts);
        assert(actor->homePosition.x == placement.homeX * 10 && actor->stagePosition.z == placement.position.z);
    }
    Vec4 position = {50, 30, 100, 0};
    assert(spawnEnemy(3, 4, 0.25f, &position));
    Actor *actor = stageActors.actors[10];
    assert(actor->stagePosition.w == 1 && actor->viewHeading == 0.25f && actor->enemyId == 4);
    setStageActive(1);
    drawEnemy(actor);
    setStageActive(0);
    for (int i = 0; i < 10; ++i)
        drawEnemy(actor);
    assert(draws == 11 && !removals);
    drawEnemy(actor);
    drawEnemy(actor);
    assert(draws == 11 && removals == 1 && exits == 1);
    setStageActive(1);
    setGameplaySuspension(1);
    drawEnemy(actor);
    assert(draws == 11 && registrations == 1);
    currentStage = 3;
    zones[2].area = 21;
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
    stopEnemies(0);
    assert(enemyShutdown);
    freeRoster();
}

void checkEnemyFrames();
void checkEnemyMaster();
void checkSight();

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
    setupZones();
    checkLayers();
    checkAreaActivation();
    checkEffects();
    checkRoster();
    checkStartup();
    checkEnemyFrames();
    checkEnemyMaster();
    checkSight();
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
