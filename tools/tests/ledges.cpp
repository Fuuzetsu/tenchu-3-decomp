// Run the stage triangle and height map tests with synthetic geometry.
#include "enemy.h"
#include "ledge.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "terrain.h"
#include "test_vectors.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

short currentStage;
float heightMapSpacing = 20;
static CollisionWork work;
SpritePacket *spriteBuffer = (SpritePacket *)&work;
static Actor actor;
static ActorType type;
static ActorAction actions[64];
static Vec4 hand;
static struct {
    HeightMap map;
    float heights[13][13];
    unsigned char materials[13][13];
} grid;

void idleActor(Actor *) {}
void syncCollisionWork() {}
void jointPosition(Vec4 *point, ModelLighting *model, int joint)
{
    assert(model == &actor.lighting && joint == 10);
    *point = hand;
}
static HeightMap *mapForPoint(Vec4 *) { return &grid.map; }

static void reset()
{
    collisionGroupCount = 0;
    currentStage = 0;
    actor = {};
    actor.type = &type;
    actor.radius = type.radius = 50;
    actor.surface = 7;
    type.actions = actions;
    type.character = 0;
    actor.flags = 0x40000;
    actor.position = actor.stagePosition = {4, -60, -4, 1};
    actor.viewType = 5;
    hand = {-60, -70, -4, 1};
    grid.map.width = grid.map.depth = 12;
    grid.map.spacing = heightMapSpacing;
    grid.map.origin = {-120, 0, 120, 1};
    grid.map.heightOffset = offsetof(decltype(grid), heights);
    grid.map.materialOffset = offsetof(decltype(grid), materials);
    findHeightMap = mapForPoint;
    std::memset(grid.materials, 13, sizeof(grid.materials));
    for (auto &row : grid.heights)
        for (auto &height : row)
            height = 300;
}

static void stepMap(int side, float drop)
{
    for (int z = 0; z <= 12; ++z) {
        for (int x = 0; x <= 12; ++x) {
            if ((side == 1 && x > 6) || (side == 2 && x <= 6) ||
                (side == 4 && z > 6) || (side == 8 && z <= 6))
                grid.heights[z][x] = 300 - drop;
        }
    }
}

static void checkGrid()
{
    for (int side : {1, 2, 4, 8}) {
        reset();
        LedgeCell cell = {};
        stepMap(side, 200);
        assert(!ledgeCell(&actor.position, &cell, 200));
        stepMap(side, 300);
        assert(ledgeCell(&actor.position, &cell, 200) == side);
        assert(cell.top == 0 && cell.bottom == 300);
        Vec4 reach = {0, 90, 0, 0};
        if (side <= 2) {
            reach.x = side == 1 ? 40 : -40;
            hand.x = side == 1 ? -60 : 80;
        } else {
            reach.z = side == 4 ? -40 : 40;
            hand.x = actor.position.x;
            hand.z = side == 4 ? 60 : -80;
        }
        currentStage = 2;
        assert(!tryGrabLedge(&actor, &reach));
        currentStage = 0;
        assert(tryGrabLedge(&actor, &reach));
        assert(actor.action == 26 && actor.ledge.terrain && actor.ledge.axisAligned);
        assert(actor.ledge.position.y == 0 && actor.ledge.targetHeading == actor.ledge.heading);
        assert(!(actor.flags & 0x40000) && (actor.stateFlags & 4));
        assert(actor.preAction == idleActor && actor.postAction == idleActor);
        assert(actor.surface == 5 && actor.viewType == 0);
        assert(actor.ledge.position.x == (side == 1 ? 0 : side == 2 ? 20 : 4));
        assert(actor.ledge.position.z == (side == 4 ? 0 : side == 8 ? -20 : -4));
    }
}

static struct {
    CollisionGroup group;
    StageTriangle top, wall;
} platform;
static unsigned groupAddress;
static constexpr float pi = 3.1415927f;

static void placePlatform(unsigned flags, float halfWidth, int side)
{
    reset();
    platform = {};
    assert(uintptr_t(&platform) <= UINT32_MAX);
    groupAddress = uintptr_t(&platform);
    collisionGroupCount = 1;
    collisionGroups = &groupAddress;
    platform.group.count = 1;
    platform.group.min = {-150, -150, -150, 1};
    platform.group.max = {150, 150, 150, 1};
    platform.group.sphere = {0, 0, 0, 250};
    auto &face = platform.top;
    face.a = {-halfWidth, 0, 0};
    face.b = {0, 0, 80, 0};
    face.c = {halfWidth, 0, 0, 1};
    face.normal = {0, 1, 0, 0};
    face.sphere = {0, 0, 40, 100};
    std::memcpy(&face.a.w, &flags, 4);
    hand = {0, -70, -60, 1};
    actor.position = {0, -60, -55, 1};
    for (int i = 0; i < side; ++i) {
        for (auto *p : {&face.a, &face.b, &face.c, &face.sphere, &actor.position, &hand}) {
            float x = p->x;
            p->x = p->z;
            p->z = -x;
        }
    }
    actor.stagePosition = actor.position;
    actor.viewHeading = actor.lighting.rotation.y = wrapAngle(pi + (pi / 2) * side);
}

static void checkFaces()
{
    for (int side = 0; side < 4; ++side) {
        placePlatform(0x20300, 50, side);
        Vec4 reach = {0, 90, 0, 0};
        if (side & 1)
            reach.x = side == 1 ? 120 : -120;
        else
            reach.z = side == 0 ? 120 : -120;
        assert(tryGrabLedge(&actor, &reach));
        auto &grab = actor.ledge;
        assert(!grab.terrain && !grab.smallFace && !grab.axisAligned);
        assert(std::fabs(wrapAngle(grab.heading - actor.viewHeading)) < 1e-5f);
        assert(!grab.position.y && std::fabs(grab.position.z) < 1e-3f && std::fabs(grab.position.x) < 1e-3f);
        assert(actor.surface == 3);
        actor.lighting.rotation.y = wrapAngle(grab.heading - 0.08f);
        turnAlongLedge(&actor);
        assert(std::fabs(wrapAngle(grab.targetHeading - grab.heading) - 0.02764012f) < 1e-5f);
        turnAlongLedge(&actor);
        assert(std::fabs(wrapAngle(grab.targetHeading - grab.heading)) < 1e-5f);
    }
    Vec4 reach = {0, 90, 120, 0};
    placePlatform(0x20000, 12.5f, 0);
    type.character = 95;
    assert(tryGrabLedge(&actor, &reach) && actor.ledge.smallFace && actor.ledge.position.y == -60);
    placePlatform(0x20000, 50, 0);
    actor.viewHeading = 0;
    assert(!tryGrabLedge(&actor, &reach));
    placePlatform(0x40000, 50, 0);
    assert(!tryGrabLedge(&actor, &reach) && actor.surface == 7);

    // The line overshoots the far side, but the normal hits the top.
    placePlatform(0x20500, 50, 0);
    actor.position.z = 10;
    Vec4 longReach = {0, 90, 150, 0};
    CollisionResult contact = {};
    StageHit list[16];
    int count;
    assert(collectStageHitsStrict(&actor, &longReach, &contact, 0x860000, 0, list, 16, &count));
    assert(!contact.count && count == 1 && list[0].point.z == 10);
    assert(tryGrabLedge(&actor, &longReach) && actor.surface == 5 && actor.ledge.position.z == 0);

    // A blocked triangle restores the actor's query position.
    placePlatform(0x20000, 50, 0);
    currentStage = 2;
    for (auto &row : grid.heights)
        for (auto &height : row)
            height = 100;
    assert(!tryGrabLedge(&actor, &reach));
    assert(actor.position.y == -60 && actor.position.z == -55 && !actor.action);

    placePlatform(0x20102, 50, 0);
    platform.group.count = 2;
    auto &wall = platform.wall;
    wall.a = {-60, 0, 0, 0};
    wall.b = {60, 0, 0, 0};
    wall.c = {0, 100, 0, 1};
    wall.normal = {0, 0, 1, 0};
    wall.sphere = {0, 50, 0, 100};
    unsigned wallFlags = 0x40000;
    std::memcpy(&wall.a.w, &wallFlags, 4);
    assert(tryGrabLedge(&actor, &reach));
    assert(actor.action == 26 && !actor.ledge.terrain && !actor.ledge.wall && actor.surface == 1);
    assert(actor.ledge.position.z == 0 && actor.ledge.position.y == 0);
}

int main()
{
    checkGrid();
    checkFaces();
}
