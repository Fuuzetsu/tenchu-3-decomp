#include "wall_cling.h"
#include "stage_callbacks.h"
#include "stage_control.h"

unsigned missionFlags;
signed char currentArea;

static void checkStageAlignment()
{
    Mission scene = {};
    mission = &scene;
    scene.player = &actor;
    currentArea = 15;
    stageBoxQuery = queryStage0Box;
    for (unsigned rate : {0u, unsigned(Timing50Hz)}) {
        setupFall();
        gameFlags = rate;
        actor.position = actor.stagePosition = {3100, -1500, -6900, 1};
        actor.routeTarget = {3, 4, 5, 6};
        assert(checkStageAlignment(&actor) == 1);
        assert(actor.wall.box == 4 && actor.wall.alignmentPhase == 2);
        assert(checkStageAlignment(&actor) == 1 && actor.wall.alignmentTime == 0);
        actor.lighting.rotation.y = pi - 0.1f;
        for (int i = 0; i < (rate ? 2 : 3); ++i)
            assert(checkStageAlignment(&actor) == 1);
        assert(checkStageAlignment(&actor) == 2);
        assert(actor.lighting.rotation.y == pi && actor.wall.alignmentPhase == 3);
        assert(actor.routeTarget.x == 105 && actor.routeTarget.y == 0 && actor.routeTarget.z == 0);
        assert(!tryWallCling(&actor, 0, 0) && actor.action == 28);
        actor.wall.alignmentPhase = 1;
        assert(checkStageAlignment(&actor) == 1);
        actor.position.x = 3090 - 1;
        assert(checkStageAlignment(&actor) == 0 && !actor.wall.alignmentPhase);
    }
    stageBoxQuery = nullptr;
    currentArea = 0;
    mission = nullptr;
}

static void clingSurface(unsigned flags = 0x40000)
{
    placePlatform(0x20000, 50, 0);
    placeWall();
    platform.group.min = {-400, -300, -300, 1};
    platform.group.max = {400, 300, 300, 1};
    platform.group.sphere.w = 600;
    auto &wall = platform.wall;
    wall.a = {-350, -250, 0, 0};
    wall.b = {350, -250, 0, 0};
    wall.c = {0, 250, 0, 1};
    wall.sphere = {0, 0, 0, 500};
    std::memcpy(&wall.a.w, &flags, 4);
    actor.stagePosition = {0, 100, -35, 1};
    actor.lighting.rotation.y = 0;
}

static void checkWallCling()
{
    checkStageAlignment();
    clingSurface();
    actor.playerIndex = 2;
    assert(!tryWallCling(&actor, 0, pi));
    actor.playerIndex = 0;
    stageActors.alertLevel = 8;
    assert(!tryWallCling(&actor, 0, pi));
    stageActors.alertLevel = 0;
    assert(!tryWallCling(&actor, 1, pi));
    assert(tryWallCling(&actor, 0, pi));
    assert(actor.action == 63 && std::fabs(actor.wall.heading) < 1e-5f);
    assert(std::fabs(actor.stagePosition.z + 50) < 1e-4f);
    assert(actor.previousPosition.z == actor.stagePosition.z);
    actor.movement = {6, 0, 0, 0};
    assert(!moveOnWall(&actor));
    assert(std::fabs(actor.movement.x - 6) < 1e-4f && std::fabs(actor.movement.z) < 1e-4f);
    assert(!actor.wall.edgeDelay && actor.wall.ahead == TriangleWall);
    collisionGroupCount = 0;
    actor.movement.x = 6;
    assert(!moveOnWall(&actor));
    assert(!actor.movement.x && !actor.movement.z && actor.wall.edgeDelay == 10);
    clingSurface(0x140000);
    assert(!tryWallCling(&actor, 0, 0));
    clingSurface();
    actor.stagePosition.z = -70;
    actor.lighting.rotation.y = pi;
    actor.stickHeading = 0;
    actor.stickSpeed = 2;
    assert(tryWallCling(&actor, 0, 0));
    chooseWallAnimation(&actor);
    assert(actor.wall.animation == 146 && !actor.wall.direction);
    actor.lighting.rotation.y = -pi / 2;
    chooseWallAnimation(&actor);
    assert(actor.wall.animation == 147 && actor.wall.direction == 1);
    actor.lighting.rotation.y = pi / 2;
    chooseWallAnimation(&actor);
    assert(actor.wall.animation == 148 && actor.wall.direction == 2);

    // Height falls by 300 across the cell between X=20 and X=40.
    reset();
    for (auto &row : grid.heights)
        for (int x = 8; x <= 12; ++x)
            row[x] = 0;
    actor.position = actor.stagePosition = {-10, 200, 0, 1};
    Vec4 direction = {1, 0, 0, 0}, point = {}, normal = {};
    CollisionResult hit = {};
    float travel;
    assert(crossesTerrainWall(&actor, &point, &direction, 60));
    assert(findTerrainWall(&actor, &direction, &point, &normal, 60));
    assert(normal.x < -0.99f && normal.y < 0 && point.x > 20 && point.x < 40);
    assert(probeWallDistance(&actor, &hit, &point, &direction, 60, &travel) == TerrainWall);
    assert(reachesTerrain(&actor.position, &direction, 60, &point));
    assert(probeWallNormal(&actor, &hit, &point, &normal, &direction, 60) == TerrainWall);
    actor.lighting.rotation.y = pi / 2;
    assert(tryWallCling(&actor, 0, 0));
    assert(actor.action == 63 && std::fabs(actor.wall.heading - pi / 2) < 1e-4f);

    reset();
    flatTerrain(80);
    Vec4 start = {0, 120, 0, 1}, delta = {5, 0, 0, 0};
    actor.movement = {1, 2, 3, 0};
    Vec4 initial = actor.position;
    assert(!clipActorStep(&actor, &start, &delta));
    assert(delta.x == 5 && delta.y == -40 && start.y == 120);
    assert(!std::memcmp(&actor.position, &initial, sizeof(initial)));
    assert(actor.movement.x == 1 && actor.movement.y == 2 && actor.movement.z == 3);
}
