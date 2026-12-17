#include "boss_attacks.h"
#include "item_manager.h"
#include "item_use.h"
#include "screen.h"
#include "test_vectors.h"

unsigned gameFlags;
Stock itemDefaults[66];
static ItemManager items;
ItemManager *itemManager = &items;
static Actor boss, target;
static int samples[2], draws, item, finished;
static unsigned cmd;
static const unsigned special = LeftTrigger | ButtonX, jump = ButtonA | Up;

int randomInt()
{
    assert(draws < 2);
    return samples[draws++];
}

int randomBelow(int limit)
{
    int value = randomInt();
    assert(value >= 0 && value < limit);
    return value;
}

void finishActorAction(Actor *actor, unsigned short action)
{
    assert(actor == &boss && !actor->enemyItemCode);
    finished = action;
}

int startItemAction(Actor *actor, int code)
{
    assert(actor == &boss && actor->enemyItemCode == code);
    item = code;
    return 1;
}

static void reset(int first = 37, int second = 0)
{
    boss = {};
    target = {};
    target.position.z = -300;
    boss.enemyTarget = &target;
    boss.targetDistance = 300;
    boss.behaviorPhase = 40;
    boss.behaviorTimer = 7;
    boss.attackVariant = -1;
    boss.lighting.rotation.y = 1;
    boss.maxHealth = 100;
    boss.health = 40;
    samples[0] = first;
    samples[1] = second;
    items.usesThisFrame = 0;
    gameFlags = draws = cmd = item = finished = 0;
}

typedef void (*Attack)(Actor *, unsigned *);

static void commands()
{
    // Some actions only queue input. Others change the held input without
    // sending a button this frame. Seed the phase, timer and angle separately.
    struct Expect {
        Attack attack;
        unsigned press, held, queue;
        int phase, timer, variant;
        bool face;
    };
    static const Expect cases[] = {
        {queueFacingAction57, 0, 0, 1, 40, 7, -1, true},
        {prepareFacingFollowup, 0, 0, 0, 41, 7, -1, true},
        {chooseBs16Special, special, special, 0, 35, 7, -1, false},
        {holdBossSpecial, special, special, 0, 35, 7, -1, false},
        {prepareBs17Followup, 0, 0, 0, 41, 7, -1, true},
        {jumpIntoBs01Attack, jump, jump, 0, 10, 7, 1, true},
        {prepareBs01Action20, 0, 0, 0x20000, 45, 0, 37, false},
        {prepareBs01Finisher, 0, 0, 0, 60, 0, -1, false},
        {tryBs01LowHealthSpecial, special, special, 0, 35, 0, -1, false},
        {rollBs02Attack, ButtonX, ButtonX, 0, 35, 0, 1, true},
        {rollBs02ForwardAttack, ButtonX | Up, ButtonX | Up, 0, 35, 0, 20, true},
        {startBs02BackAttack, ButtonX | Down, ButtonX | Down, 0, 35, 0, 40, true},
        {pressBs02Special, special, 0, 0, 35, 37, -1, true},
        {queueBs02Action58, 0, 0, 2, 10, 7, -1, false},
        {pressBs02Grab, ButtonB, 0, 0, 35, 37, -1, true},
        {startBossAction57, 0, 0, 1, 35, 0, -1, false},
        {startBossAction58, 0, 0, 2, 35, 0, -1, false},
        {prepareBs04Attack, 0, 0, 0, 50, 0, -1, false},
        {prepareBossAction19, 0, 0, 0x10000, 45, 0, 37, false},
        {prepareBossAction20, 0, 0, 0x20000, 50, 0, 37, false},
        {startBossSpecial, special, special, 0, 35, 0, -1, false},
        {startBossAttack, ButtonX, ButtonX, 0, 35, 0, -1, true},
        {chooseBs06Attack, ButtonX, ButtonX, 0, 35, 0, -1, true},
        {beginBossFollowup, 0, 0, 0, 41, 0, -1, true},
        {startFacingAction58, 0, 0, 2, 35, 0, -1, true},
        {queueFacingAction58, 0, 0, 2, 40, 7, -1, true},
        {prepareAction59Followup, 0, 0, 4, 41, 7, -1, true},
        {startBossGrab, ButtonB, ButtonB, 0, 35, 0, -1, false},
        {prepareDuelFollowup, 0, 0, 0, 41, 7, -1, false},
        {startFacingSpecial, special, special, 0, 35, 0, -1, true},
        {prepareDuelCombo, 0, 0, 0, 50, 7, -1, false},
        {startDuelGrab, ButtonB, ButtonB, 0, 35, 37, -1, true},
        {preparePl01Finisher, 0, 0, 0, 60, 7, -1, false},
        {jumpIntoDuelAttack, jump, jump, 0, 35, 7, 1, true},
        {startBossAttackVariantZero, ButtonX, ButtonX, 0, 35, 0, 0, true},
        {startBs13Action57, 0, 0, 1, 35, 0, 1, true},
        {prepareBossSidestep, 0, BlackButton | Left, 0, 41, 30, 1, true},
        {prepareBossBackstep, 0, 0, 0, 42, 30, 0, true},
        {startBs19Special, special, special, 0, 35, 0, 1, true},
        {pressFacingGrab, ButtonB, 0, 0, 35, 37, -1, true},
        {rollBs21Attack, ButtonX, ButtonX, 0, 35, 0, 10, true},
        {setupBossAction20, 0, 0, 0x20000, 41, 7, -1, false},
        {setupBossAction19, 0, 0, 0x10000, 51, 7, -1, false},
        {startBossAction59, 0, 0, 4, 35, 0, -1, false},
        {queueBs21Action57, 0, 0, 1, 10, 7, -1, false},
        {rollBs22Attack, ButtonX, ButtonX, 0, 35, 0, 10, true},
        {rollBs22BackAttack, ButtonX | Down, ButtonX | Down, 0, 35, 0, 40, true}
    };
    for (const Expect &e : cases) {
        reset();
        e.attack(&boss, &cmd);
        assert(cmd == e.press && boss.behaviorInput == e.held && boss.queuedInput == e.queue);
        assert(boss.behaviorPhase == e.phase && boss.behaviorTimer == e.timer);
        assert(boss.attackVariant == e.variant && boss.lighting.rotation.y == (e.face ? 0 : 1));
    }

    reset();
    boss.targetDistance = 301;
    chooseBs16Special(&boss, &cmd);
    assert(!cmd && boss.behaviorPhase == 41 && !boss.lighting.rotation.y);
    prepareBs17Followup(&boss, &cmd);
    assert(!cmd && boss.behaviorPhase == 45 && boss.queuedInput == 0x20000);
    chooseBs06Attack(&boss, &cmd);
    assert(!cmd && boss.behaviorPhase == 30 && boss.behaviorInput == Down);
    boss.health = 41;
    tryBs01LowHealthSpecial(&boss, &cmd);
    assert(!cmd && boss.behaviorPhase == 10 && !boss.behaviorTimer);
}

static void rolls()
{
    int counts[9] = {};
    for (int roll = 0; roll < 100; ++roll) {
        reset(roll);
        rollBs02Attack(&boss, &cmd);
        assert(boss.attackVariant == (roll > 60 ? 10 : 1) && draws == 1);
        reset(roll);
        rollBs02ForwardAttack(&boss, &cmd);
        assert(boss.attackVariant == (roll > 70 ? 30 : 20) && draws == 1);
        reset(roll);
        rollBs21Attack(&boss, &cmd);
        assert(boss.attackVariant == (roll < 45 ? 10 : roll < 75 ? 20 : 30));
        reset(roll);
        rollBs22Attack(&boss, &cmd);
        assert(boss.attackVariant == (roll < 40 ? 10 : roll < 65 ? 20 : 30));
        for (int second = 0; second < 100; ++second) {
            reset(roll, second);
            rollBs22BackAttack(&boss, &cmd);
            int variant = roll < 60 ? (second < 60 ? 40 : 50) :
                (second < 20 ? 60 : second < 65 ? 70 : 80);
            assert(boss.attackVariant == variant && draws == 2);
            ++counts[variant / 10];
        }
        const Attack timed[] = {pressBs02Special, pressBs02Grab};
        for (Attack attack : timed) {
            reset(roll);
            attack(&boss, &cmd);
            assert(boss.behaviorTimer == roll && draws == 1);
            reset(roll);
            gameFlags = Timing50Hz;
            attack(&boss, &cmd);
            assert(boss.behaviorTimer == roll * 5 / 6 && draws == 1);
        }
    }
    assert(counts[4] == 3600 && counts[5] == 2400 && counts[6] == 800);
    assert(counts[7] == 1800 && counts[8] == 1400);
}

static void useItems()
{
    reset();
    boss.combatFlags = InhibitPatrolAction | TargetVisible;
    useBs08Item(&boss, &cmd);
    assert(!cmd && finished == 69 && boss.combatFlags == TargetVisible);
    assert(item == 10011 && items.usesThisFrame == 1 && !boss.bag.size);
    reset();
    usePl02Item(&boss, &cmd);
    assert(!cmd && !finished && boss.behaviorPhase == 35);
    assert(item == 10026 && items.usesThisFrame == 1 && !boss.bag.size);
    reset();
    items.usesThisFrame = 6;
    usePl02Item(&boss, &cmd);
    assert(!item && boss.behaviorPhase == 35 && boss.bag.size == 1);
    assert(boss.bag.slots[0].item == 26 && boss.bag.slots[0].count == 1);
}

int main()
{
    commands();
    rolls();
    useItems();
}
