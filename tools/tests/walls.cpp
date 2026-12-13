// Synthetic walls in the same BOH and THIT fixtures as the vertical tests.
#include "actor_walls.h"

static void checkSteps()
{
    for (int side : {1, 2, 4, 8}) {
        reset();
        stepMap(side, 300);
        actor.radius = 5;
        bool onX = side < 4;
        int sign = side == 1 || side == 8 ? 1 : -1;
        float edge = side == 2 ? 20 : side == 8 ? -20 : 0;
        Vec4 start = {0, 150, 0, 1};
        float &axis = onX ? start.x : start.z;
        float &motion = onX ? actor.movement.x : actor.movement.z;
        axis = -55 * sign;
        motion = 70 * sign;
        int contact = onX ? clipStepX(&actor, &start) : clipStepZ(&actor, &start);
        assert(contact == (onX ? WallX : WallZ));
        assert(motion == edge - axis - sign * actor.radius);
        assert((onX ? actor.contactNormal.x : actor.contactNormal.z) == -sign);
        axis = 0;
        start.y = -10;
        assert(!clipStepX(&actor, &start) && !clipStepZ(&actor, &start));
    }
    for (float travel : {29.99f, 30.0f}) {
        reset();
        actor.radius = 1;
        stepMap(1, 300);
        actor.movement.x = travel;
        Vec4 start = {-15, 210, 0, 1};
        int clipped = resolveTerrainWalls(&actor, &start);
        assert(start.y == 150);
        assert(clipped == (travel == 30 ? WallX : 0));
        assert(actor.movement.x == (travel == 30 ? 14 : travel));
    }
    reset();
    flatTerrain(0);
    for (auto &row : grid.heights)
        row[6] = 300;
    actor.radius = 20;
    actor.position = {0, 150, 0, 1};
    assert(pushFromTerrain(&actor, nullptr) == (WallX | OpposingWalls));
    assert(std::fabs(actor.movement.x) < 1e-4f);
    Vec4 start = {0, 210, 0, 1};
    assert(resolveTerrainWalls(&actor, &start) == WallX);
    actor.position.x = 115;
    assert(!pushFromTerrain(&actor, nullptr));
}

static void checkGroundWalls()
{
    placePlatform(0x20000, 50, 0);
    placeWall();
    unsigned flags = 0x40020;
    std::memcpy(&platform.wall.a.w, &flags, 4);
    actor.radius = 25;
    actor.movement.z = 8;
    Vec4 start = {0, 100, -20, 1};
    assert(checkHorizontalMotion(&actor, &start) == (WallX | WallZ));
    assert(actor.combatFlags & 0x1000);
    assert(actor.contactNormal.z == -2 && actor.movement.z == -2);
    assert(start.y == 40 && actor.position.z == -22);

    actor.animation = 60;
    actor.lighting.position.y = 100;
    actor.movement = {};
    actor.lighting.rotation.y = pi;
    start.y = 0;
    assert(checkHorizontalMotion(&actor, &start) == (WallX | WallZ));
    assert(start.y == 40 && std::fabs(actor.movement.z + 4) < 1e-4f);
}

static void checkAirWalls()
{
    placePlatform(0xc8020, 50, 0);
    platform.top.a.x = 50;
    platform.top.c.x = -50;
    platform.top.normal.y = -1;
    actor.stateFlags = 0x200;
    actor.height = -80;
    actor.radius = 25;
    actor.movement.y = -12;
    actor.lighting.worldMin.y = -100;
    Vec4 start = {0, 80, 20, 1};
    int correction = checkHorizontalMotion(&actor, &start);
    // The lower probe also projects onto the ceiling for this short actor.
    assert(correction == (AirContact | HitCeiling | WallX | WallZ));
    assert(actor.contactNormal.y == 2 && actor.movement.y == -3);
    actor.height = -120;
    actor.movement.y = -12;
    start.y = 120;
    assert(checkHorizontalMotion(&actor, &start) == (AirContact | HitCeiling));
    assert(actor.ceilingHeight == 0 && (actor.changeFlags & 3) == 3);
    assert(actor.combatFlags & 0x1000);
    assert(actor.movement.y == -3 && !actor.contactNormal.y);

    placePlatform(0x20000, 50, 0);
    actor.radius = 30;
    actor.height = -100;
    actor.stateFlags = 0x200;
    actor.movement.y = 6;
    start = {0, 40, 20, 1};
    assert(checkHorizontalMotion(&actor, &start) == AirContact);
    // One line hit and one projected contact, counted twice for the normal.
    assert(actor.contactNormal.y == -3 && actor.movement.y == -3);

    placePlatform(0x20000, 50, 0);
    placeWall();
    actor.radius = 25;
    actor.height = -80;
    actor.stateFlags = 0x200;
    actor.movement = {0, 4, 8, 0};
    start = {0, 100, -20, 1};
    assert(checkHorizontalMotion(&actor, &start) == (AirContact | WallX | WallZ));
    assert(actor.contactNormal.z == -4 && actor.movement.z == 2);
}

static void checkWalls()
{
    checkSteps();
    checkGroundWalls();
    checkAirWalls();
}
