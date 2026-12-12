#include "enemy.h"
#include "fade.h"
#include "model_draw.h"
#include "screen.h"
#include "stage_collision.h"
#include "test_vectors.h"
#include <cassert>
#include <cstdint>
#include <cstring>

short screenFadeAlpha;
StageLighting stageLighting[35];
static CollisionWork work;
SpritePacket *spriteBuffer = (SpritePacket *)&work;
void syncCollisionWork() {}

static void checkSelection()
{
    Actor actor = {}, players[2] = {}, guards[2] = {};
    for (int i = 0; i < 2; ++i) {
        players[i].playerIndex = i;
        playerActors[i] = &players[i];
        stageActors.actors[i] = &guards[i];
        guards[i].flags = ActorReady;
        guards[i].position.x = i ? 800 : -800;
    }
    stageActors.count = 2;
    assert(nearestActiveEnemy(&actor, 800) == guards + 1);
    assert(!nearestActiveEnemy(&actor, 799));
    guards[1].stateFlags = 0x80;
    assert(nearestActiveEnemy(&actor, 800) == guards);
    actor.flags9c = 1;
    selectEnemyTarget(&actor);
    assert(actor.enemyTarget == guards);
    actor.flags9c = 0;
    gameFlags = SplitScreen;
    currentStage = 1;
    for (renderFrame = 0; renderFrame < 64; ++renderFrame) {
        selectEnemyTarget(&actor);
        assert(actor.enemyTarget == &players[renderFrame / 32]);
    }
    actor.combatFlags = TargetVisible;
    actor.playerDistance[1] = 500;
    actor.playerDistance[0] = 50;
    selectEnemyTarget(&actor);
    assert(actor.enemyTarget == players + 1);
    actor.alertState = 8;
    selectEnemyTarget(&actor);
    assert(actor.enemyTarget == players);
    currentStage = 24;
    guards[0].position.x = 24;
    selectEnemyTarget(&actor);
    assert(actor.enemyTarget == guards);
    guards[0].position.x = 25;
    selectEnemyTarget(&actor);
    assert(actor.enemyTarget == players + 1);
    playerActors[0] = playerActors[1] = nullptr;
    stageActors = {};
    gameFlags = 0;
}

static void checkVolume(Actor &actor, Actor &target)
{
    VolumePreset preset = {0, 5, 0, 10, -20, 0x8000000f};
    stageLighting[0].volumes = &preset;
    stageLighting[0].volumeCount = 1;
    loadLightVolume(0, &preset);
    actor.behaviorPhase = 2;
    actor.position = {};
    activeEnemyVolumes = 1;
    assert(checkEnemyLight(&actor) && !actor.behaviorPhase && (actor.combatFlags & InLightVolume));
    float distance = 0;
    target.lighting.position.z = -89;
    assert(canSeeActor(&distance, &actor, &target, 0) && distance == 89);
    target.lighting.position.z = -91;
    assert(!canSeeActor(&distance, &actor, &target, 0) && distance == 91);
    actor.position.y = -100;
    assert(checkEnemyLight(&actor) && !(actor.combatFlags & InLightVolume));
    actor.position.x = 10;
    assert(checkEnemyLight(&actor));
    actor.position.x = 11;
    assert(!checkEnemyLight(&actor));
    stageLighting[0] = {};
    lightVolumes[0] = {};
    activeEnemyVolumes = 0;
}

static void checkObstacle(Actor &actor, Actor &target)
{
    static struct {
        CollisionGroup group;
        StageTriangle face;
    } obstacle;
    obstacle.group.count = 1;
    obstacle.group.min = {-25, -25, 0, 1};
    obstacle.group.max = {25, 25, 16, 1};
    obstacle.group.sphere = {0, 0, 8, 40};
    auto &wall = obstacle.face;
    wall.a = {-20, -20, 8};
    wall.b = {20, -20, 8, -8};
    wall.c = {0, 20, 8, 1};
    wall.normal = {0, 0, 1};
    wall.sphere = {0, 0, 8, 32};
    unsigned surface = 1 << 18;
    memcpy(&wall.a.w, &surface, sizeof(surface));
    unsigned address = (uintptr_t)&obstacle;
    assert((uintptr_t)&obstacle == address);
    collisionGroups = &address;
    actor.position = {7, 2, 3, 1};
    actor.rotation.y = 3.1415927f;
    target.position = target.lighting.position = {0, 10, 16, 1};
    actor.lighting.position = {};
    float distance;
    assert(canSeeActor(&distance, &actor, &target, 0));
    assert(canSeeObject(&actor, &target));
    collisionGroupCount = 1;
    assert(!canSeeActor(&distance, &actor, &target, 0));
    assert(!canSeeObject(&actor, &target));
    // The second probe goes another 150 units up and clears the wall.
    assert(canSeePoint(&actor, &target.position));
    assert(actor.position.x == 7 && actor.position.y == 2 && actor.position.z == 3);
    Vec4 hit = {};
    assert(checkForwardPath(&actor, 20, &hit) == 2 && hit.z == 8);
    assert(actor.position.z == 3 && (actor.combatFlags & 0x20000000));
    collisionGroupCount = 0;
    collisionGroups = nullptr;
}

void checkSight()
{
    checkSelection();
    currentStage = 0;
    ActorType type = {};
    type.sightRange = 1000;
    type.horizontalFov = type.verticalFov = 0.6f;
    Actor actor = {}, target = {};
    actor.type = &type;
    actor.enemyTarget = &target;
    actor.position = {6, 4, 7, 1};
    target.lighting.position = {0, 0, -999, 1};
    float distance = -1;
    screenFadeAlpha = 128;
    assert(!canSeeActor(&distance, &actor, &target, 0) && distance == -1);
    screenFadeAlpha = 0;
    assert(canSeeActor(&distance, &actor, &target, 0) && distance == 999);
    assert(actor.position.x == 6 && actor.position.y == 4 && actor.position.z == 7);
    target.lighting.position.z = -1000;
    assert(!canSeeActor(&distance, &actor, &target, 0));
    stageActors.alertLevel = 8;
    assert(canSeeActor(&distance, &actor, &target, 0));
    stageActors.alertLevel = 0;
    target.lighting.position.z = 500;
    assert(!canSeeActor(&distance, &actor, &target, 0));
    assert(canSeeActor(&distance, &actor, &target, TargetVisible));
    target.statusFlags = 8;
    assert(!canSeeActor(&distance, &actor, &target, 1) && (actor.combatFlags & IgnoreTarget));
    target.statusFlags = 0;
    target.stateFlags = 0x80000000;
    actor.combatFlags = TargetVisible;
    actor.targetDistance = 1000;
    assert(checkEnemyTarget(&actor));
    ++actor.targetDistance;
    assert(!checkEnemyTarget(&actor));
    target.stateFlags = 0;
    checkVolume(actor, target);
    checkObstacle(actor, target);
}
