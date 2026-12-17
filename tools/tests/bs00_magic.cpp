#include "actor_movement.h"
#include "camera_control.h"
#include "ice_effect.h"
#include "magic_spark.h"

// Keep the actual task order, body registration, movement and traces
// from the projectile fixture. Record effects at their call boundary.
short currentStage;
static int chosenPoint, turns, iceCount, shattered, rocks, shakes, circles, strikes, sparks;
static IceEffect ice[5];
static Vec4 markers[8], rockPoints[16];

int randomInt() { return chosenPoint; }
void turnTowardTarget(Actor *actor) { assert(actor == &owner); ++turns; }
void startMagicWarp(ModelLighting *model) { assert(model == &owner.lighting); ++warpEffects; }
Task *createMagicSpark(ModelLighting *model)
{
    assert(model == &owner.lighting);
    ++sparks;
    return nullptr;
}
IceEffect *createIceEffect(const Vec4 *origin, const Vec4 *direction)
{
    assert(iceCount < 5 && origin->y == -100);
    assert(!direction->x && !direction->y && !direction->z && !direction->w);
    ice[iceCount].source = origin;
    return &ice[iceCount++];
}
void shatterIce(IceEffect *effect)
{
    assert(effect >= ice && effect < ice + iceCount);
    ++shattered;
}
MagicCircle *createMagicCircle(const Vec4 *point)
{
    assert(circles < 8 && !strikes);
    markers[circles++] = *point;
    return nullptr;
}
Task *createCutSpark(const Vec4 *point)
{
    assert(circles == 8 && strikes < 8);
    const Vec4 &marker = markers[strikes++];
    assert(point->x == marker.x && point->y == marker.y && point->z == marker.z);
    return nullptr;
}
Task *createRock(Vec4 *point)
{
    assert(rocks < 16);
    rockPoints[rocks++] = *point;
    return nullptr;
}
void shakeCamera(int slot, int index, int kind, const Vec4 *position)
{
    assert(slot == -1 && index == 1 && kind == 0);
    assert(shakes < rocks && rockPoints[shakes].z == position->z);
    ++shakes;
}

static void resetCaster(bool pal)
{
    assert(taskCount == 2 && !actorBodyCount);
    static ActionBlend blends[80];
    owner = {};
    owner.type = &type;
    owner.playerIndex = 2;
    owner.actionBlends = blends;
    owner.enemyTarget = &target;
    owner.lighting.position = owner.stagePosition = owner.position = {0, -100, 0, 1};
    target.position = {0, -100, -1000, 1};
    stageSignals = impact = contacts = sounds = warpEffects = 0;
    turns = iceCount = shattered = rocks = shakes = circles = strikes = sparks = 0;
    ground = 0;
    gameFlags = pal ? Timing50Hz : 0;
}

static void checkWarps()
{
    for (int stage : {8, 9}) {
        for (int start : {0, 1, 2, 3}) {
            resetCaster(false);
            currentStage = stage;
            chosenPoint = start + 8;
            owner.lighting.position = owner.stagePosition = owner.position = {1500, -1000, -2080, 1};
            bs00Warp(&owner);
            assert(warpEffects == 1 && owner.animation == 125 && owner.warp.point == start);
            owner.flags |= AnimationEnded;
            bs00Warp(&owner);
            int x = stage == 8 ? 1500 : start == 0 ? 1033 : start == 1 ? 920 : 1199;
            assert(owner.animation == 126 && owner.position.x == x);
            assert(owner.lighting.position.x == x && owner.stagePosition.x == x);
            owner.flags |= AnimationEnded;
            bs00Warp(&owner);
            assert(owner.action == 3 && !(owner.combatFlags & 0x10040));
        }
    }
    resetCaster(false);
    chosenPoint = 4;
    owner.position = {920, -1016, -1331, 1};
    bs00Warp(&owner);
    owner.flags |= AnimationEnded;
    bs00Warp(&owner);
    assert(owner.position.x == 2077);
}

static void checkFan(bool pal)
{
    resetCaster(pal);
    bs00IceFan(&owner);
    owner.lighting.frame = 6;
    bs00IceFan(&owner);
    assert(sounds == 1);
    owner.flags |= AnimationEnded;
    bs00IceFan(&owner);
    for (int i = 1; i < (pal ? 12 : 15); ++i) {
        assert(owner.animation == 117);
        bs00IceFan(&owner);
    }
    assert(owner.animation == 118 && turns == (pal ? 12 : 15));
    owner.flags |= AnimationEnded;
    bs00IceFan(&owner);
    for (int i = 0; i < 30; ++i) {
        owner.lighting.frame = i;
        bs00IceFan(&owner);
        assert(iceCount == (i < 25 ? i / 5 + 1 : 5));
    }
    assert(actorBodyCount == 5);
    for (int i = 0; i < 5; ++i) {
        auto *shot = (AttackPulse *)actorBodies[i];
        float angle = (i - 2) * 0.3926991f;
        assert(shot->ice == &ice[i] && shot->ice->source == &shot->position);
        assert(absoluteValue(shot->direction.x + sine(angle)) < 0.00001f);
        assert(absoluteValue(shot->direction.z + cosine(angle)) < 0.00001f);
        assert(shot->damage == 30 && shot->radius == 10);
    }
    owner.flags |= AnimationEnded;
    bs00IceFan(&owner);
    assert(owner.action == 3);
    runTasks(0);
    assert(contacts == 5 && ice[2].source->z == (pal ? -18 : -15));
    stageSignals = EndStage;
    runTasks(0);
    assert(shattered == 5 && taskCount == 7 && !actorBodyCount);
    runTasks(0); // The scheduler unlinks inactive shots on the next pass.

    for (int path : {0, 1, 2, 3}) {
        resetCaster(pal);
        castBs00Spell(&owner, IceShot, 0);
        auto *shot = (AttackPulse *)actorBodies[0];
        shot->hit = path == 1;
        impact = path == 2;
        if (path == 3)
            ground = -100;
        for (int i = 0; i < 140 && taskCount > 2; ++i)
            runTasks(0);
        assert(!actorBodyCount && taskCount == 2);
        assert(shattered == (path ? 2 : 1));
        if (!path)
            assert(contacts == (pal ? 112 : 134));
    }
}

static void checkRocks(bool pal)
{
    resetCaster(pal);
    bs00Rocks(&owner);
    owner.flags |= AnimationEnded;
    bs00Rocks(&owner);
    assert(owner.animation == 121 && !actorBodyCount);
    for (int tick = 1; tick <= 240; ++tick) {
        runTasks(0);
        if (tick < 12)
            assert(!rocks);
        if (tick == 12) {
            auto *rock = (AttackPulse *)actorBodies[0];
            assert(rocks == 1 && !shakes && rock->damage == 20 && rock->height == -200);
        }
        if (tick == 13)
            assert(shakes == 1 && actorBodies[0]->height == -194);
        if (tick == (pal ? 26 : 32) + 12)
            assert(actorBodyCount == 2);
        if (tick < (pal ? 75 : 90))
            bs00Rocks(&owner);
    }
    assert(owner.animation == 122 && taskCount == 2 && !actorBodyCount);
    // The last 50 Hz rock spawns at distance 2004 before the range check.
    assert(rocks == (pal ? 14 : 16) && shakes == rocks);
    for (int i = 0; i < rocks; ++i)
        assert(rockPoints[i].z == -(11 + 12 * i) * (pal ? 12 : 10));
    owner.flags |= AnimationEnded;
    bs00Rocks(&owner);
    assert(owner.action == 3);
}

static void checkThunder(bool pal)
{
    resetCaster(pal);
    bs00Thunder(&owner);
    assert(owner.flags & ActorInEvent);
    owner.flags |= AnimationEnded;
    bs00Thunder(&owner);
    assert(!(owner.flags & ActorInEvent) && owner.animation == 124 && sparks == 1);
    assert(actorBodyCount == 1 && actorBodies[0]->damage == 15 && actorBodies[0]->radius == 100);
    int interval = pal ? 6 : 8;
    for (int tick = 1; tick <= 16 * interval; ++tick) {
        runTasks(0);
        assert(circles == (tick <= 8 * interval ? (tick - 1) / interval + 1 : 8));
        assert(strikes == (tick <= 8 * interval ? 0 : tick / interval - 8));
        if (tick <= 8 * interval)
            assert(actorBodyCount == (tick < (pal ? 8 : 10)));
    }
    assert(strikes == 8 && markers[0].z == -500 && markers[2].x == -500);
    for (int tick = 0; tick < (pal ? 11 : 13); ++tick)
        runTasks(0);
    assert(taskCount == 2 && !actorBodyCount);
    owner.flags |= AnimationEnded;
    bs00Thunder(&owner);
    assert(owner.action == 3);
}

static void bs00Spells()
{
    casting = true;
    checkWarps();
    for (bool pal : {false, true}) {
        checkFan(pal);
        checkRocks(pal);
        checkThunder(pal);
    }
    casting = false;
}
