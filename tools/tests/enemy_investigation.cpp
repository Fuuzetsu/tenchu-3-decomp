#include "actor_events.h"
#include "enemy_behavior.h"
#include "item_manager.h"
#include "item_use.h"
#include "results.h"
#include "screen.h"
#include "terrain.h"
#include "test_vectors.h"

Actor *playerActors[2];
unsigned gameFlags, missionFlags, renderFrame, heldButtons[2];
StageActors stageActors;
MissionStats missionStats[2];
Stock itemDefaults[66];
static ItemManager items;
ItemManager *itemManager = &items;

static Actor guard, player;
static ActorType type;
static ActorAction actions[105];
static ActorAnimation animations[224];
static int samples[4], consumed, sound, voice, channels[2], clip, item, started;
static int target, light, object, searches, visible, facing;
static int traced, hits, layer, zone;
static Vec4 probe, drop, floorProbe, zoneProbe;

int randomInt()
{
    assert(consumed < 4);
    return samples[consumed++];
}

int randomBelow(int limit)
{
    int n = randomInt();
    assert(n >= 0 && n < limit);
    return n;
}

void playActorAnimation(Actor *actor, int animation, int)
{
    clip = actor->animation = animation;
    actor->flags &= ~AnimationEnded;
}

void playModelChannel(ModelLighting *, int index, int sequence, int)
{
    assert(index == 0 || index == 1);
    channels[index] = sequence;
}

void playActorVoice(Actor *, int value) { voice = value; }
void playActorSound(unsigned short value, CollisionBody *) { sound = value; }
int startItemAction(Actor *, int code) { item = code; return started; }
int checkEnemyTarget(Actor *) { return target; }
int checkEnemyLight(Actor *) { return light; }
int findNearbyObject(Vec4 *, Actor *) { ++searches; return object; }
int canSeeObject(Actor *, CollisionBody *) { return visible; }
int facingObject(Actor *, CollisionBody *, float limit)
{
    assert(limit == 1.5707964f);
    return facing;
}

int traceBody(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    assert(mask == 0x20000 && !flags);
    probe = body->position;
    drop = *delta;
    hit->count = hits;
    hit->point.y = -100;
    return traced;
}

float terrainHeight(const Vec4 *position)
{
    floorProbe = *position;
    return -400;
}

int enemyAreaLayer(const Vec4 *position, int current)
{
    assert(current == guard.areaLayer);
    zoneProbe = *position;
    return layer;
}

int inFallZone(const Vec4 *position, int current)
{
    assert(current == layer && position->y == zoneProbe.y);
    return zone;
}

static void reset(unsigned timing = 0)
{
    guard = {};
    player = {};
    type = {};
    type.actions = actions;
    type.sightRange = 500;
    guard.type = player.type = &type;
    guard.animations = animations;
    guard.category = 1000;
    guard.enemyTarget = playerActors[0] = &player;
    guard.health = guard.maxHealth = player.health = player.maxHealth = 100;
    player.position.z = -500;
    guard.targetDistance = 500;
    guard.bag.selected = -1;
    gameFlags = timing;
    stageActors = {};
    missionStats[0] = {};
    items.time = items.usesThisFrame = missionFlags = heldButtons[0] = 0;
    renderFrame = 1;
    consumed = sound = voice = clip = item = searches = 0;
    samples[0] = samples[1] = samples[2] = samples[3] = 0;
    traced = hits = layer = zone = target = light = object = 0;
    started = visible = facing = 1;
    resetFallenActors();
}

static void notice()
{
    reset();
    Actor bodies[5] = {};
    ActorType other = {};
    other.character = 67;
    other.sightRange = 500;
    for (int i = 0; i < 5; ++i) {
        bodies[i].type = &type;
        bodies[i].actorIndex = i + 1;
        assert(!registerFallenActor(&bodies[i]));
    }
    bodies[0].type = &other;
    bodies[1].actorIndex = 33;
    bodies[2].position.y = -100;
    bodies[3].position.z = -500;
    Vec4 out = {};
    bodies[4].position.x = 350;
    assert(findNearbyFallen(&out, &guard) && out.x == 350);
    assert(guard.noticedFallen == ((1u << 1) | (1u << 5)));
    assert(!findNearbyFallen(&out, &guard));
    bodies[2].position.y = -99;
    visible = 0;
    assert(!findNearbyFallen(&out, &guard));
    visible = 1;
    facing = 0;
    assert(!findNearbyFallen(&out, &guard));
    facing = 1;
    bodies[3].position.z = -98;
    assert(findNearbyFallen(&out, &guard) && out.z == -98);
    assert(findNearbyFallen(&out, &guard) && out.y == -99);
    guard.type = &other;
    guard.noticedFallen = 0;
    renderFrame = 64;
    assert(!checkPatrolInterrupts(&guard));
    assert(guard.combatFlags == FoundFallen && guard.routeTarget.x == 0);
    assert(guard.noticedFallen == 58);
    renderFrame = 32;
    object = 1;
    assert(!checkPatrolInterrupts(&guard));
    assert((guard.combatFlags & FoundObject) && searches == 1);
    guard.combatFlags = 0;
    target = light = items.time = 1;
    assert(checkPatrolInterrupts(&guard) && guard.combatFlags == FollowingTarget);
    guard.combatFlags = target = 0;
    assert(checkPatrolInterrupts(&guard) && !guard.combatFlags);
    light = 0;
    guard.lighting.modelId = 41;
    assert(!checkPatrolInterrupts(&guard) && searches == 2);
    guard.lighting.modelId = 42;
    assert(checkPatrolInterrupts(&guard) && guard.combatFlags & ReactingToItem);
}

static void investigate(unsigned timing)
{
    const int wait = timing ? 75 : 90;
    const int recovery = timing ? 25 : 30;
    reset(timing);
    guard.routeTarget.z = -40;
    guard.routeTarget.y = -800;
    guard.combatFlags = FoundObject;
    assert(investigateObject(&guard) == Up && !searches);
    guard.routeTarget.z = -39;
    assert(!investigateObject(&guard));
    assert(guard.combatFlags == RecoverMovement && guard.recoveryFrames == recovery);
    guard.combatFlags = FoundObject;
    guard.routeTarget.z = -400;
    guard.actorIndex = 15;
    assert(!investigateObject(&guard) && searches == 1);
    assert(guard.combatFlags == RecoverMovement);
    guard.combatFlags = FoundObject | 0x100000;
    guard.blockedFrames = timing ? 50 : 60;
    assert(!investigateObject(&guard) && (guard.combatFlags & FoundObject));
    assert(!investigateObject(&guard) && !(guard.combatFlags & FoundObject));
    assert(searches == 1);
    guard.combatFlags = FoundFallen;
    guard.routeTarget.z = -200;
    assert(!investigateFallen(&guard) && guard.behaviorPhase == 1);
    assert(investigateFallen(&guard) == (BlackButton | Up));
    guard.routeTarget.z = -199;
    assert(!investigateFallen(&guard) && guard.behaviorPhase == 2);
    assert(investigateFallen(&guard) == LeftThumb && guard.alertState == 2);
    assert(guard.combatFlags == RecoverMovement);
    guard.routeTarget.z = -30;
    guard.combatFlags = ReturnToPoint | FoundFallen;
    assert(returnToRoutePoint(&guard) == 0x8000000);
    assert(returnToRoutePoint(&guard) == LeftThumb);
    assert(guard.combatFlags == (ReturnToPoint | RecoverMovement));
    guard.combatFlags = ReturnToPoint | FoundObject | TargetVisible;
    stageActors.alertLevel = 8;
    assert(returnToRoutePoint(&guard) == LeftThumb && guard.alertState == 8);
    assert(guard.combatFlags == (ReturnToPoint | TargetVisible));
    player.position.z = -50;
    guard.combatFlags = FollowingTarget;
    assert(!followEnemyTarget(&guard) && guard.behaviorPhase == 1);
    assert(!followEnemyTarget(&guard) && guard.blockedFrames == wait);
    for (int i = 0; i < wait; ++i)
        assert(!followEnemyTarget(&guard) && guard.behaviorPhase == 3);
    assert(followEnemyTarget(&guard) == LeftThumb && guard.alertState == 8);
    assert(guard.combatFlags == RecoverMovement && !guard.behaviorPhase);

    guard.combatFlags = ReactingToLight | PlayerContact | FoundFallen;
    assert(reactToLight(&guard) == LeftThumb && guard.alertRange == 500);
    assert(guard.combatFlags == ReactingToLight && guard.alertState == 8);
    guard.combatFlags = ReactingToItem;
    items.time = 1;
    assert(!reactToItemEffect(&guard) && clip == 221 && guard.behaviorPhase == 1);
    guard.flags |= AnimationEnded;
    assert(!reactToItemEffect(&guard) && clip == 221);
    items.time = 0;
    assert(!reactToItemEffect(&guard) && clip == 222 && guard.behaviorPhase == 2);
    guard.flags |= AnimationEnded;
    assert(!reactToItemEffect(&guard) && clip == 12 && guard.recoveryFrames == recovery);
    assert(guard.combatFlags == RecoverMovement);
}

static void ground()
{
    reset();
    guard.position.x = 12;
    guard.position.y = 30;
    guard.position.z = 10;
    guard.areaLayer = 2;
    layer = 5;
    traced = 1;
    assert(floorHeightAhead(&guard, 120) == -400);
    assert(probe.x == 12 && probe.y == -300 && probe.z == -110);
    assert(drop.x == 0 && drop.y == 1150 && drop.z == 0);
    assert(floorProbe.y == -300 && floorProbe.z == -110);
    traced = 0;
    hits = 1;
    assert(floorHeightAhead(&guard, 120) == -400);
    traced = 1;
    zone = 2;
    assert(fallZoneAhead(&guard, 120) == 1);
    assert(zoneProbe.x == 12 && zoneProbe.y == -100 && zoneProbe.z == -110);
    guard.combatFlags = FoundFallen;
    guard.behaviorPhase = 1;
    guard.flags = MovementBlocked;
    guard.blockedFrames = 90;
    guard.routeTarget.z = -390;
    assert(investigateFallen(&guard) == (BlackButton | Up));
    assert(investigateFallen(&guard) == (BlackButton | ButtonA | Up));
    traced = 0;
    assert(!investigateFallen(&guard) && guard.combatFlags == RecoverMovement);
}

static void health(unsigned timing)
{
    reset(timing);
    guard.maxHealth = 80;
    guard.health = 24;
    guard.bag.size = 2;
    guard.bag.slots[0].item = 3;
    guard.bag.slots[0].count = 5;
    guard.bag.slots[1].item = 5;
    guard.bag.slots[1].count = 3;
    assert(!tryLowHealthRetreat(&guard) && !consumed);
    guard.targetDistance = 499;
    tryEnemyItemAtRange(&guard);
    assert(!item);
    guard.targetDistance = 500;
    tryEnemyItemAtRange(&guard);
    assert(item == 10003 && guard.bag.slots[0].count == 4 && items.usesThisFrame == 1);
    guard.health = 25;
    started = 0;
    tryEnemyItemAtRange(&guard);
    assert(item == 10005 && guard.bag.slots[1].count == 2 && items.usesThisFrame == 1);
    guard.health = 24;
    guard.bag.slots[0].count = 0;
    item = 0;
    tryEnemyItemAtRange(&guard);
    assert(!item);
    guard.bag.slots[0].count = 3;
    items.usesThisFrame = 6;
    tryEnemyItemAtRange(&guard);
    assert(!item && guard.bag.slots[0].count == 3);

    // At 100, 0.3f rounds the product slightly above 30.
    guard.maxHealth = 100;
    guard.health = 30;
    player.health = 40;
    samples[0] = 19;
    assert(!tryLowHealthRetreat(&guard) && consumed == 1 && !guard.retreatState);
    player.health = 41;
    samples[1] = 19;
    samples[2] = 1;
    assert(!tryLowHealthRetreat(&guard) && guard.retreatState == 1 && sound == 3749);
    for (int i = 1; i < (timing ? 500 : 600); ++i)
        assert(tryLowHealthRetreat(&guard) == Up && guard.retreatFrame == i);
    assert(!tryLowHealthRetreat(&guard) && guard.retreatState == -1);
    guard.retreatState = 0;
    guard.health = 29;
    samples[3] = 20;
    missionFlags = 2;
    assert(!tryLowHealthRetreat(&guard) && consumed == 3);
    missionFlags = 0;
    assert(!tryLowHealthRetreat(&guard) && guard.retreatState == -1);
}

static void alert()
{
    reset();
    guard.combatFlags = TargetVisible;
    for (int i = 1; i <= 18; ++i) {
        guard.combatFlags &= ~1u;
        setEnemyAlert(&guard, 8);
        assert(missionStats[0].timesSpotted == i);
        assert((guard.combatFlags & 1) == (i % 10 == 1 || i % 10 == 4 || i % 10 == 8));
        assert(!selectSpottingReaction(&guard));
    }
    missionFlags = 2;
    setEnemyAlert(&guard, 8);
    missionFlags = 0;
    guard.category = 999;
    setEnemyAlert(&guard, 8);
    assert(missionStats[0].timesSpotted == 18);
    guard.combatFlags &= ~1u;
    animations[223].offset = 25;
    assert(!selectSpottingReaction(&guard));
    animations[223].offset = 0;
    assert(selectSpottingReaction(&guard));
    guard.combatFlags = 0;
    assert(playStanceAnimation(&guard, 8, 9) == 2);
    assert(clip == 9 && channels[0] == 0 && channels[1] == 2);
    guard.combatFlags = AlertStance;
    assert(playStanceAnimation(&guard, 8, 9) == 1);
    assert(clip == 8 && channels[0] == 1 && channels[1] == 2);
    assert(canEngageTarget(&guard));
    player.action = 42;
    assert(!canEngageTarget(&guard));
    player.action = 0;
    player.stateFlags = 0x8000;
    assert(!canEngageTarget(&guard));
    player.stateFlags = 0;
    guard.combatFlags = 0x100000;
    assert(!canEngageTarget(&guard) && guard.alertState == 2);
    guard.combatFlags |= TargetVisible;
    guard.targetDistance = 300;
    assert(canEngageTarget(&guard));
    guard.enemyFlags = 8;
    guard.homeRadiusSquared = 250000;
    assert(!holdEnemyPosition(&guard));
    guard.homeRadiusSquared = 249999;
    assert(holdEnemyPosition(&guard));
}

static void tactics(unsigned timing)
{
    reset(timing);
    RangeTactics tactics = {{1, {98}}, {3, {1, 0, 98}}, {2, {0, 80}}};
    samples[0] = 1;
    samples[1] = 79;
    samples[2] = 97;
    samples[3] = 98;
    guard.targetDistance = 199;
    assert(selectRangeTactic(&guard, &tactics, 200, 400) == 2);
    guard.targetDistance = 200;
    assert(selectRangeTactic(&guard, &tactics, 200, 400) == 1);
    guard.targetDistance = 400;
    assert(selectRangeTactic(&guard, &tactics, 200, 400) == -1 && consumed == 2);
    guard.combatFlags = PlayerContact;
    assert(selectRangeTactic(&guard, &tactics, 200, 400) == 0);
    assert(selectRangeTactic(&guard, &tactics, 200, 400) == -1);
    startEnemyTactic(&guard, 2, 61);
    assert(guard.behaviorInput == Down && guard.behaviorPhase == 30);
    assert(guard.behaviorTimer == (timing ? 50 : 61));
    startEnemyTactic(&guard, 5, 60);
    assert(!guard.behaviorInput && guard.queuedInput == 0x20000);

    reset(timing);
    guard.combatFlags = TargetVisible;
    player.cameraMode = 37;
    player.rotation.y = 3.1415927f;
    heldButtons[0] = ButtonY;
    samples[0] = 8;
    samples[1] = 1;
    assert(!respondToTargetAim(&guard, 500, 20, 7) && !consumed);
    assert(!respondToTargetAim(&guard, 501, 20, 7) && consumed == 2);
    assert(guard.behaviorInput == (BlackButton | Left) && guard.behaviorPhase == 30);
    assert(guard.behaviorTimer == (timing ? 90 : 108) && !guard.queuedInput);
    guard.behaviorPhase = 0;
    guard.targetDistance = 169;
    samples[2] = 80;
    samples[3] = 60;
    assert(respondToTargetAim(&guard, 500, 20, 1) == ButtonX);
    assert(guard.behaviorPhase == 35 && guard.behaviorTimer == (timing ? 50 : 60));
    guard.behaviorPhase = 0;
    player.rotation.y = 0;
    assert(!respondToTargetAim(&guard, 500, 20, 1) && guard.behaviorPhase == 40);
    guard.combatFlags = 0x100;
    guard.lostTargetFrames = 20;
    assert(!respondToTargetAim(&guard, 500, 20, 0));
    ++guard.lostTargetFrames;
    assert(respondToTargetAim(&guard, 500, 20, 0) == -1 && voice == 2);
    assert(guard.behaviorPhase == 50 && !guard.combatFlags && guard.alertState == 2);
}

int main()
{
    notice();
    ground();
    investigate(0);
    investigate(Timing50Hz);
    health(0);
    health(Timing50Hz);
    alert();
    tactics(0);
    tactics(Timing50Hz);
}
