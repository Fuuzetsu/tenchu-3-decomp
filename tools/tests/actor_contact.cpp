#include "actor_contact.h"
#include "body_list.h"
#include "effect_surface.h"
#include "enemy.h"
#include "item_use.h"
#include "model_motion.h"
#include "results.h"
#include "screen.h"
#include "test_view.h"
#include <cmath>
#include <initializer_list>

StageActors stageActors;
unsigned gameFlags;
short currentStage;
Actor *playerActors[2];
MissionStats missionStats[2];

static Actor player, peer, first, second, third;
static ActorType types[5];
static ActorAnimation animations[240];
static ActionBlend blends[80];
static ActorAction actions[105], behaviors[10];
static CollisionBody *list[8];
static float floorSlope;
static int sight, blocked, roll, online, healthCalls;
static constexpr float pi = 3.14159265f;

void standByAction(Actor *) {}
static void active(Actor *) {}
struct Draw { int range, value; };
static Draw draws[32];
static int drawIndex, drawCount;
static void scriptDraws(std::initializer_list<Draw> values)
{
    assert(drawIndex == drawCount && values.size() <= 32);
    drawIndex = drawCount = 0;
    for (auto value : values)
        draws[drawCount++] = value;
}
int randomBelow(int range)
{
    if (drawIndex < drawCount) {
        Draw draw = draws[drawIndex++];
        assert(range == draw.range && draw.value >= 0 && draw.value < range);
        return draw.value;
    }
    assert(range == 100 || range == 42 || range == 8 || range == 3);
    return roll % range;
}
int onlineSessionActive() { return online; }
int actorSightBlocked(Actor *, Actor *, int mode) { sight = mode; return blocked; }
int traceEffectGround(float *height, float, float, float, Vec4 *normal)
{
    *height = 0;
    *normal = {0, floorSlope, 0, 0};
    return 1;
}
static int healthUpdates;
void queueHealthDisplay(int, Actor *, int extended, unsigned)
{
    if (extended)
        ++healthCalls;
    else
        ++healthUpdates;
}
int actorMotionPosition(Vec4 *out, int bank, ModelLighting *model, int clip, int frame)
{
    if (clip == 9 || clip == 10) {
        assert(model == &player.lighting && bank == 4 && frame == 7);
        *out = {0, 0, clip == 9 ? -1.0f : 1.0f, 1};
        return 1;
    }
    assert((model == &player.lighting || model == &first.lighting) && bank == 3 && clip == 7 && !frame);
    *out = {1, 0, 2, 1};
    return 1;
}

static void reset()
{
    stageActors = {};
    gameFlags = currentStage = stageEventIndex = 0;
    floorSlope = 1;
    sight = blocked = roll = online = healthCalls = healthUpdates = 0;
    resetFallenActors();
    actions[74] = bladeClashAction;
    actions[76] = actions[77] = actions[100] = actions[101] = behaviors[6] = active;
    int i = 0;
    for (auto *actor : {&player, &peer, &first, &second, &third}) {
        *actor = {};
        actor->type = &types[i];
        *actor->type = {};
        actor->type->actions = actions;
        actor->type->behaviors = behaviors;
        actor->type->grabReach = 30;
        actor->animations = animations;
        actor->actionBlends = blends;
        actor->category = i < 2 ? i + 1 : 1000;
        actor->health = 100;
        actor->playerIndex = i;
        actor->height = -100;
        actor->radius = 20;
        actor->position = {0, 0, i ? -40.0f : 0, 1};
        actor->lighting.rotation.y = i ? pi : 0;
        actor->stagePosition = actor->position;
        ++i;
    }
    player.animations = animations;
    playerActors[0] = &player;
    playerActors[1] = &peer;
    registerPlayer(&player, 0);
    registerPlayer(&peer, 1);
    actorBodies = list;
    actorBodyCapacity = 8;
    actorBodyCount = 3;
    list[0] = &first;
    list[1] = &second;
    list[2] = &third;
}

static void contacts()
{
    reset();
    assert(contactPriority(&first) == 0 && contactPriority(&player) == 1);
    first.type->contactClass = 2;
    assert(contactPriority(&first) == 2);
    player.type->contactClass = 2;
    assert(contactPriority(&player) == 3);
    player.movement = {5, 0, 0, 1};
    first.position = {5, 0, -20, 1};
    actorBodyCount = 1;
    resolvePlayerContacts(&player);
    assert((first.combatFlags & 0x1000000) && player.position.x == 5);
    assert(std::fabs(player.movement.x - 2) < 0.0001f && std::fabs(player.movement.z - 1) < 0.0001f);
    first.combatFlags = 0;
    gameFlags = SplitScreen;
    peer.position = {5, 0, -10, 1};
    player.stateFlags = 4;
    player.movement.x = 5;
    resolvePlayerContacts(&player);
    assert((player.combatFlags & 0x1000000) && !first.combatFlags);
    assert(!player.movement.x && !player.movement.z);
    player.combatFlags |= 64;
    resolvePlayerContacts(&player);
    assert(player.combatFlags == 64);

    reset();
    player.stateFlags = 0x200000;
    first.stagePosition = first.position = {0, 0, 0, 1};
    second.position = {0, 0, 10, 1};
    second.rotation.y = pi;
    resolveActorContacts(&first);
    assert((first.combatFlags & 0x6000000) == 0x6000000);
    second.rotation.y = 1;
    resolveActorContacts(&first);
    assert((first.combatFlags & 0x6000000) == 0x2000000);

    reset();
    first.position.z = -60;
    player.movement.x = 10;
    resistContact(&player, &first);
    assert(player.movement.x == 4 && !player.movement.z);
    first.position.z = -20;
    player.flags = AnchorsSet | 64;
    player.previousPosition = player.position;
    player.forwardOffset = 10;
    player.movement = {};
    yieldToContact(&player, &first);
    assert(std::fabs(player.movement.z - 1) < 0.0001f);
    player.movement = {};
    resistContact(&player, &first);
    assert(std::fabs(player.movement.z + 5) < 0.0001f);
}

static void lockOn()
{
    reset();
    player.buttons = RightTrigger;
    first.position.z = -500;
    second.position = {100, 0, 0, 1};
    third.position.z = 10;
    updatePlayerLockOn(&player);
    assert(!player.lockTarget);
    stageActors.alertLevel = 8;
    updatePlayerLockOn(&player);
    assert(player.lockTarget == &first && player.lockPhase == 1);
    first.position.z = -900;
    updatePlayerLockOn(&player);
    assert(player.lockTarget == &first);
    first.position.z = -901;
    updatePlayerLockOn(&player);
    assert(!player.lockTarget && !player.lockPhase);
    first.position.z = -600;
    updatePlayerLockOn(&player);
    assert(player.lockTarget == &second);
    assert(turnToLockTarget(&player, 0.25f) == 1 && player.lighting.rotation.y == -0.25f);
    gameFlags = Timing50Hz;
    assert(turnToLockTarget(&player, 0.25f) == 1 && player.lighting.rotation.y == -0.55f);
    assert(turnToLockTarget(&player, 2) == 2);
    Vec4 origin = {100, 0, 100, 1};
    float heading = 1;
    assert(aimAtLockTarget(&player, 0.1f, &heading, &origin) == 1);
    assert(std::fabs(heading) < 0.0001f);
    assert(aimAtLockTarget(&player, 0.1f, &heading, &origin) == 2);
    player.buttons = 0;
    heading = 1;
    assert(!aimAtLockTarget(&player, 0.1f, &heading, &origin) && heading == 1);
    updatePlayerLockOn(&player);
    assert(!player.lockTarget);
    player.buttons = RightTrigger;
    second.health = 0;
    updatePlayerLockOn(&player);
    assert(player.lockTarget == &third);
    for (int stage = 10; stage <= 15; ++stage) {
        player.lockPhase = 0;
        currentStage = stage;
        updatePlayerLockOn(&player);
        assert(player.lockTarget == &peer);
    }
    animations[1].offset = 7;
    animations[1].bank = 3;
    player.lighting.rotation.y = 0;
    float x, z;
    oppositeMotionOffset(&player, 1, &x, &z);
    assert(std::fabs(x + 2) < 0.0001f && std::fabs(z + 4) < 0.0001f);
}

static void clash()
{
    reset();
    player.flags = first.flags = AttackActive;
    player.damageFlags = first.damageFlags = 0x100000;
    first.lighting.renderFlags = 0x300000;
    first.position.y = 4;
    assert(!checkBladeClash(&player));
    first.position.y = 3;
    roll = 51;
    assert(!checkBladeClash(&player) && !first.damageFlags);
    first.damageFlags = 0x100000;
    roll = 50;
    blocked = 1;
    assert(!checkBladeClash(&player) && sight == 6);
    blocked = 0;
    assert(checkBladeClash(&player));
    assert(player.action == 74 && first.action == 74 && !(player.flags & AttackActive));
    assert(player.clash.opponent == &first && first.clash.opponent == &player);
    assert(first.shotSubject == &first && player.shotSubject == &first);
    assert(first.shotTarget == &player && player.shotTarget == &player);
    assert((first.flags & ActorInEvent) && (first.combatFlags & 64));
    assert(!(first.lighting.renderFlags & 0x300000));
}

static void grab()
{
    reset();
    actorBodyCount = 1;
    setDamageGrace(&first, 15);
    first.effectPhase = 1;
    resetGrabGrace(&first, 3);
    assert(first.damageGrace == 15 && first.grabGrace == 3 && !first.effectPhase);
    assert(cannotGrab(&first) && !tryGrabActor(&player));
    resetGrabGrace(&first, 0);
    assert(!cannotGrab(&first));
    for (int model : {13, 14, 18, 19, 27, 41, 43, 47, 48, 49, 50, 55, 56, 58, 66}) {
        first.lighting.modelId = model;
        assert(!tryGrabActor(&player));
    }
    first.lighting.modelId = 0;
    first.position.z = -71;
    assert(!tryGrabActor(&player));
    first.position.z = -70;
    first.position.y = 20;
    player.type->appearance = 5;
    assert(tryGrabActor(&player));
    assert(sight == 5 && player.action == 76 && first.action == 77);
    assert(first.sharedAnimations == animations && first.grabPartner == &player);
    assert(player.grabPartner == &first && first.lastAttacker == &player && !healthCalls);
    assert(first.updateAction == active && first.behaviorId == 6 && player.behaviorId == 6);

    for (int chance : {69, 70}) {
        reset();
        player.whiteButtonLatched = 1;
        player.animation = 70;
        roll = chance;
        assert(grabCanBeReversed(&player) && tryGrabActor(&player) && sight == 1);
        assert(player.action == (roll < 70 ? 76 : 77));
        assert(player.whiteButtonLatched == (roll < 70));
        assert(player.grabPartner == &first && !second.action);
    }
    reset();
    WorldItem item = {};
    player.action = 90;
    player.actionItemCode = 10003;
    player.phase = 1;
    assert(grabCanBeReversed(&player) == 1);
    player.interactionItem = &item;
    assert(!grabCanBeReversed(&player));
    item.flags = 0x10000;
    assert(grabCanBeReversed(&player) == 0x10000);
    roll = 99;
    first.lighting.modelId = 21;
    assert(tryGrabActor(&player) && player.action == 76);

    reset();
    stageActors.alertLevel = 8;
    player.stickSpeed = 1;
    assert(!tryRunningGrab(&player, 0));
    player.stickSpeed = 2;
    player.stickHeading = 0.36f;
    assert(!tryRunningGrab(&player, 0));
    player.stickHeading = 0.34906587f;
    assert(tryRunningGrab(&player, 0));
    reset();
    assert(!tryRunningGrab(&player, 1));
    online = 1;
    gameFlags = SplitScreen;
    assert(tryRunningGrab(&player, 1));
    assert(peer.action == 77 && healthCalls == 1);
}

static void drag()
{
    reset();
    first.position.z = -10;
    second.position.z = -60;
    third.position.z = -30;
    for (auto *actor : {&first, &second, &third}) {
        actor->stateFlags = 0x8000;
        actor->phaseFrame = 100;
        actor->action = 45;
        assert(registerFallenActor(actor) == 0);
    }
    third.lighting.renderFlags = 0x800;
    floorSlope = 0.98f;
    assert(!tryDragBody(&player, 0));
    floorSlope = 0.99f;
    blocked = 1;
    assert(!tryDragBody(&player, 0));
    blocked = 0;
    assert(tryDragBody(&player, 0));
    assert(player.action == 100 && player.grabPartner == &second);
    assert(second.action == 101 && second.previousAction == 45 && second.grabPartner == &player);
    assert(second.sharedAnimations == animations && second.lastAttacker == &player);
    assert(player.shotSubject == &second && third.shotSubject == &second);
    assert(!second.shotSubject && third.shotTarget == &player && third.action == 45);
}

#include "attack_target.cpp"
#include "paired_actions.cpp"
#include "grab_actions.cpp"
#include "knockdown.cpp"
#include "hit_actions.cpp"
#include "bs02_pairs.cpp"
#include "bs03_pairs.cpp"
#include "tesshu_charge.cpp"
#include "combo.cpp"
#include "wrath_action.cpp"
#include "skill_actions.cpp"
#include "stealth_step.cpp"
#include "stealth_attacks.cpp"
#include "hit_launch.cpp"
#include "defeat.cpp"
#include "knockback.cpp"
#include "wall_impact.cpp"
#include "status_hits.cpp"
#include "guard.cpp"
#include "special_contact.cpp"
#include "hand_trap.cpp"
#include "damage_reaction.cpp"
#include "damage_dispatch.cpp"

int main()
{
    initView();
    stageFallZone = contactFallZone;
    contacts();
    attackTargets();
    nearestActors();
    tesshuCharge();
    combos();
    wrathActions();
    ayameDashes();
    skillActions();
    stealthSteps();
    stealthAttacksTest();
    stealthDrops();
    stealthVictims();
    lockOn();
    clash();
    grab();
    drag();
    dragActions();
    clashActions();
    grabActions();
    bossGrabs();
    bs11Grabs();
    duelGrabs();
    sharedGrabs();
    bs21Captures();
    bs22Throws();
    bs00Throw();
    slidingBossGrabs();
    bs01Pairs();
    bs02Pairs();
    bs03Pairs();
    bs04Pairs();
    bs05Pairs();
    em04Pairs();
    em05Grabs();
    em08Grabs();
    em09Captures();
    em12Grabs();
    em15Attacks();
    em22Attacks();
    knockdown();
    hitActions();
    hitLaunch();
    defeatDrops();
    stageDefeat();
    lethalHits();
    finishDefeats();
    knockback();
    hookAndWallImpact();
    statusHits();
    guardActions();
    specialContacts();
    handTrap();
    damageReactions();
    damageDispatch();
}
