#include "actor_walls.h"
#include "revival.h"
#include "stage_control.h"
#include "wall_cling.h"

// The normal player scheduler takes over after the placement search.
void updateStagePlayer(void *) { assert(false); }
void redrawStagePlayer(void *) { assert(false); }
static int stageUpdates, revivalDraws, revivalLights;
unsigned short getGameMode() { return 12; }
void updateStage(Actor *owner) { assert(owner == &actor); ++stageUpdates; }
int drawActorModel(ModelLighting *model, int mode)
{
    assert(model == &actor.lighting && mode == 2 && model->position.w == 1);
    ++revivalDraws;
    return 0;
}
void updateActorLights(Actor *owner) { assert(owner == &actor); ++revivalLights; }
int inLightVolume(const Vec4 *point) { assert(point == &actor.position); return 1; }
int updateModelBlend(ModelLighting *) { return 0; }
void initModelAnimation(ModelLighting *, int, int) { assert(false); }
float fitAnimationPose(JointPose *, ModelLighting *, int) { assert(false); return 0; }

static int wallResponse;
static bool terrainObstruction;
int pushFromTerrain(Actor *owner, TerrainWallWork *)
{
    assert(owner == &actor);
    return wallResponse;
}
int findTerrainWall(Actor *owner, const Vec4 *, Vec4 *, Vec4 *, float range)
{
    assert(owner == &actor && range > 0);
    return terrainObstruction;
}

static void checkRevivalPoint()
{
    prepareUse();
    actor.type->radius = 20;
    auto &search = actor.revival;
    search.center = {0, 30, 0, 1};
    search.destination = search.center;
    flatCell(20);
    revivalFloor = 0x80;
    assert(!tryRevivalPoint(&actor, 200));
    revivalFloor = 0x20000;
    revivalWalls = 1;
    assert(tryRevivalPoint(&actor, 200));
    assert(search.destination.x == 13 && search.destination.y == 10 && search.destination.z == 200);
    revivalWalls = 2;
    assert(!tryRevivalPoint(&actor, 200));
    revivalFloor = revivalWalls = 0;
    flatCell(150);
    assert(!tryRevivalPoint(&actor, 200));
    flatCell(149);
    wallResponse = OpposingWalls;
    assert(!tryRevivalPoint(&actor, 200));
    wallResponse = 0;
    terrainObstruction = true;
    assert(!tryRevivalPoint(&actor, 200));
    terrainObstruction = false;
    for (int i : {1, 2, 0}) {
        blockedRevivalLine = i;
        revivalLines = 0;
        assert(tryRevivalPoint(&actor, 200) == (i == 0));
        assert(revivalLines == (i == 1 ? 1 : 2));
    }
    assert(actor.position.y == 30 && actor.position.z == 0);

    // The unsuccessful search returns on the next update after its
    // final probe. A successful ring probe consumes an attempt, while
    // a successful attacker probe leaves its attempt index unchanged.
    for (bool ring : {true, false}) {
        for (bool reject : {true, false}) {
            auto probe = ring ? searchRevivalRing : searchNearAttacker;
            actor.phaseFrame = 0;
            revivalFloor = reject ? 0x80 : 0;
            revivalProbes = roll = 0;
            int calls = 1;
            while (!probe(&actor)) {
                ++calls;
                assert(calls <= 9);
            }
            assert(calls == (ring ? (reject ? 9 : 8) : 7));
            assert(revivalProbes == (reject ? (ring ? 8 : 6) : 1));
            assert(search.destination.z == (reject ? 0 : 200));
        }
    }
    revivalFloor = 0;
}

static void checkRevivalAction()
{
    checkRevivalPoint();
    // Start a fresh count of paired bounds updates and draws for the charm.
    bounds = draws = 0;
    assert(!actorDamageCategory(0) && !actorDamageCategory(5) && !actorDamageCategory(99));
    assert(actorDamageCategory(1) && actorDamageCategory(4) && actorDamageCategory(100));
    assert(actorDamageCategory(9999) && !actorDamageCategory(10000));

    for (int hz : {50, 60}) {
        for (bool nearAttacker : {true, false}) {
            Actor source = {};
            ActorType type = {};
            source.type = &type;
            type.character = nearAttacker ? 3 : 10;
            source.position = {40, 60, 100, 1};
            selectForUse(22);
            gameFlags = hz == 50 ? Timing50Hz : 0;
            actor.damageCategory = 100;
            actor.damageSource = &source;
            actor.flags = ActorDetached;
            actionsForUse[78] = useRevival;
            assert(!useActorItem(&actor));
            actor.combatFlags = 0x10000000;
            assert(!tryRevival(&actor) && actor.bag.slots[0].count == 2);
            actor.combatFlags = 0;
            assert(tryRevival(&actor) && actor.bag.slots[0].count == 1 && actor.action == 78);
            actor.updateAction(&actor);
            auto *item = actor.interactionItem;
            assert(item && actor.phase == 1 && actor.revival.useRing == !nearAttacker);
            assert(actor.revival.center.x == (nearAttacker ? 40 : 0) && actor.revival.center.y == 30);
            assert(actor.update == updateRevivingPlayer && actor.alternate == redrawRevivingPlayer);
            stageUpdates = revivalDraws = revivalLights = 0;
            actor.alternate(&actor);
            assert(stageUpdates == 1 && revivalDraws == 1 && revivalLights == 1);
            setupRevivalItem(item);
            assert(item->action == useRevivalItem);
            item->action(item);
            item->action(item);
            assert(item->postAction == updateRevivalContact);
            for (int i = 0; i < hz/4; ++i)
                item->postAction(item);
            motionResult = 0;
            item->action(item);
            assert(item->flags & ItemConsumed);
            actor.update(&actor);
            assert(actor.phase == 2 && actor.revival.delay == hz*3 && (actor.stateFlags & 0x800));
            assert(actor.requests == 65 && (actor.combatFlags & 0x200));
            assert(actor.previousPosition.y == actor.stagePosition.y);
            actor.alternate(&actor);
            assert(stageUpdates == 3 && revivalDraws == 1 && revivalLights == 1);
            for (int i = 0; i <= hz*3; ++i)
                actor.updateAction(&actor);
            assert(actor.phase == 2 && actor.revival.delay == -1);
            actor.updateAction(&actor);
            assert(actor.phase == (nearAttacker ? 3 : 4));
            flatCell(15);
            for (int i = 0; i < 9 && actor.phase != 5; ++i)
                actor.updateAction(&actor);
            assert(actor.phase == 5 && actor.revival.destination.y == 15);
            ActorAttachment second = {};
            equipmentForUse = {};
            equipmentForUse.children[1] = &second;
            healthAfterChange[0] = 7;
            flashDraws = 0;
            actor.updateAction(&actor);
            assert(actor.phase == 7 && actor.animation == 70 && actor.cameraMode == 10);
            assert(actor.update == updateStagePlayer && actor.alternate == redrawStagePlayer);
            assert(actor.health == 100 && actor.previousHealth == 7);
            assert(healthBeforeChange[0] == 100 && healthAfterChange[0] == 100);
            assert(playerBodies[0] == &actor && !(actor.flags & ActorDetached));
            assert(actor.stagePosition.y == 15 && actor.stagePosition.z == (nearAttacker ? 300 : 200));
            assert(actor.lighting.position.z == actor.stagePosition.z);
            assert(equipmentForUse.lighting.highlighted && second.lighting.highlighted);
            assert(!actor.interactionItem && (item->flags & ItemTriggered));
            checkFlash(0, hz == 50 ? 8 : 10);
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(actor.action == 3);
            equipmentForUse.children[1] = nullptr;
            unregisterPlayer(0);
            unregisterWorldItem(item);
            releaseWorldItem(item);
        }
    }
    gameFlags = 0;
}
