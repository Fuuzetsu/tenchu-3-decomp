#include "actor_events.h"
#include "combat_tactics.h"
#include "enemy_responses.h"
#include "screen.h"
#include "test_vectors.h"

unsigned gameFlags, heldButtons[2];
StageActors stageActors;
static ActorType type;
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

enum Style {
    Sentry, Ranged, Combo, Melee, ShortMelee,
    ContactAttack, Em06, Counter, Em08, Em09, Em10, Em15, Em23, Em25, Em11Type66
};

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
    {fightEm00Type110, &em00Type110Tactics, Combo, 330, 400, 500},
    {fightEm11Type65, &em11Type65Tactics, Combo, 330, 400, 500},
    {fightEm18Type75, &em18Type75Tactics, Combo, 400, 400, 500},
    {fightEm28, &em28Tactics, Melee, 340, 360, 500},
    {fightEm28Variant, &em28VariantTactics, Melee, 340, 360, 500},
    {fightEm18Type73, &em18Type73Tactics, Sentry, 400, 250, 550},
    {fightEm24, &em24Tactics, Sentry, 180, 300, 450},
    {fightEm29, &em29Tactics, Sentry, 180, 300, 400},
    {fightEm30, &em30Tactics, Sentry, 250, 320, 550},
    {fightEm12Type67, &em12Type67Tactics, ContactAttack, 400, 350, 450},
    {fightEm12Type68, &em12Type68Tactics, ContactAttack, 400, 350, 450},
    {fightEm22, &em22Tactics, ContactAttack, 400, 350, 450},
    {fightEm06, &em06Tactics, Em06, 340, 360, 450},
    {fightEm07, &em07Tactics, Counter, 400, 380, 600},
    {fightEm17, &em17Tactics, Counter, 400, 380, 600},
    {fightEm08, &em08Tactics, Em08, 600, 400, 700},
    {fightEm09, &em09Tactics, Em09, 500, 400, 800},
    {fightEm10, &em10Tactics, Em10, 500, 400, 700},
    {fightEm23, &em23Tactics, Em23, 400, 350, 450},
    {fightEm25, &em25Tactics, Em25, 1500, 400, 1500},
    {fightEm15, &em15Tactics, Em15, 300, 400, 800},
    {fightEm11Type66, &em11Type66Tactics, Em11Type66, 1500, 400, 1500}
};

static void reset(int phase, float distance)
{
    stageActors = {};
    type = {};
    enemy = {};
    enemy.type = &type;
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
        if (index == 5) {
            assert(!buttons && enemy.behaviorPhase == 40);
        } else if (index == 2 || index == 3) {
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
    default:
        // Each entry gives the buttons, following phase and queued input.
        // An omitted slot is unreachable. EM23 slot 5 actually rolls,
        // but has no handler and leaves the phase unchanged.
        struct Outcome {
            unsigned buttons;
            int phase;
            unsigned queued;
        };
        static const unsigned special = LeftTrigger | ButtonX;
        static const Outcome outcomes[][6] = {
            {{ButtonX, 35, 0}, {}, {}, {}, {ButtonB, 34, 0}},                    // Contact
            {{ButtonX, 12, 0}, {0, 41, 0}, {0, 45, 0}, {special, 12, 0}},        // EM06
            {{ButtonX, 35, 0}, {0, 42, 0}, {0, 41, 0}},                         // EM07, EM17
            {{ButtonX, 35, 0}, {0, 41, 0}, {special, 35, 0},
             {0, 20, 2}, {0, 20, 1}, {ButtonB, 35, 0}},                         // EM08
            {{ButtonX, 35, 0}, {special, 36, 0}, {0, 10, 1}},                   // EM09
            {{ButtonX, 35, 0}, {ButtonX | Up, 35, 0}, {special, 35, 0},
             {0, 41, 0}, {0, 35, 2}, {ButtonB, 35, 0}},                         // EM10
            {{0, 41, 0}, {0, 40, 2}, {0, 40, 0x40000}, {ButtonX, 35, 0},
             {}, {ButtonB, 35, 0}},                                             // EM15
            {{ButtonX, 35, 0}, {ButtonX | Up, 35, 0}, {special, 35, 0},
             {0, 41, 0}, {ButtonB, 35, 0}, {0, 40, 0}},                         // EM23
            {{special, 35, 0}, {0, 35, 2}, {0, 41, 0x20000}, {ButtonB, 35, 0}},  // EM25
            {{ButtonX, 35, 0}, {0, 35, 2}, {special, 35, 0},
             {ButtonX, 35, 0}, {0, 41, 0}}                                      // EM11 type 66
        };
        assert(index >= 0 && index < 6);
        const Outcome &expected = outcomes[style - ContactAttack][index];
        assert(buttons == expected.buttons && enemy.behaviorPhase == expected.phase);
        assert(enemy.queuedInput == expected.queued);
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
    enemy.combatFlags &= ~InhibitPatrolAction;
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

static void checkVariants()
{
    for (int roll = 0; roll < 100; ++roll) {
        reset(40, 250);
        samples[1] = roll;
        assert(fightEm29(&enemy) == ButtonX && draws == 2);
        assert(enemy.attackVariant == (roll < 50 ? 1 : roll < 70 ? 2 : 0));
        reset(40, 250);
        samples[1] = roll;
        assert(fightEm30(&enemy) == ButtonX && draws == 2);
        assert(enemy.attackVariant == (roll < 20 ? 1 : roll < 50 ? 2 : 0));
    }
}

static void checkCounters()
{
    const EnemyResponse counters[] = {fightEm07, fightEm17};
    for (EnemyResponse counter : counters) {
        reset(40, 300);
        target.stateFlags = 0x400;
        assert(!counter(&enemy) && draws == 1 && enemy.behaviorPhase == 12);
        reset(40, 300);
        target.stateFlags = 0x401;
        assert(counter(&enemy) == ButtonX && draws == 1);
        reset(41, 300);
        enemy.behaviorTimer = 60;
        assert(!counter(&enemy) && enemy.behaviorPhase == 42 && enemy.behaviorTimer == 59);
        reset(41, 300);
        assert(counter(&enemy) == Up && enemy.behaviorPhase == 41 && enemy.behaviorTimer == -1);
    }
    reset(41, 300);
    for (int i = 0; i < 60; ++i)
        assert(fightEm06(&enemy) == Up && enemy.behaviorPhase == 41);
    assert(!fightEm06(&enemy) && enemy.behaviorPhase == 45);
    assert(fightEm06(&enemy) == ButtonX && enemy.behaviorPhase == 35);

    reset(10, 300);
    stageActors.playerEventFlags = 4;
    target.lighting.renderFlags = 0x410000;
    assert(!fightEm15(&enemy) && !draws);
    stageActors.playerEventFlags = 0;
    assert(fightEm15(&enemy) == ButtonB && !draws);
    target.stateFlags = 0x80;
    assert(!fightEm15(&enemy) && enemy.behaviorPhase == 0);
    reset(41, 300);
    assert(!fightEm15(&enemy) && enemy.queuedInput == 4 && enemy.behaviorPhase == 10);
}

static void checkContact()
{
    reset(40, 300);
    samples[0] = 60;
    type.character = 10;
    assert(fightEm12Type67(&enemy) == ButtonX && enemy.behaviorPhase == 35);
    const EnemyResponse handlers[] = {fightEm12Type68, fightEm22};
    for (EnemyResponse handler : handlers) {
        for (int phase = 20; phase <= 30; phase += 10) {
            int cutoff = phase == 20 ? 75 : 60;
            reset(phase, 139);
            enemy.behaviorTimer = 2;
            samples[0] = cutoff + 1;
            samples[1] = cutoff;
            samples[2] = 55;
            assert(handler(&enemy) == Down && draws == 1);
            assert(handler(&enemy) == ButtonB && draws == 3);
            assert(enemy.behaviorPhase == 34 && enemy.behaviorTimer == 10);
            enemy.stateFlags = 0x100;
            enemy.contact = &target;
            target.category = 4;
            assert(!handler(&enemy) && enemy.behaviorPhase == 34);
            target.category = 5;
            assert(handler(&enemy) == ButtonX && enemy.behaviorPhase == 35);

            reset(phase, 140);
            enemy.behaviorInput = Right;
            enemy.behaviorTimer = 1;
            assert(handler(&enemy) == (phase == 20 ? 0u : unsigned(Right)) && !draws);
        }
    }
}

static void checkEm09()
{
    Task effect = {};
    reset(40, 300);
    enemy.enemyEffects[3] = &effect;
    samples[0] = 30;
    assert(fightEm09(&enemy) == ButtonX && enemy.behaviorPhase == 35);
    assert((enemy.combatFlags & InhibitPatrolAction) && !fightEm09(&enemy) && draws == 1);
    reset(35, 501);
    samples[0] = 81;
    assert(!fightEm09(&enemy) && enemy.behaviorPhase == 10);
    reset(35, 500);
    samples[0] = 80;
    assert(!fightEm09(&enemy) && enemy.behaviorPhase == 10);
    reset(35, 500);
    samples[0] = samples[1] = 81;
    assert(fightEm09(&enemy) == (LeftTrigger | ButtonX) && enemy.behaviorPhase == 36);
    for (int i = 11; i <= 29; ++i) {
        assert(fightEm09(&enemy) == Down && enemy.blockedFrames == i);
        assert(enemy.behaviorPhase == 37 && !enemy.queuedInput);
    }
    assert(fightEm09(&enemy) == Down && enemy.behaviorPhase == 10 && enemy.queuedInput == 1);
}

int main()
{
    for (const Profile &profile : profiles)
        checkProfile(profile);
    transitions();
    checkVariants();
    checkCounters();
    checkContact();
    checkEm09();
}
