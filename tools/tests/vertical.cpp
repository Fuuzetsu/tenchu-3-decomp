// Exercise the vertical dispatcher with actual triangle and terrain queries.
#include "actor_terrain.h"

StageActors stageActors;

static void flatTerrain(float y)
{
    for (auto &row : grid.heights)
        for (auto &cell : row)
            cell = y;
    std::memset(grid.materials, 0x8d, sizeof(grid.materials));
}

static void checkGround()
{
    for (unsigned rate : {0u, unsigned(Timing50Hz)}) {
        for (int speed : {9, 10}) {
            for (int step : {-30, 30}) {
                setupFall();
                gameFlags = rate;
                flatTerrain(step);
                actor.action = 3;
                actor.movement.x = speed;
                checkVerticalMotion(&actor);
                float limit = rate ? 12.96f : 10.8f;
                assert(actor.action == 3 && actor.landingPosition.y == step);
                assert(actor.lighting.position.y == (speed == 10 ? step : step < 0 ? -limit : limit));
                assert(actor.surface == 5 && actor.viewType == 0);
            }
        }
    }
    for (int step : {-20, 20, 300}) {
        placePlatform(0x4203a0, 50, 0);
        actor.stagePosition = actor.lighting.position = {0, 5, 25, 1};
        actor.movement.x = 10;
        flatTerrain(step);
        checkVerticalMotion(&actor);
        assert(actor.groundContact.count && actor.groundContact.point.y == 0);
        assert((actor.combatFlags & 0x101000) == 0x101000);
        assert(bool(actor.flags & 0x20000000) == (step == 300));
        assert(actor.lighting.position.y == (step < 0 ? step : 0));
        assert(actor.surface == (step < 0 ? 5 : 3));
        // An in-range map writes the point even when the triangle sets the height.
        assert(actor.landingPosition.y == (step == 300 ? 0 : step));
    }
    setupFall();
    actor.action = 3;
    actor.health = 1;
    actor.stateFlags = 0x8000000;
    checkVerticalMotion(&actor);
    assert(actor.action == 3);
    actor.stateFlags = 0;
    checkVerticalMotion(&actor);
    assert(actor.action == 28 && actor.updateAction == playerFallAction);
    actor.action = 3;
    actor.health = 0;
    pairActors(&actor, &target);
    checkVerticalMotion(&actor);
    assert(!actor.partner && !target.partner && (actor.stateFlags & 0x200) && actor.action == 3);

    setupFall();
    type.category = 3400;
    actor.previousPosition.y = 290;
    actor.stagePosition.y = actor.lighting.position.y = 305;
    actor.movement.y = 15;
    checkVerticalMotion(&actor);
    assert(actor.hoverGround == 300 && actor.lighting.position.y == 290);
    type.category = 0;
}

static void checkLandingContacts()
{
    setupFall();
    actor.updateAction(&actor);
    actor.movement.y = 10;
    checkVerticalMotion(&actor);
    assert(!(actor.flags & ActorLanded) && actor.movement.y == 10);
    actor.flags |= 0x40000;
    actor.stagePosition.y = actor.lighting.position.y = 290;
    actor.previousPosition.y = 280;
    checkVerticalMotion(&actor);
    assert(actor.landingPosition.y == 300 && actor.lighting.position.y == 300);
    assert((actor.flags & ActorLanded) && !actor.movement.y && actor.stagePosition.y == 300);
    actor.updateAction(&actor);
    assert(actor.phase == 2 && actor.events == longFallEvents);

    for (int step : {-5, 5, 300}) {
        placePlatform(0x20300, 50, 0);
        actor.position = actor.previousPosition = {0, -20, 25, 1};
        actor.stagePosition = actor.lighting.position = {0, -5, 25, 1};
        actor.groundContact.face.flags = 0x400000;
        actor.movement.y = 15;
        actor.stateFlags = 0x200;
        flatTerrain(step);
        checkVerticalMotion(&actor);
        assert((actor.flags & ActorLanded) && actor.movement.y == 0);
        assert(actor.landingPosition.y == (step == 5 ? 5 : 0));
        assert(actor.surface == (step == 5 ? 5 : 3));
        assert(bool(actor.flags & 0x20000000) == (step != 5));
    }

    for (int lateral : {0, 1}) {
        setupFall();
        flatTerrain(0);
        grid.heights[6][6] = 100;
        actor.lighting.position = actor.stagePosition = {4, 110, -4, 1};
        actor.previousPosition = actor.stagePosition;
        actor.previousPosition.x -= lateral;
        actor.movement.y = 5;
        assert(checkActorLanding(&actor));
        assert(bool(actor.flags & ActorLanded) == !lateral);
        assert(!actor.movement.y && (actor.flags & 0x10000000) && actor.carryX && actor.carryZ);
        assert(actor.lighting.position.y == (lateral ? 110 : 60));
    }
}

static void checkCeilings()
{
    for (unsigned mask : {0x40000u, 0xc0000u, 0x1c0000u}) {
        placePlatform(mask, 50, 0);
        platform.top.a.x = 50;
        platform.top.c.x = -50;
        platform.top.normal.y = -1;
        actor.stagePosition = {0, 50, 20, 1};
        actor.action = 62;
        actor.flags = 0x100000;
        actor.changeFlags = 1;
        actor.stateFlags = 0x200;
        actor.buttons = LeftTrigger;
        activeSkills[0] = 0;
        assert(!tryCeilingCling(&actor));
        activeSkills[0] = ClingToCeiling;
        stageActors.alertLevel = 8;
        assert(!tryCeilingCling(&actor));
        stageActors.alertLevel = 0;
        if (mask == 0xc0000) {
            checkVerticalMotion(&actor);
            assert(actor.action == 22 && actor.landingPosition.y == 0);
            assert(actor.preAction == idleActor && actor.postAction == idleActor);
        } else {
            assert(!tryCeilingCling(&actor) && actor.action == 62);
        }
    }

    setupFall();
    actor.action = 3;
    actor.stateFlags = 0x220;
    assert(!handleCeilingHit(&actor));
    actor.flags |= 0x100000;
    assert(!handleCeilingHit(&actor));
    actor.changeFlags = 1;
    actor.ceilingHeight = -160;
    flatTerrain(10);
    checkVerticalMotion(&actor);
    assert(actor.action == 28 && actor.animation == 63 && actor.cameraMode == 12);
    assert(actor.previousPosition.y == 30 && actor.lighting.position.y == 10);
    assert(actor.stagePosition.y == 10 && !(actor.flags & 0x100000));
}

static void checkClimbing()
{
    for (int height : {-20, -1, 10}) {
        setupFall();
        actor.stateFlags = 0x204;
        actor.animation = 60;
        foot = {10, 0, 20, 1};
        flatTerrain(height);
        checkVerticalMotion(&actor);
        assert(actor.lighting.position.y == (height < -2 ? -2 : height == -1 ? -1 : 0));
        assert(actor.surface == (height < 0 ? 5 : 7));
    }
    placePlatform(0x4202a0, 50, 0);
    actor.stateFlags = 0x204;
    actor.animation = 60;
    actor.lighting.position.y = 0;
    root = {0, -50, 10, 1};
    foot = {0, 15, 20, 1};
    checkVerticalMotion(&actor);
    assert(actor.lighting.position.y == -2 && actor.surface == 2);
    assert(actor.groundContact.count == 1 && (actor.combatFlags & 0x101000) == 0x101000);
}

static void checkVertical()
{
    checkGround();
    checkLandingContacts();
    checkCeilings();
    checkClimbing();
}

static void checkFloorProbes()
{
    reset();
    Vec4 saved = actor.position;
    float height = 0;
    for (int drop : {199, 200, 201}) {
        flatTerrain(actor.stagePosition.y + drop);
        assert(findStealthFloor(&actor, &height) == (drop <= 200));
        assert(height == actor.stagePosition.y + drop);
        assert(!std::memcmp(&actor.position, &saved, sizeof(saved)));
    }
    flatTerrain(0);
    root = {0, -50, 10, 1};
    actor.movement.y = 2;
    assert(clearActorFloor(&actor, -65));
    assert(actor.movement.y == -13 && actor.position.y == -50);
    assert(clearActorFloor(&actor, 35));
    assert(actor.movement.y == -13);

    placePlatform(0x20000, 50, 0);
    flatTerrain(300);
    actor.position = actor.stagePosition = {0, -40, 20, 1};
    saved = actor.position;
    assert(findStealthFloor(&actor, &height) && height == 0);
    assert(!std::memcmp(&actor.position, &saved, sizeof(saved)));
    Vec4 point = {0, 35, 25, 1};
    assert(eventFloorHeight(&actor, &point) == 0);
    assert(!std::memcmp(&actor.position, &saved, sizeof(saved)));
    flatTerrain(-100);
    assert(eventFloorHeight(&actor, &point) == -100);
    assert(!std::memcmp(&actor.position, &saved, sizeof(saved)));
    root = actor.position;
    actor.movement.y = 0;
    flatTerrain(300);
    assert(clearActorFloor(&actor, 80));
    assert(actor.movement.y < 0);
}
