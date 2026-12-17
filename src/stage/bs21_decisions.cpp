#include "bs21_actions.h"
#include "enemy_behavior.h"

// The attack variant initially selects a route. Save that route in
// behaviorPhase and reuse attackVariant for the intended chain length.
// A hit latches until the next window opens and can extend the chain.
#define WATCH_HIT(stage)                                         \
    case stage:                                                  \
        actor->attack.hitPlayer = hitPlayerBody(actor);          \
        if (actor->attack.hitPlayer)                             \
            ++actor->behaviorPhase;                              \
    case stage + 1:

#define WAIT_FOR_WINDOW()                                        \
    if (actor->lighting.frame < actor->attack.nextWindow->firstFrame) \
        break

#define EXTEND_CHAIN(length, odds)                               \
    if (actor->attack.hitPlayer) {                               \
        roll = randomBelow(100);                                 \
        if (roll < odds)                                         \
            actor->attackVariant = length;                       \
    }

#define TRY_STRIKE(stage, number, input)                         \
    if (actor->attackVariant < number)                           \
        actor->behaviorPhase = 100;                              \
    else {                                                       \
        actor->buttons = input;                                  \
        actor->behaviorPhase = stage + 2;                        \
    }                                                            \
    break

#define OPEN_CHAIN(stage, length, odds, input)                   \
    WATCH_HIT(stage)                                             \
        WAIT_FOR_WINDOW();                                       \
        EXTEND_CHAIN(length, odds)                               \
        TRY_STRIKE(stage, 2, input)

#define NEXT_STRIKE(stage, number, length, input)                \
    WATCH_HIT(stage)                                             \
        if (actor->phase < number - 1)                           \
            break;                                               \
        WAIT_FOR_WINDOW();                                       \
        EXTEND_CHAIN(length, 80)                                 \
        TRY_STRIKE(stage, number, input)

#define END_CHAIN(stage, length)                                 \
    case stage:                                                  \
        if (actor->phase > length)                               \
            actor->behaviorPhase = 100;                          \
        break

// Two independent draws split actions 20, 21 and 22 in a 2:1:1 ratio.
#define QUEUE_ALTERNATE()                                        \
    roll = randomBelow(100);                                     \
    if (roll < 50)                                               \
        actor->queuedInput = 0x20000;                            \
    else {                                                       \
        roll = randomBelow(100);                                 \
        if (roll < 50)                                           \
            actor->queuedInput = 0x40000;                        \
        else                                                     \
            actor->queuedInput = 0x80000;                        \
    }

#define SECOND_HIT_CHOICE(stage, length)                         \
    WATCH_HIT(stage)                                             \
        if (actor->phase < 2)                                    \
            break;                                               \
        WAIT_FOR_WINDOW();                                       \
        if (actor->attack.hitPlayer) {                           \
            roll = randomBelow(100);                             \
            if ((actor->enemyTarget->stateFlags & 0x4000) && roll < 10) { \
                QUEUE_ALTERNATE()                                \
                actor->attackVariant = 0;                        \
            } else {                                             \
                roll = randomBelow(100);                         \
                if (roll < 80)                                   \
                    actor->attackVariant = length;               \
            }                                                    \
        }

void chooseBs21Chain(Actor *actor)
{
    int chance = 0;
    int roll;
    if (!actor->behaviorPhase) {
        actor->behaviorPhase = actor->attackVariant;
        roll = randomBelow(100);
        switch (actor->behaviorPhase) {
        case 10:
            if (roll < 15)
                actor->attackVariant = 1;
            else if (roll < 45)
                actor->attackVariant = 2;
            else if (roll < 70)
                actor->attackVariant = 3;
            else
                actor->attackVariant = 4;
            break;
        case 20:
            if (roll < 20)
                actor->attackVariant = 1;
            else if (roll < 70)
                actor->attackVariant = 2;
            else
                actor->attackVariant = 3;
            break;
        case 30:
            actor->attackVariant = 3;
        }
    }
    switch (actor->behaviorPhase) {
    OPEN_CHAIN(10, 4, 80, ButtonX);
    SECOND_HIT_CHOICE(12, 4)
        TRY_STRIKE(12, 3, ButtonX);
    WATCH_HIT(14)
        if (actor->phase < 3)
            break;
        WAIT_FOR_WINDOW();
        EXTEND_CHAIN(4, 80)
        if (actor->attackVariant < 4)
            actor->behaviorPhase = 100;
        else {
            actor->queuedInput = 2;
            actor->behaviorPhase = 16;
        }
        break;
    END_CHAIN(16, 4);

    OPEN_CHAIN(20, 3, 80, ButtonX);
    SECOND_HIT_CHOICE(22, 3)
        if (actor->attackVariant < 3)
            actor->behaviorPhase = 100;
        else {
            actor->queuedInput = 4;
            actor->behaviorPhase = 24;
        }
        break;
    END_CHAIN(24, 3);

    OPEN_CHAIN(30, 3, 80, ButtonX);
    WATCH_HIT(32)
        if (actor->phase < 2)
            break;
        WAIT_FOR_WINDOW();
        EXTEND_CHAIN(3, 80)
        if (actor->attackVariant < 3)
            actor->behaviorPhase = 100;
        else {
            QUEUE_ALTERNATE()
            actor->behaviorPhase = 34;
        }
        break;
    case 34:
        turnTowardTarget(actor);
        if (actor->phase > 3)
            actor->behaviorPhase = 100;
        break;
    case 100:
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}

void chooseBs22Chain(Actor *actor)
{
    int chance = 0;
    int roll;
    if (!actor->behaviorPhase) {
        actor->behaviorPhase = actor->attackVariant;
        roll = randomBelow(100);
        switch (actor->behaviorPhase) {
        case 10:
            if (roll < 15)
                actor->attackVariant = 1;
            else if (roll < 55)
                actor->attackVariant = 2;
            else
                actor->attackVariant = 3;
            break;
        case 20:
            if (roll < 10)
                actor->attackVariant = 1;
            else if (roll < 45)
                actor->attackVariant = 2;
            else
                actor->attackVariant = 3;
            break;
        case 30:
            if (roll < 5)
                actor->attackVariant = 1;
            else if (roll < 25)
                actor->attackVariant = 2;
            else if (roll < 55)
                actor->attackVariant = 3;
            else
                actor->attackVariant = 4;
            break;
        case 40:
            if (roll < 20)
                actor->attackVariant = 2;
            else if (roll < 50)
                actor->attackVariant = 3;
            else
                actor->attackVariant = 4;
            break;
        case 50:
            if (roll < 40)
                actor->attackVariant = 3;
            else if (roll < 55)
                actor->attackVariant = 4;
            else
                actor->attackVariant = 5;
            break;
        // Both routes fall through and end up with route 80's length.
        case 60:
            actor->attackVariant = 3;
        case 70:
            if (roll < 20)
                actor->attackVariant = 2;
            else if (roll < 40)
                actor->attackVariant = 3;
            else
                actor->attackVariant = 4;
        case 80:
            if (roll < 20)
                actor->attackVariant = 3;
            else if (roll < 60)
                actor->attackVariant = 4;
            else
                actor->attackVariant = 5;
        }
    }
    switch (actor->behaviorPhase) {
    OPEN_CHAIN(10, 3, 80, ButtonX);
    NEXT_STRIKE(12, 3, 3, ButtonX);
    END_CHAIN(14, 3);

    OPEN_CHAIN(20, 3, 80, ButtonX | Down);
    NEXT_STRIKE(22, 3, 3, ButtonX | Down);
    END_CHAIN(24, 3);

    OPEN_CHAIN(30, 4, 80, ButtonX | Down);
    NEXT_STRIKE(32, 3, 4, ButtonX);
    NEXT_STRIKE(34, 4, 4, ButtonX);
    END_CHAIN(36, 4);

    OPEN_CHAIN(40, 4, 80, ButtonX);
    NEXT_STRIKE(42, 3, 4, ButtonX);
    NEXT_STRIKE(44, 4, 4, ButtonX | Down);
    END_CHAIN(46, 4);

    OPEN_CHAIN(50, 5, 80, ButtonX);
    NEXT_STRIKE(52, 3, 5, ButtonX);
    NEXT_STRIKE(54, 4, 5, ButtonX);
    NEXT_STRIKE(56, 5, 5, ButtonX);
    END_CHAIN(58, 5);

    OPEN_CHAIN(60, 3, 80, ButtonX | Down);
    NEXT_STRIKE(62, 3, 3, ButtonX);
    END_CHAIN(64, 3);

    OPEN_CHAIN(70, 4, 80, ButtonX | Down);
    NEXT_STRIKE(72, 3, 4, ButtonX | Down);
    NEXT_STRIKE(74, 4, 4, ButtonX);
    END_CHAIN(76, 4);

    OPEN_CHAIN(80, 5, 95, ButtonX | Down);
    NEXT_STRIKE(82, 3, 5, ButtonX | Down);
    NEXT_STRIKE(84, 4, 5, ButtonX | Down);
    NEXT_STRIKE(86, 5, 5, ButtonX);
    END_CHAIN(88, 5);

    case 100:
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}
