#include "bs16_actions.h"
#include "poison_effect.h"
#include "actor_movement.h"
#include "camera_control.h"
#include "ice_effect.h"
#include "magic_spark.h"

// Keep the actual task order, body registration, movement and traces
// from the projectile fixture. Record effects at their call boundary.
short currentStage;
static int quakeShakes;
static int chosenPoint, turns, iceCount, shattered, rocks, shakes, circles, strikes, sparks;
static IceEffect ice[5];
static Vec4 markers[8], rockPoints[18];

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
    assert(rocks < 18);
    rockPoints[rocks++] = *point;
    return nullptr;
}
void shakeCamera(int slot, int index, int kind, const Vec4 *position)
{
    assert(slot == -1 && kind == 0);
    if (index == 2) {
        assert(position == &owner.position);
        ++quakeShakes;
        return;
    }
    assert(index == 1 && shakes < rocks);
    // Equal-priority tasks are inserted at the front of their group.
    int i = quakeShakes ? shakes / 3 * 3 + (2 - shakes % 3) : shakes;
    assert(rockPoints[i].z == position->z);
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
    quakeShakes = 0;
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

static ActorFrameEvent *selectedEvents;
static PoisonCloud poison;
static int cloudDuration, stopped, poisonShots;
static int waves;
int playFrameEvents(Actor *actor, ActorFrameEvent *events)
{
    assert(actor == &owner);
    selectedEvents = events;
    return 0;
}
Task *createCutWave(const Vec4 *position)
{
    assert(position == &owner.position);
    ++waves;
    return nullptr;
}
Task *createPoison(ModelLighting *model, int duration)
{
    assert(model == &owner.lighting);
    cloudDuration = duration;
    return &poison;
}
void stopPoison(PoisonCloud *cloud)
{
    assert(cloud == &poison);
    ++stopped;
}

static void checkQuake(bool pal)
{
    for (bool split : {false, true}) {
        resetCaster(pal);
        if (split)
            gameFlags |= SplitScreen;
        waves = quakeShakes = 0;
        bs16Quake(&owner);
        assert(owner.animation == 121);
        for (int frame : {2, 28, 47}) {
            owner.lighting.frame = frame;
            bs16Quake(&owner);
        }
        assert(sounds == 3);
        owner.flags |= AnimationEnded;
        bs16Quake(&owner);
        assert(owner.animation == 122 && !actorBodyCount);
        owner.flags |= AnimationEnded;
        bs16Quake(&owner);
        assert(owner.animation == 123 && waves == 1 && quakeShakes == 1);
        assert(taskCount == (split ? 3 : 6) && actorBodyCount == 1);
        assert(actorBodies[0]->damage == 25 && actorBodies[0]->radius == 200);
        assert(actorBodies[0]->position.z == -1);
        int duration = pal ? 66 : 80;
        for (int tick = 1; tick <= 130; ++tick) {
            runTasks(0);
            if (tick < duration)
                bs16Quake(&owner);
            if (tick == 12 && !split) {
                assert(rocks == 3 && !shakes);
                // Each emitter has turned away from its initial heading.
                assert(absoluteValue(rockPoints[2].x) > 20);
                float sumX = 0, sumZ = 0;
                for (int i = 0; i < 3; ++i) {
                    sumX += rockPoints[i].x;
                    sumZ += rockPoints[i].z;
                }
                assert(absoluteValue(sumX) < 0.001f && absoluteValue(sumZ) < 0.001f);
            }
            if (split)
                assert(actorBodyCount == (tick < (pal ? 25 : 30)));
        }
        assert(rocks == (split ? 0 : pal ? 15 : 18) && shakes == rocks);
        assert(taskCount == 2 && !actorBodyCount && owner.animation == 124);
        owner.flags |= AnimationEnded;
        bs16Quake(&owner);
        assert(owner.action == 3);
    }
}

static void checkPoison(bool pal)
{
    resetCaster(pal);
    int duration = pal ? 50 : 60;
    stopped = cloudDuration = poisonShots = 0;
    bs17Poison(&owner);
    assert(owner.animation == 119 && (owner.flags & GuardActive));
    owner.flags |= AnimationEnded;
    for (int tick = 0; tick < duration; ++tick) {
        bs17Poison(&owner);
        assert(!(owner.flags & GuardActive) && cloudDuration == duration);
        if (!(tick % 16)) {
            auto *body = (AttackPulse *)taskHead->next;
            assert(body->update == updatePoisonPulse && body->damage == 10 && body->damageFlags == 0x800100);
            assert(body->radius == 10 && body->distance == 0);
            ++poisonShots;
        }
        runTasks(0);
        if (tick == 0)
            assert(actorBodies[0]->radius == 14 && actorBodies[0]->position.z == (pal ? -12 : -10));
    }
    assert(turns == duration && poisonShots == 4 && stopped == 1 && !owner.enemyEffects[3]);
    assert(owner.animation == 121);
    owner.flags |= AnimationEnded;
    bs17Poison(&owner);
    for (int tick = 0; tick < 30; ++tick)
        runTasks(0);
    assert(taskCount == 2 && !actorBodyCount && owner.action == 3);
}

static void checkRushes(bool pal)
{
    ActorFrameEvent events[16], *lists[16];
    for (int i = 0; i < 16; ++i)
        lists[i] = &events[i];
    type.eventLists = lists;
    resetCaster(pal);
    bs16GuardRush(&owner);
    assert(owner.flags & GuardActive);
    owner.flags |= AnimationEnded;
    bs16GuardRush(&owner);
    assert(!(owner.flags & GuardActive) && owner.animation == 120);
    for (int frame = 13; frame <= 25; ++frame) {
        float before = owner.slideSpeed;
        owner.lighting.frame = frame;
        bs16GuardRush(&owner);
        assert(selectedEvents == lists[7]);
        assert(owner.slideSpeed == (frame >= 14 && frame <= 24 ? before * 0.95f : before));
    }
    owner.flags |= AnimationEnded;
    bs16GuardRush(&owner);
    assert(owner.action == 3);

    resetCaster(pal);
    bs17Rush(&owner);
    assert(owner.animation == 122 && selectedEvents == lists[15]);
    owner.flags |= AnimationEnded;
    int duration = pal ? 100 : 120;
    for (int tick = 0; tick < duration; ++tick) {
        owner.lighting.frame = tick;
        bs17Rush(&owner);
        assert(selectedEvents == lists[11]);
        assert(owner.animation == (tick + 1 == duration ? 124 : 123));
    }
    assert(turns == duration && sounds == 1);
    assert(absoluteValue(owner.movement.z + duration * 6.8f) < 0.01f);
    owner.flags |= AnimationEnded;
    bs17Rush(&owner);
    assert(owner.action == 3);
    type.eventLists = nullptr;
}

static void bs00Spells()
{
    casting = true;
    checkWarps();
    for (bool pal : {false, true}) {
        checkFan(pal);
        checkRocks(pal);
        checkThunder(pal);
        checkQuake(pal);
        checkPoison(pal);
        checkRushes(pal);
    }
    casting = false;
}
