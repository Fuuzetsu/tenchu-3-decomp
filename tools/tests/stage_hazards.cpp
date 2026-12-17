#include "block_pool.h"
#include "body_list.h"
#include "screen.h"
#include "stage_hazards.h"
#include <cassert>
#include <cmath>
#include <cstring>

BlockPool resourcePool;
void BlockPool::resize(PoolAddress *, unsigned) { assert(false); }
unsigned gameFlags, stageSignals;
Actor *playerActors[2];
float healthBeforeChange[2], healthAfterChange[2];
static Actor player;
static WallHazard walls[2];
static FixedHazard posts[2];
static HotSpring spring;
static CollisionBody *bodies[16];
static int wallCount, postCount, inactive, released, clears;

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(priority == 9150);
    Task *result;
    if (callback == updateHotSpring) {
        assert(size == sizeof(spring) && !std::strcmp(name, "SPRING"));
        spring = {};
        result = &spring;
    } else {
        assert(!std::strcmp(name, "SINOBI"));
        if (callback == updateWallHazard) {
            assert(size == sizeof(WallHazard) && wallCount < 2);
            result = &walls[wallCount++];
        } else {
            assert(callback == updateFixedHazard && size == sizeof(FixedHazard) && postCount < 2);
            result = &posts[postCount++];
        }
    }
    result->update = callback;
    return result;
}

void destroyTask(Task *) { ++released; }

signed char areaIsActive(const Vec4 *position, int *layer)
{
    assert(!layer && position->x == 7400);
    return !inactive;
}

// Observe the retail argument without accessing actor fields past this allocation.
void clearActorEffect(Actor *actor)
{
    assert((void *)actor == &spring);
    ++clears;
}

static void bathing(int fps)
{
    gameFlags = fps == 50 ? Timing50Hz : 0;
    stageSignals = clears = 0;
    assert(startHotSpring() == &spring);
    player.health = 50;
    player.maxHealth = 100;
    player.stagePosition = {7500, -800, -23000, 1};
    player.stateFlags = 0;
    spring.update(&spring);
    assert(!spring.elapsed);
    player.stateFlags = 2;
    player.stagePosition.y = -830;
    spring.update(&spring);
    assert(!spring.elapsed);
    player.stagePosition.y = -800;
    for (int n = 0; n < fps; ++n)
        spring.update(&spring);
    assert(std::fabs(player.health - 52) < 0.001f && clears == fps);
    assert(healthBeforeChange[0] == player.previousHealth && healthAfterChange[0] == player.health);
    for (int n = fps; n < fps * 60 - 1; ++n)
        spring.update(&spring);
    assert(clears == fps * 60 - 1 && player.health == 100 && !spring.cooldown);
    for (int n = 0; n < fps; ++n)
        spring.update(&spring);
    assert(std::fabs(player.health - 95) < 0.001f && spring.cooldown == fps * 5);
    player.health = 1;
    spring.update(&spring);
    assert(player.health == 1 && spring.elapsed == 20001);
    player.stagePosition.x = 7050;
    for (int n = 0; n < fps * 5 - 1; ++n)
        spring.update(&spring);
    assert(spring.cooldown == 1 && !spring.elapsed);
    player.stagePosition.x = 8000;
    spring.update(&spring);
    assert(player.health == 1 && spring.cooldown == fps * 5);
    player.stateFlags = 0;
    for (int n = 0; n < fps * 5; ++n)
        spring.update(&spring);
    player.stateFlags = 2;
    spring.update(&spring);
    assert(player.health > 1 && spring.elapsed == 1);
    player.health = 0;
    spring.update(&spring);
    assert(!player.health && spring.elapsed == 1);
    stageSignals = EndStage;
    spring.update(&spring);
}

static void hazards()
{
    stageSignals = released = 0;
    actorBodies = bodies;
    actorBodyCapacity = 16;
    startStage3Hazards();
    assert(wallCount == 2 && postCount == 2 && actorBodyCount == 4);
    for (int i = 0; i < 4; ++i) {
        CollisionBody *body = bodies[i];
        assert(body->category == 13010 && body->damage == 2 && body->alternate == releaseHazard);
        assert(body->flags9a == (i < 2) && !body->shape && body->collisionFlags == 1);
    }
    for (auto &wall : walls) {
        assert(wall.count == (wall.alongZ ? 2 : 3));
        for (int i = 0; i < wall.count; ++i) {
            HazardStrip &strip = wall.strips[i];
            player.stagePosition = {strip.minX, strip.minY + 1, strip.minZ + 1, 1};
            wall.update(&wall);
            assert(wall.shape == 0);
            player.stagePosition.x += 1;
            wall.update(&wall);
            assert(wall.shape == 2 && wall.radius == strip.radius && wall.height == strip.top - strip.bottom);
            assert(wall.position.y == strip.bottom);
            assert((wall.alongZ ? wall.position.x : wall.position.z) == strip.fixedAxis);
            assert((wall.alongZ ? wall.position.z : wall.position.x) == strip.start);
            player.stagePosition.x = strip.maxX - 1;
            player.stagePosition.z = strip.maxZ - 1;
            wall.update(&wall);
            float coordinate = wall.alongZ ? player.stagePosition.z : player.stagePosition.x;
            assert((wall.alongZ ? wall.position.z : wall.position.x) ==
                   (coordinate > strip.end ? strip.end : coordinate));
            player.stagePosition.y = strip.maxY;
            wall.update(&wall);
            assert(wall.shape == 0);
        }
    }
    for (auto &post : posts) {
        assert(post.radius == 200 && post.height == -400);
        inactive = 0;
        post.update(&post);
        assert(post.shape == 2);
        inactive = 1;
        post.update(&post);
        assert(post.shape == 0);
    }
    stageSignals = EndStage;
    walls[0].update(&walls[0]);
    walls[1].alternate(&walls[1]);
    posts[0].alternate(&posts[0]);
    posts[1].update(&posts[1]);
    assert(released == 4 && !actorBodyCount);
}

int main()
{
    playerActors[0] = &player;
    bathing(60);
    bathing(50);
    assert(released == 2);
    hazards();
}
