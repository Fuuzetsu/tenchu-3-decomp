#include "actor_movement.h"

// This fixture takes the single, paired, ceiling and careful-step paths.
int followWall(Actor *) { assert(false); return 0; }

static void checkCarry()
{
    for (unsigned rate : {0u, unsigned(Timing50Hz)}) {
        for (int sign : {-1, 1}) {
            setupFall();
            gameFlags = rate;
            float limit = rate ? 6 : 5;
            actor.flags |= 0x10000000;
            actor.carryX = sign * 9;
            actor.carryZ = -sign * 9;
            actor.movement.x = -sign;
            actor.movement.z = sign;
            applyMovementCarry(&actor);
            assert(actor.movement.x == sign * limit && actor.movement.z == -sign * limit);
            assert(actor.carryX == sign * (9 - limit) && actor.carryZ == -sign * (9 - limit));
            actor.movement.x = -sign;
            actor.movement.z = sign;
            applyMovementCarry(&actor);
            assert(!actor.carryX && !actor.carryZ && !(actor.flags & 0x10000000));

            actor.flags |= 0x10000000;
            actor.carryX = sign * 12;
            actor.movement.x = sign;
            applyMovementCarry(&actor);
            assert(actor.movement.x == actor.carryX && actor.carryX == sign * 12);

            setupFall();
            flatTerrain(0);
            gameFlags = rate;
            actor.flags = 0x10000000;
            actor.carryX = sign * 12;
            actor.carryZ = -sign * 12;
            moveOnTerrain(&actor);
            assert(actor.movement.x == sign * limit && actor.carryX == sign * (12 - limit));
            assert(actor.stagePosition.z == -sign * limit && actor.carryZ == -sign * (12 - limit));
            assert(actor.stagePosition.x == actor.lighting.position.x);
            assert(actor.stagePosition.w == 1 && actor.lighting.position.w == 1);
            assert(actor.stateFlags & 1);
            setupFall();
            gameFlags = rate;
            actor.attachment->id = 5;
            actor.movement = {float(sign * 10), 5, -10, 0};
            moveSingleActor(&actor);
            assert(actor.stagePosition.x == sign * (rate ? 9.6f : 8.0f));
            assert(actor.lighting.position.y == (rate ? 6 : 5));
            assert(actor.stagePosition.z == (rate ? -9.6f : -8.0f));
        }
    }
}

static void checkFooting()
{
    setupFall();
    actor.action = 12;
    actor.movement.x = 2;
    actor.movement.z = -2;
    moveSingleActor(&actor);
    assert(!actor.stagePosition.x && !actor.stagePosition.z && (actor.flags & MovementBlocked));
    flatTerrain(0);
    actor.movement.x = 2;
    moveSingleActor(&actor);
    assert(actor.stagePosition.x == 2 && !(actor.flags & MovementBlocked));
    Vec4 sample = {0, -120, 0, 1};
    assert(!unsafeFooting(&sample));
    sample.y = -121;
    assert(unsafeFooting(&sample));
    sample.y = 0;
    grid.heights[6][6] = 100;
    assert(unsafeFooting(&sample));
    sample.y = 60;
    assert(!unsafeFooting(&sample));

    placePlatform(0xc0000, 100, 0);
    platform.top.a.x = 100;
    platform.top.c.x = -100;
    platform.top.normal.y = -1;
    actor.previousPosition = {0, 90, 10, 1};
    actor.lighting.position.y = 90;
    actor.height = -100;
    actor.radius = 12;
    actor.movement = {4, 0, -4, 0};
    assert(moveOnCeiling(&actor) == WallZ);
    assert(actor.movement.x == 4 && !actor.movement.z && actor.lighting.position.y == 0);
}

static void startPair()
{
    setupFall();
    target = {};
    actor.action = 38;
    target.action = 39;
    actor.stagePosition = actor.lighting.position = actor.previousPosition = {0, 210, -16, 1};
    target.stagePosition = target.lighting.position = target.previousPosition = {0, 210, 16, 1};
    actor.lighting.worldMin.x = target.lighting.worldMin.z = -8;
    actor.lighting.worldMax.x = target.lighting.worldMax.z = 8;
    actor.radius = 37;
    target.radius = 39;
    actor.cameraMode = target.cameraMode = 3;
    pairActors(&actor, &target);
}

static void checkPairMotion()
{
    startPair();
    target.action = 40;
    assert(!movePairedActor(&actor) && !actor.partner && !target.partner);
    startPair();
    target.lighting.position.y += 61;
    assert(!movePairedActor(&actor) && !actor.partner && !target.partner);

    startPair();
    target.lighting.position.y += 60;
    actor.flags |= 0x10000000;
    actor.movement = {4, 2, 6, 0};
    assert(movePairedActor(&actor));
    assert(actor.partner == &target && target.partner == &actor);
    assert(actor.stagePosition.x == 4 && actor.stagePosition.y == 212 && actor.stagePosition.z == -10);
    assert(!target.stagePosition.x && target.stagePosition.z == 16);
    assert(actor.radius == 8 && target.radius == 39 && !(actor.flags & 0x10000000));

    startPair();
    stepMap(1, 300);
    actor.position = {-30, 150, 0, 1};
    Vec4 point, delta = {60, 0, 0, 0};
    assert(clipPairPath(&actor, &point, &delta) && point.x == -10);
    assert(movePairedActor(&actor));
    assert(actor.stagePosition.x == -3 && target.lighting.position.x == -3 && actor.partner);

    startPair();
    flatTerrain(0);
    for (auto &row : grid.heights)
        row[6] = 300;
    assert(movePairedActor(&actor));
    assert(!actor.partner && !target.partner && !actor.cameraMode && !target.cameraMode);
    assert(!target.stagePosition.x && target.stagePosition.z == 16);
    assert(actor.radius == 8 && target.radius == 39);
}

static void checkMovement()
{
    checkCarry();
    checkFooting();
    checkPairMotion();
}
