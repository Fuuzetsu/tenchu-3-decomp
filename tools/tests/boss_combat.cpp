#include "actor_events.h"
#include "combat_tactics.h"
#include "enemy_responses.h"
#include "item_manager.h"
#include "item_use.h"
#include "screen.h"
#include "test_vectors.h"
#include <initializer_list>

unsigned gameFlags, heldButtons[2];
short currentStage;
Actor *pendingDefeatSource;
StageActors stageActors;
Stock itemDefaults[66];
static ItemManager items;
ItemManager *itemManager = &items;
static Actor boss, target;
static ActorType type, targetType;
static int samples[6], draws, voice, item, finished, engaged;

int randomInt()
{
    assert(draws < 6);
    return samples[draws++];
}

int randomBelow(int limit)
{
    int value = randomInt();
    assert(value >= 0 && value < limit);
    return value;
}

int canEngageTarget(Actor *) { return engaged; }
unsigned retreatFromTarget(Actor *) { return Up; }
void playActorVoice(Actor *, int value) { voice = value; }
float floorHeightAhead(Actor *, float) { return 0; }
int canSeeActor(float *, Actor *, Actor *, unsigned) { return 1; }
void finishActorAction(Actor *, unsigned short value) { finished = value; }
int startItemAction(Actor *, int code) { item = code; return 1; }

static void reset(int phase, float distance)
{
    boss = {};
    target = {};
    type = {};
    targetType = {};
    boss.enemyTarget = &target;
    target.type = &targetType;
    boss.type = &type;
    target.position.z = -distance;
    boss.targetDistance = distance;
    boss.health = target.health = boss.maxHealth = target.maxHealth = 100;
    boss.combatFlags = TargetVisible;
    boss.behaviorPhase = phase;
    boss.attackVariant = -1;
    pendingDefeatSource = nullptr;
    stageActors.playerEventFlags = currentStage = 0;
    heldButtons[0] = gameFlags = draws = 0;
    items.usesThisFrame = item = finished = 0;
    for (int &sample : samples)
        sample = 0;
    engaged = 1;
    voice = -1;
}

struct Outcome {
    unsigned buttons;
    int phase;
    unsigned queue;
};

static const Outcome strike = {ButtonX, 35, 0}, special = {ButtonX | LeftTrigger, 35, 0};
static const Outcome grab = {ButtonB, 35, 0}, jump = {ButtonA | Up, 35, 0};
static const Outcome follow = {0, 41, 0}, combo = {0, 50, 0}, resume = {0, 10, 0};
static const Outcome action57 = {0, 35, 1}, action58 = {0, 35, 2}, action59 = {0, 35, 4};
static const Outcome action19 = {0, 45, 0x10000}, action20 = {0, 50, 0x20000};

struct Profile {
    EnemyResponse combat;
    CombatTactics *tactics;
    int opponent, enemyId;
    unsigned flags;
    float pursuit, nearRange;
    Outcome attacks[10];
};

static const Profile profiles[] = {
    {fightBs00, &bs00Tactics, 0, 0, 0, 1000, 300,
     {strike, {0, 40, 1}, {0, 40, 2}, follow, grab}},
    {fightBs16, &bs16Tactics, 0, 0, 0, 250, 300, {strike, follow, special, grab}},
    {fightBs17, &bs17Tactics, 0, 0, 0, 300, 350, {strike, special, {0, 45, 0x20000}, grab}},
    {fightBs01, &bs01Tactics, 0, 0, 0, 400, 360,
     {strike, follow, {ButtonA | Up, 10, 0}, {0, 45, 0x20000}, action20, {0, 60, 0}, action58, resume, grab}},
    {fightBs02, &bs02Tactics1, 0, 0, 0, 340, 360,
     {strike, {ButtonX | Up, 35, 0}, {ButtonX | Down, 35, 0}, special, follow,
      {0, 10, 2}, {0, 40, 0}, {0, 45, 0x20000}, combo, grab}},
    {fightBs02, &bs02Tactics2, 26, 0, 0, 340, 360,
     {strike, {ButtonX | Up, 35, 0}, {ButtonX | Down, 35, 0}, special, follow,
      {0, 10, 2}, {0, 40, 0}, {0, 45, 0x20000}, combo, grab}},
    {fightBs02, &bs02Tactics3, 27, 0, 0, 340, 360,
     {strike, {ButtonX | Up, 35, 0}, {ButtonX | Down, 35, 0}, special, follow,
      {0, 10, 2}, {0, 40, 0}, {0, 45, 0x20000}, combo, grab}},
    {fightBs03, &bs03Tactics1, 0, 0, 0, 800, 360, {strike, special, action57, action59, action58, grab}},
    {fightBs03, &bs03Tactics2, 1, 0, 0, 800, 360, {strike, special, action57, action59, action58, grab}},
    {fightBs04, &bs04Tactics, 0, 0, 0, 800, 600, {strike, special, follow, action58, combo, grab}},
    {fightBs05, &bs05Tactics, 0, 0, 0, 300, 350, {strike, follow, action19, action58, action20, special, grab}},
    {fightBs05Alternate, &bs05AlternateTactics1, 0, 0, 0, 300, 350,
     {strike, follow, action19, {0, 45, 0x20000}, action20, action58, grab}},
    {fightBs05Alternate, &bs05AlternateTactics2, 0, 0, SplitScreen, 300, 350,
     {strike, follow, action19, {0, 45, 0x20000}, action20, action58, grab}},
    {fightBs06, &bs06Tactics1, 0, 0, 0, 1200, 500, {{0, 30, 0}, follow, action58, special, follow, grab}},
    {fightBs06, &bs06Tactics2, 2, 0, 0, 1200, 500, {{0, 30, 0}, follow, action58, special, follow, grab}},
    {fightBs18, &bs18Tactics, 0, 0, 0, 340, 350, {strike, {0, 41, 4}, special, {0, 40, 0}, action58, grab}},
    {fightBs08, &bs08Tactics1, 0, 17, 0, 600, 350, {{0, 40, 2}, {0, 41, 4}, {0, 40, 0}, special, strike, grab}},
    {fightBs08, &bs08Tactics2, 0, 18, 0, 600, 350, {{0, 40, 2}, {0, 41, 4}, {0, 40, 0}, special, strike, grab}},
    {fightBs10, &bs10Tactics, 0, 0, 0, 450, 350, {strike, strike, follow, {0, 41, 0x20000}, special, grab}},
    {fightBs11, &bs11Tactics, 0, 0, 0, 800, 600, {strike, special, action58, follow, grab}},
    {fightPl20, &pl20Tactics, 0, 0, 0, 260, 260, {strike, follow, special, jump, combo, grab}},
    {fightPl01, &pl01Tactics, 0, 0, 0, 340, 360, {strike, follow, {0, 45, 0}, combo, {0, 60, 0}, jump, grab}},
    {fightPl02, &pl02Tactics, 0, 0, 0, 280, 300, {strike, {0, 35, 0}, follow, combo, grab}},
    {fightBs13, &bs13Tactics, 0, 0, 0, 210, 220, {strike, action57, follow, {0, 42, 0}, grab}},
    {fightBs19, &bs19Tactics, 0, 0, 0, 400, 300, {strike, action58, follow, {0, 42, 0}, special, action57, grab}},
    {fightBs21, &bs21Tactics, 0, 0, 0, 380, 300,
     {strike, action58, action59, {0, 41, 0x20000}, {0, 51, 0x10000}, action59, {0, 10, 1}, grab}},
    {fightBs22, &bs22Tactics, 0, 0, 0, 300, 350,
     {strike, {ButtonX | Down, 35, 0}, action59, {0, 41, 0x20000}, action58, grab}}
};

static int expectedSlot(const RangeTactics &table, int band, int roll)
{
    const TacticWeights &row = band == 0 ? table.contact : band == 1 ? table.near : table.far;
    for (int i = 0; i < row.count; ++i) {
        roll -= row.weights[i];
        if (roll < 0)
            return i;
    }
    return -1;
}

static void selectProfile(const Profile &profile)
{
    targetType.character = profile.opponent;
    boss.enemyId = profile.enemyId;
    gameFlags = profile.flags;
}

static void checkProfile(const Profile &profile)
{
    reset(0, profile.pursuit);
    selectProfile(profile);
    if (profile.combat == fightBs08)
        assert(!profile.combat(&boss) && boss.behaviorPhase == 1);
    assert(profile.combat(&boss) == Up && boss.behaviorPhase == 1);
    --boss.targetDistance;
    assert(!profile.combat(&boss) && boss.behaviorPhase == 10);
    for (int band = 0; band < 3; ++band) {
        int phases[] = {10, 12, 40};
        for (int phase : phases) {
            for (int roll = 0; roll < 100; ++roll) {
                reset(phase, band == 2 ? profile.nearRange : profile.nearRange - 1);
                selectProfile(profile);
                if (!band)
                    boss.combatFlags |= PlayerContact;
                samples[0] = roll;
                unsigned buttons = profile.combat(&boss);
                assert(draws >= 1);
                if (profile.combat == fightBs08 && !band) {
                    assert(draws == 1 && buttons == (roll > 80 ? ButtonX : ButtonB));
                    assert(boss.behaviorPhase == 10);
                    continue;
                }
                if (phase == 10) {
                    int index = expectedSlot(profile.tactics->choice, band, roll);
                    assert(!buttons && draws == 1 && boss.behaviorPhase == (index ? 40 : 12));
                } else if (phase == 12) {
                    int index = expectedSlot(profile.tactics->movement, band, roll);
                    Actor expected = {};
                    expected.behaviorPhase = 12;
                    startEnemyTactic(&expected, index, 30);
                    assert(!buttons && expected.behaviorPhase == boss.behaviorPhase);
                    assert(expected.queuedInput == boss.queuedInput && expected.behaviorTimer == boss.behaviorTimer);
                    assert(expected.behaviorInput == boss.behaviorInput);
                } else {
                    int index = expectedSlot(profile.tactics->attack, band, roll);
                    assert(index >= 0 && (index < 10 || index >= 15));
                    Outcome expected = index == 15 ? Outcome{0x40000000, 40, 0} :
                        index == 16 ? Outcome{0, 12, 0} : index == 17 ? resume : profile.attacks[index];
                    assert(buttons == expected.buttons && boss.behaviorPhase == expected.phase);
                    assert(boss.queuedInput == expected.queue);
                }
            }
        }
    }
}

static void transitions()
{
    reset(10, 200);
    stageActors.playerEventFlags = 4;
    assert(!fightBs00(&boss) && pendingDefeatSource == &boss && !draws);
    stageActors.playerEventFlags = 0;
    target.stateFlags = 0x80;
    assert(!fightBs00(&boss) && boss.behaviorPhase == 0);
    reset(10, 200);
    target.lighting.renderFlags = 0x410000;
    assert(fightBs00(&boss) == ButtonB && !draws);
    reset(41, 300);
    assert(!fightBs00(&boss) && boss.queuedInput == 4 && boss.behaviorPhase == 10);
    reset(41, 300);
    assert(!fightBs17(&boss) && boss.queuedInput == 2 && boss.behaviorPhase == 10);
    reset(41, 300);
    assert(!fightBs10(&boss) && !boss.queuedInput && boss.behaviorPhase == 42);
    assert(!fightBs10(&boss) && boss.queuedInput == 4 && boss.behaviorPhase == 10);

    reset(10, 300);
    target.stateFlags = 0x800000;
    gameFlags = Timing50Hz;
    samples[0] = 60;
    assert(!fightBs02(&boss) && draws == 2 && boss.behaviorTimer == 100);
    reset(10, 300);
    target.stateFlags = 0x800000;
    samples[0] = 61;
    assert(fightBs02(&boss) == 0x40000000 && draws == 1);
    for (int frames : {50, 60}) {
        reset(50, 249);
        gameFlags = frames == 50 ? Timing50Hz : 0;
        assert(!fightBs02(&boss) && boss.behaviorPhase == 51);
        for (int i = 0; i < frames; ++i)
            assert(fightBs02(&boss) == Down && boss.behaviorPhase == 51);
        assert(fightBs02(&boss) == (Down | ButtonX) && boss.attackVariant == 40);
    }

    reset(42, 200);
    boss.behaviorTimer = 2;
    assert(fightBs19(&boss) == Down && boss.behaviorTimer == 1);
    assert(!fightBs19(&boss) && boss.behaviorPhase == 45);
    assert(fightBs19(&boss) == ButtonX && boss.behaviorPhase == 35);

    reset(40, 300);
    target.stateFlags = 0x100;
    boss.playerDistance[0] = 199;
    samples[2] = 14;
    assert(fightBs22(&boss) == ButtonX && boss.queuedInput == 2 && draws == 3);
    reset(40, 300);
    target.stateFlags = 0x100;
    boss.playerDistance[0] = 200;
    assert(fightBs22(&boss) == ButtonX && !boss.queuedInput && draws == 2);
    reset(40, 300);
    target.stateFlags = 0x100;
    samples[0] = 30;
    samples[3] = 29;
    assert(fightBs22(&boss) == ButtonX && draws == 5 && boss.attackVariant == 10);
}

static void itemChoices()
{
    reset(0, 300);
    boss.health = 10;
    samples[0] = 50;
    samples[1] = 99;
    assert(!fightBs02(&boss) && draws == 1 && !boss.emergencyItem);
    reset(0, 300);
    boss.health = 10;
    type.character = 25;
    assert(!fightBs02(&boss) && !draws && !boss.emergencyItem);
    reset(0, 300);
    boss.health = 10;
    samples[0] = 51;
    assert(!fightBs02(&boss) && boss.emergencyItem && boss.emergencyItemChosen);
    assert(!fightBs02(&boss) && boss.queuedInput == 0x20000 && !item);
    boss.targetDistance = 450;
    boss.flags = ActorInEvent;
    assert(!fightBs02(&boss) && item == 10003 && finished == 69);
    assert(!boss.emergencyItem && boss.emergencyItemChosen && !(boss.flags & ActorInEvent));
    boss.behaviorPhase = 0;
    assert(fightBs02(&boss) == Up && draws == 1);

    reset(52, 200);
    boss.health = 49;
    samples[0] = 60;
    assert(!fightPl20(&boss) && boss.emergencyItem && item == 10003);
    boss.behaviorPhase = 52;
    samples[2] = 76;
    assert(!fightPl20(&boss) && draws == 3 && item == 10023);
    for (int roll = 0; roll < 100; ++roll) {
        reset(52, 200);
        samples[0] = 61;
        samples[1] = roll;
        assert(!fightPl20(&boss) && draws == 2 && boss.behaviorPhase == 35);
        assert(item == (roll > 75 ? 10023 : roll > 50 ? 10014 : roll > 25 ? 10018 : 10011));
    }
    reset(52, 200);
    samples[0] = 61;
    samples[1] = 51;
    boss.statusFlags = 4;
    assert(!fightPl20(&boss) && !item && boss.behaviorPhase == 10);
    reset(45, 200);
    assert(!fightPl01(&boss) && boss.queuedInput == 0x8000000 && boss.behaviorPhase == 47);
    assert(!fightPl01(&boss) && !boss.queuedInput && item == 10023);
}

static void retreatPoints(EnemyResponse combat, Vec4 first, Vec4 second, int frames)
{
    reset(10, 300);
    currentStage = 3;
    target.stateFlags = 0x800000;
    target.position = second;
    boss.position = first;
    boss.position.z += 200;
    assert(combat(&boss) == Up && boss.attackVariant == 0 && boss.advanceToPoint);
    assert(boss.behaviorPhase == 2 && boss.behaviorTimer == frames - 1);
    boss.lighting.rotation.y = 1.0f;
    assert(combat(&boss) == Up && boss.lighting.rotation.y == 0.95f);
    for (int i = 2; i < frames; ++i)
        assert(combat(&boss) == Up);
    assert(!combat(&boss) && boss.behaviorPhase == 20);
    assert(boss.behaviorTimer == (combat == fightBs08 ? 60 : 40));

    reset(10, 300);
    currentStage = 3;
    target.stateFlags = 0x800000;
    target.position = first;
    boss.position = second;
    boss.position.z -= 200;
    if (combat == fightBs08)
        assert(combat(&boss) == Down);
    else
        assert(!combat(&boss) && boss.queuedInput == 0x20000);
    assert(boss.attackVariant == 1 && !boss.advanceToPoint);
    boss.position.z += 100;
    assert(!combat(&boss) && boss.behaviorPhase == 20);

    reset(10, 300);
    currentStage = 3;
    target.stateFlags = 0x800000;
    target.position.x = (first.x + second.x) / 2;
    target.position.z = (first.z + second.z) / 2;
    boss.position = first;
    boss.position.z += 200;
    assert(combat(&boss) == Up && boss.attackVariant == 0);
}

int main()
{
    for (const Profile &profile : profiles)
        checkProfile(profile);
    transitions();
    itemChoices();
    retreatPoints(fightBs08, {15523, -490, -3107}, {15074, -490, -2312}, 50);
    retreatPoints(fightBs18, {16504, -490, -3564}, {15690, -490, -3606}, 70);
}
