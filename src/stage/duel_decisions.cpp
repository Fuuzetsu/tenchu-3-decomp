#include "bs01_actions.h"
#include "duel.h"
#include "enemy_behavior.h"

void readDuelFollowup(Actor *actor)
{
    if (actor->alertState != 8)
        return;
    if (actor->lighting.frame > 26 && actor->attackVariant) {
        actor->buttons = ButtonX;
        actor->attackVariant = 0;
    }
}

// Each even phase checks for contact. A hit latches the higher odds
// while waiting for the next input window to open.
#define WATCH_HIT()                                                  \
    actor->attack.hitPlayer = hitPlayerBody(actor);                  \
    if (actor->attack.hitPlayer)                                     \
        ++actor->behaviorPhase

#define CHOOSE_FOLLOWUP(hit, miss)                                   \
    if (actor->lighting.frame < actor->attack.nextWindow->firstFrame) \
        break;                                                       \
    chance = actor->attack.hitPlayer ? hit : miss;                   \
    roll = randomBelow(100)

#define FOLLOWUP_STEP(stage, minPhase, hit, miss)                    \
    case stage:                                                      \
        WATCH_HIT();                                                 \
    case stage + 1:                                                  \
        if (actor->phase < minPhase)                                 \
            break;                                                   \
        CHOOSE_FOLLOWUP(hit, miss);                                  \
        if (roll > chance)                                           \
            actor->behaviorPhase = 100;                              \
        else {                                                       \
            actor->buttons = ButtonX;                                \
            actor->behaviorPhase = stage + 2;                        \
        }                                                            \
        break

#define END_CHAIN(stage, last)                                       \
    case stage:                                                      \
        if (actor->phase > last)                                     \
            actor->behaviorPhase = 100;                              \
        break;                                                       \
    case 100:                                                        \
        actor->combatFlags &= ~InhibitPatrolAction

// BS16, BS17 and PL02 use this shorter sequence.
void chooseThreeHitChain(Actor *actor)
{
    int chance = 0;
    int roll;
    switch (actor->behaviorPhase) {
    case 0:
        WATCH_HIT();
    case 1:
        CHOOSE_FOLLOWUP(95, 50);
        if (roll > chance)
            actor->behaviorPhase = 100;
        else {
            actor->buttons = ButtonX;
            actor->behaviorPhase = 2;
        }
        break;
    FOLLOWUP_STEP(2, 2, 95, 30);
    END_CHAIN(4, 3);
    }
}

#define DUEL_DECISION(name, firstMiss, downThreshold)                \
    void name(Actor *actor)                                          \
    {                                                                \
        int chance = 0;                                              \
        int roll;                                                    \
        switch (actor->behaviorPhase) {                              \
        case 0:                                                      \
            WATCH_HIT();                                             \
        case 1:                                                      \
            CHOOSE_FOLLOWUP(95, firstMiss);                          \
            if (roll > chance)                                       \
                actor->behaviorPhase = 100;                          \
            else {                                                   \
                actor->buttons = ButtonX;                            \
                if (randomBelow(100) > downThreshold)                \
                    actor->buttons |= Down;                          \
                actor->behaviorPhase = 2;                            \
            }                                                        \
            break;                                                   \
        FOLLOWUP_STEP(2, 2, 95, 30);                                 \
        FOLLOWUP_STEP(4, 3, 95, 30);                                 \
        END_CHAIN(6, 4);                                             \
        }                                                            \
    }

DUEL_DECISION(choosePl20Chain, 50, 70)
DUEL_DECISION(choosePl01Chain, 30, 50)

void readBs01Followup(Actor *actor)
{
    if (actor->alertState != 8)
        return;
    if (actor->attackVariant && actor->lighting.frame > 26) {
        actor->buttons = ButtonX;
        actor->attackVariant = 0;
    }
}

void chooseBs01Chain(Actor *actor)
{
    int chance = 0;
    int roll;
    switch (actor->behaviorPhase) {
    case 0:
        WATCH_HIT();
    case 1:
        CHOOSE_FOLLOWUP(97, 70);
        if (roll > chance)
            actor->behaviorPhase = 100;
        else {
            actor->buttons = ButtonX;
            actor->behaviorPhase = 2;
        }
        break;
    FOLLOWUP_STEP(2, 2, 97, 50);
    FOLLOWUP_STEP(4, 3, 97, 50);
    FOLLOWUP_STEP(6, 4, 95, 50);
    FOLLOWUP_STEP(8, 5, 95, 50);
    END_CHAIN(10, 6);
    }
}

void readBs01Guard(Actor *actor)
{
    if (!enemyMode)
        actor->buttons = ButtonB;
}
