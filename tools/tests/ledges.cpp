// Run the stage triangle and height map tests with synthetic geometry.
#include "actor_animation.h"
#include "actor_events.h"
#include "item_use.h"
#include "enemy.h"
#include "ledge.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "terrain.h"
#include "test_vectors.h"
#include "test_view.h"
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
static ActorAction actions[96];
static Vec4 hand, root, foot;
static Actor target, competitor;
static struct {
    HeightMap map;
    float heights[13][13];
    unsigned char materials[13][13];
} grid;

void idleActor(Actor *) {}
void syncCollisionWork() {}
void jointPosition(Vec4 *point, ModelLighting *model, int joint)
{
    if (joint == 25) {
        assert(model == &actor.lighting);
        *point = foot;
        return;
    }
    if (joint == 1) {
        if (model == &actor.lighting)
            *point = root;
        else if (model == &target.lighting)
            *point = target.position;
        else {
            assert(model == &competitor.lighting);
            *point = competitor.position;
        }
        return;
    }
    assert(model == &actor.lighting && (joint == 10 || joint == 11));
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

static void placeWall()
{
    platform.group.count = 2;
    auto &wall = platform.wall;
    wall.a = {-60, 0, 0, 0};
    wall.b = {60, 0, 0, 0};
    wall.c = {0, 100, 0, 1};
    wall.normal = {0, 0, 1, 0};
    wall.sphere = {0, 50, 0, 100};
    unsigned wallFlags = 0x40000;
    std::memcpy(&wall.a.w, &wallFlags, 4);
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
    placeWall();
    assert(tryGrabLedge(&actor, &reach));
    assert(actor.action == 26 && !actor.ledge.terrain && !actor.ledge.wall && actor.surface == 1);
    assert(actor.ledge.position.z == 0 && actor.ledge.position.y == 0);
}

AnimationChange actorAnimationChanges[128];
static ActorAnimation animations[256];
static ActionBlend blends[100];
static int sound, eventFrame, falling;
int onlineSessionActive() { return 0; }
int isSessionHost() { return 0; }
int blendModelAnimation(ModelLighting *model, int, unsigned, int frames)
{
    assert(model == &actor.lighting);
    model->lastFrame = 100;
    return frames;
}
void playActorSound(unsigned short value, CollisionBody *body)
{
    assert(body == &actor);
    sound = value;
}
int playFrameEvents(Actor *owner, ActorFrameEvent *events)
{
    assert(owner == &actor);
    eventFrame = events->frame;
    return 0;
}

static void checkMovingGrip()
{
    for (int stage : {0, 5}) {
        for (int small : {0, 1}) {
            for (int animation : {58, 59}) {
                placePlatform(0x20000, 50, 0);
                currentStage = stage;
                actor.ledge.smallFace = small;
                actor.animation = animation;
                actor.lighting.position = {0, 42, -20, 1};
                actor.movement.x = animation == 58 ? -0.85f : 0.85f;
                int rc = moveAlongLedge(&actor, &actor.stagePosition);
                assert(!rc);
                bool grabbed = stage == 5 && !small;
                assert(actor.ledge.atEnd == !grabbed && actor.ledge.terrain == !grabbed);
                assert(actor.lighting.position.y == (grabbed ? 0 : 42));
                assert(maintainLedgeGrip(&actor) == grabbed);
                if (!grabbed)
                    assert(actor.action == 27);
            }
        }
    }
    for (int animation : {58, 59}) {
        placePlatform(0x20002, 50, 0);
        placeWall();
        actor.radius = 10;
        actor.lighting.position = {0, 0, -20, 1};
        actor.animation = animation;
        actor.ledge.targetHeading = 0;
        actor.movement.x = animation == 58 ? -1 : 1;
        assert(moveAlongLedge(&actor, &actor.stagePosition) == 0);
        assert(std::fabs(std::fabs(actor.ledge.targetHeading) - pi) < 1e-5f);
    }
    placePlatform(0x30000, 50, 0);
    actor.lighting.position = {0, 0, -20, 1};
    actor.animation = 58;
    actor.movement.x = -1;
    assert(moveAlongLedge(&actor, &actor.stagePosition) == 3);
    assert(!actor.movement.x && !actor.movement.z && actor.contactNormal.x > 0.99f);
    reset();
    actor.lighting.position = {0, 100, 0, 1};
    assert(maintainLedgeGrip(&actor) && actor.stagePosition.y == 300);
    actor.lighting.position.y = 101;
    assert(!maintainLedgeGrip(&actor) && actor.stagePosition.y == 301);
}

static void fallAction(Actor *owner)
{
    assert(owner == &actor && actor.action == 27);
    ++falling;
    actor.phase = 1;
}

static void startHang()
{
    placePlatform(0x20000, 50, 0);
    actions[26] = hangLedgeAction;
    actions[27] = dropLedgeAction;
    actions[28] = fallAction;
    type.behaviors = actions;
    actor.animations = animations;
    actor.actionBlends = blends;
    actor.stagePosition.y = 60;
    actor.height = -60;
    actor.health = 0;
    checkAirborneGrab(&actor);
    assert(!actor.action);
    actor.health = 1;
    checkAirborneGrab(&actor);
    assert(actor.action == 26 && actor.updateAction == hangLedgeAction);
    actor.updateAction(&actor);
    assert(actor.phase == 2 && actor.animation == 62 && actor.cameraMode == 18);
    assert(sound == 14 && actor.ledge.releaseDelay == 21 && !actor.ledge.canRelease);
    for (int i = 0; i < 9; ++i)
        hangLedgeAction(&actor);
    assert(actor.phase == 4 && actor.ledge.aligned && eventFrame == 1);
    actor.flags |= AnimationEnded;
    hangLedgeAction(&actor);
    assert(actor.phase == 5 && actor.animation == 57 && !actor.ledge.canRelease);
}

static void checkActions()
{
    startHang();
    actor.buttons = Down;
    while (actor.ledge.releaseDelay > 0)
        hangLedgeAction(&actor);
    assert(!actor.ledge.canRelease && actor.action == 26);
    hangLedgeAction(&actor);
    assert(actor.ledge.canRelease && actor.action == 26);
    hangLedgeAction(&actor);
    assert(actor.action == 27 && actor.updateAction == dropLedgeAction);
    float height = actor.lighting.position.y;
    actor.updateAction(&actor);
    assert(actor.lighting.position.y == height + 180 && falling == 1);
    for (int i = 0; i < 4; ++i)
        dropLedgeAction(&actor);
    assert((actor.flags & 0x80) && actor.ledge.dropTime == 4);
    dropLedgeAction(&actor);
    assert(!(actor.flags & 0x80) && actor.ledge.dropPhase == 1 && falling == 6);

    for (int side : {0, 1}) {
        startHang();
        actor.buttons = side ? Right : Left;
        hangLedgeAction(&actor);
        assert(actor.phase == 7 && actor.cameraMode == 19 + side);
        hangLedgeAction(&actor);
        assert(actor.phase == 8 && actor.animation == 58 + side);
        actor.movement = {};
        actor.lighting.frame = 23;
        sound = 0;
        hangLedgeAction(&actor);
        assert(actor.phase == 9 && sound == 14);
        assert(std::fabs(actor.movement.x - (side ? 0.85f : -0.85f)) < 1e-5f);
        actor.buttons = 0;
        hangLedgeAction(&actor);
        assert(actor.phase == 2 && actor.ledge.canRelease && actor.cameraMode == 18);
    }
    for (int early : {0, 1}) {
        startHang();
        collisionGroupCount = 0;
        actor.ledge.canRelease = 1;
        actor.ledge.terrain = 1;
        actor.buttons = Up;
        actor.lighting.worldMin.y = -120;
        hangLedgeAction(&actor);
        assert(actor.phase == 10);
        hangLedgeAction(&actor);
        assert(actor.phase == 11 && actor.animation == 60);
        actor.movement = {};
        actor.lighting.motionFrame = 50;
        hangLedgeAction(&actor);
        assert(actor.phase == 12 && eventFrame == 52);
        assert(std::fabs(actor.movement.z - 0.4f) < 1e-5f);
        actor.lighting.motionFrame = 92;
        if (early)
            actor.buttons = LeftTrigger;
        else
            actor.flags |= AnimationEnded;
        hangLedgeAction(&actor);
        assert(actor.action == (early ? 16 : 3));
        assert(actor.animation == (early ? 135 : 12));
        assert(!(actor.flags & AnchorsSet) && !(actor.stateFlags & 0x204));
    }
}

#include "falling.cpp"
#include "vertical.cpp"
#include "walls.cpp"
#include "actor_movement.cpp"
#include "wall_cling.cpp"
#include "wall_actions.cpp"

int main()
{
    initView();
    checkGrid();
    checkFaces();
    checkMovingGrip();
    checkActions();
    checkFalling();
    checkVertical();
    checkFloorProbes();
    checkWalls();
    checkMovement();
    checkWallCling();
    checkWallActions();
}
