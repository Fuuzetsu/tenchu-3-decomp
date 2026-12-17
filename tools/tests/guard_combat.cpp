#include "actor_events.h"
#include "combat_tactics.h"
#include "enemy_responses.h"
#include "screen.h"
#include "test_vectors.h"

unsigned gameFlags, heldButtons[2];
static Actor enemy, target;
static int samples[5], draws, voice, engaged;
static unsigned retreat;

int randomInt()
{
    assert(draws < 5);
    return samples[draws++];
}

int randomBelow(int limit)
{
    int value = randomInt();
    assert(value >= 0 && value < limit);
    return value;
}

int canEngageTarget(Actor *) { return engaged; }
unsigned tryLowHealthRetreat(Actor *) { return retreat; }
unsigned retreatFromTarget(Actor *) { return Up; }
void playActorVoice(Actor *, int value) { voice = value; }
int holdEnemyPosition(Actor *) { return 0; }
float floorHeightAhead(Actor *, float) { return 0; }
int canSeeActor(float *, Actor *, Actor *, unsigned) { return 1; }

enum Style { Sentry, Ranged, Combo, Melee, ShortMelee };

struct Profile {
    EnemyResponse respond;
    CombatTactics *tactics;
    Style style;
    float pursue, nearRange, farRange;
};

static Profile profiles[] = {
    {fightEm00Sentry, &em00SentryTactics, Sentry, 400, 350, 450},
    {fightEm00Type47, &em00Type47Tactics, Ranged, 1500, 400, 1500},
    {fightEm00Type48, &em00Type48Tactics, Combo, 400, 400, 500},
    {fightEm00Variant, &em00VariantTactics, Sentry, 400, 350, 550},
    {fightEm00Type49, &em00Type49Tactics, Sentry, 400, 350, 450},
    {fightEm00Type50, &em00Type50Tactics, Ranged, 1500, 400, 1500},
    {fightEm00Type51, &em00Type51Tactics, Combo, 400, 400, 500},
    {fightEm02Type52, &em02Type52Tactics, Melee, 340, 360, 450},
    {fightEm02Variant52, &em02Variant52Tactics, Melee, 340, 360, 450},
    {fightEm02Type53, &em02Type53Tactics, ShortMelee, 240, 200, 300},
    {fightEm02Variant53, &em02Variant53Tactics, ShortMelee, 240, 200, 300},
    {fightEm03, &em03Tactics, Melee, 340, 360, 500},
    {fightEm03Variant, &em03VariantTactics, Melee, 340, 360, 500},
    {fightEm04Type55, &em04Type55Tactics, Melee, 340, 360, 450},
    {fightEm04Variant55, &em04Variant55Tactics, Melee, 340, 360, 450},
    {fightEm04Type56, &em04Type56Tactics, ShortMelee, 240, 200, 300},
    {fightEm04Variant56, &em04Variant56Tactics, ShortMelee, 240, 200, 300},
    {fightEm05Type57, &em05Type57Tactics, Sentry, 400, 350, 450},
    {fightEm05Type58, &em05Type58Tactics, Ranged, 1500, 400, 1500},
    {fightEm18Type74, &em18Type74Tactics, Ranged, 1500, 400, 1500},
    {fightEm00Type109, &em00Type109Tactics, Ranged, 1500, 400, 1500},
    {fightEm00Type110, &em00Type110Tactics, Combo, 330, 400, 500}
};

static void reset(int phase, float distance)
{
    enemy = {};
    target = {};
    enemy.enemyTarget = &target;
    target.position.z = -distance;
    enemy.targetDistance = distance;
    enemy.health = target.health = enemy.maxHealth = target.maxHealth = 100;
    enemy.combatFlags = TargetVisible;
    enemy.behaviorPhase = phase;
    enemy.attackVariant = -1;
    heldButtons[0] = retreat = draws = 0;
    for (int i = 0; i < 5; ++i)
        samples[i] = 0;
    engaged = 1;
    voice = -1;
}

// The same index can mean a different command for each style.
static void checkAttack(Style style, int index, unsigned buttons)
{
    if (index == 15) {
        assert(buttons == 0x40000000 && enemy.behaviorPhase == 40);
        return;
    }
    if (index >= 16) {
        assert(!buttons && enemy.behaviorPhase == (index == 16 ? 12 : 10));
        return;
    }
    switch (style) {
    case Sentry:
        if (index == 2 || index == 3) {
            assert(!buttons && enemy.behaviorPhase == 41);
            assert(enemy.queuedInput == (index == 3 ? 0x20000u : 0u));
        } else {
            assert(buttons == (index == 4 ? ButtonB : ButtonX) && enemy.behaviorPhase == 35);
        }
        break;
    case Ranged:
        if (index == 3) {
            assert(!buttons && enemy.behaviorPhase == 41);
        } else if (index == 4) {
            assert(buttons == ButtonB && enemy.behaviorTimer == 19);
        } else {
            assert(buttons == ButtonX && enemy.attackVariant == 50 * index && enemy.behaviorTimer == 60);
        }
        break;
    case Combo:
        if (index == 4) {
            assert(!buttons && enemy.behaviorPhase == 41 && enemy.behaviorTimer == 40);
        } else if (index == 5) {
            assert(buttons == ButtonB && enemy.behaviorTimer == 19);
        } else {
            assert(buttons == ButtonX && enemy.attackVariant == 50 * index && enemy.behaviorTimer == 90);
        }
        break;
    case Melee:
    case ShortMelee:
        if (index == 0) {
            assert(buttons == ButtonX && enemy.behaviorPhase == 35);
        } else if (index == 1) {
            assert(!buttons && enemy.behaviorPhase == 41);
        } else if (index == 2) {
            assert(buttons == (LeftTrigger | ButtonX) && enemy.behaviorPhase == 35);
        } else if (index == 3 && style == ShortMelee) {
            assert(!buttons && enemy.behaviorPhase == 35 && enemy.queuedInput == 0x1000000);
        } else if (index == (style == ShortMelee ? 4 : 3)) {
            assert(buttons == (ButtonA | Up) && enemy.behaviorPhase == 45 && enemy.attackVariant == 1);
        } else if (index == (style == ShortMelee ? 5 : 4)) {
            assert(buttons == ButtonB && enemy.behaviorTimer == 19);
        } else {
            // EM02 type 52 gives index 5 ten far rolls and has no case for it.
            assert(index == 5 && !buttons && !enemy.queuedInput && enemy.behaviorPhase == 40);
        }
        break;
    }
}

static void checkProfile(const Profile &profile)
{
    reset(0, profile.pursue);
    assert(profile.respond(&enemy) == Up && enemy.behaviorPhase == 1);
    --enemy.targetDistance;
    assert(!profile.respond(&enemy) && enemy.behaviorPhase == 10);
    for (int band = 0; band < 3; ++band) {
        float distance = band == 2 ? profile.nearRange : profile.nearRange - 1;
        CombatTactics &tactics = *profile.tactics;
        TacticWeights *choice = band == 0 ? &tactics.choice.contact :
            band == 1 ? &tactics.choice.near : &tactics.choice.far;
        TacticWeights *attacks = band == 0 ? &tactics.attack.contact :
            band == 1 ? &tactics.attack.near : &tactics.attack.far;
        for (int roll = 0; roll < 100; ++roll) {
            reset(10, distance);
            if (!band)
                enemy.combatFlags |= PlayerContact;
            samples[0] = roll;
            assert(!profile.respond(&enemy));
            assert(draws == 1 && enemy.behaviorPhase == (roll < choice->weights[0] ? 12 : 40));
        }
        int roll = 0;
        for (int i = 0; i < attacks->count; ++i) {
            for (int j = 0; j < attacks->weights[i]; ++j) {
                reset(40, distance);
                if (!band)
                    enemy.combatFlags |= PlayerContact;
                samples[0] = roll++;
                samples[1] = 19;
                checkAttack(profile.style, i, profile.respond(&enemy));
            }
        }
        assert(roll == 100);
    }
    reset(10, profile.farRange);
    assert(!profile.respond(&enemy) && !draws && enemy.behaviorPhase == 40);
    assert(!profile.respond(&enemy) && !draws && enemy.behaviorPhase == 40);
    ++enemy.targetDistance;
    assert(profile.respond(&enemy) == Up && enemy.behaviorPhase == 1);
}

static void transitions()
{
    reset(10, 160);
    target.cameraMode = 37;
    target.rotation.y = 3.1415927f;
    heldButtons[0] = ButtonY;
    samples[0] = 81;
    assert(!fightEm00Sentry(&enemy) && enemy.queuedInput == 0x20000);
    assert(enemy.behaviorPhase == 12 && draws == 2);
    assert(enemy.routeTarget.z == -160 && (enemy.combatFlags & HasSearchPoint));
    enemy.behaviorPhase = 10;
    enemy.queuedInput = 0;
    draws = 0;
    samples[0] = 80;
    samples[1] = 19;
    assert(!fightEm00Sentry(&enemy) && !enemy.queuedInput && enemy.behaviorPhase == 35);
    assert(enemy.behaviorTimer == 19 && draws == 2);
    reset(40, 300);
    retreat = Up;
    assert(fightEm00Type47(&enemy) == Up && !draws);

    reset(41, 300);
    enemy.behaviorTimer = 40;
    assert(fightEm00Type48(&enemy) == ButtonX && enemy.attackVariant == 150);
    assert(enemy.behaviorPhase == 35 && enemy.behaviorTimer == 90);
    reset(41, 300);
    enemy.flags = 32;
    assert(!fightEm02Type52(&enemy) && enemy.behaviorPhase == 41);
    enemy.flags = AnimationBlending;
    assert(!fightEm02Type52(&enemy) && enemy.behaviorPhase == 42);
    assert(!fightEm02Type52(&enemy) && !enemy.queuedInput);
    enemy.flags = 0;
    assert(!fightEm02Type52(&enemy) && enemy.queuedInput == 4 && enemy.behaviorPhase == 10);

    reset(0, 1200);
    engaged = 0;
    assert(!fightEm00Type50(&enemy) && enemy.behaviorTimer == -1);
    assert(fightEm00Type50(&enemy) == ButtonX && enemy.behaviorTimer == 60);
    enemy.behaviorTimer = -1;
    assert(!fightEm18Type74(&enemy) && enemy.behaviorTimer == -1);
    reset(10, 1200);
    enemy.combatFlags = 0;
    assert(!fightEm05Type58(&enemy) && voice == 2 && enemy.alertState == 2);

    reset(40, 250);
    enemy.health = 50;
    target.health = 49;
    samples[0] = 9;
    assert(!fightEm04Type55(&enemy) && enemy.queuedInput == 2 && draws == 1);
    reset(1, 250);
    enemy.health = 29;
    assert(!fightEm04Type56(&enemy) && enemy.queuedInput == 2);
    enemy.queuedInput = 0;
    assert(fightEm04Variant56(&enemy) == Up && !enemy.queuedInput);
}

int main()
{
    for (const Profile &profile : profiles)
        checkProfile(profile);
    transitions();
}
