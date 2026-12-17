#include "enemy_combo.h"
#include "enemy_behavior.h"
#include "knockdown.h"
#include "linkage.h"

DATA_SECTION AttackWindow em03Windows[] = {{18, 28, 2}, {13, 25, 2}, {18, 28, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em28Windows[] = {{18, 28, 2}, {13, 25, 2}, {18, 28, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em10First = {14, 19, 2};
DATA_SECTION AttackWindow em10Second = {20, 25, 2};
DATA_SECTION AttackWindow em23First = {14, 19, 2};
DATA_SECTION AttackWindow em23Second = {20, 35, 2};

// The routines also take the address of the attack state on entry.
// Only the EM29 variant reads its window through that pointer.
// The even phase watches for contact. The adjacent odd phase
// remembers it until the window opens, raising the chance to 90%.
// The original consumes another roll even on a guaranteed press.
#define DECIDE_HIT(base, window, missChance, after)                 \
    case base:                                                     \
        if (actor->contact)                                        \
            actor->behaviorPhase = base + 1;                       \
    case base + 1:                                                 \
        if (actor->lighting.frame >= (window).firstFrame) {        \
            int chance = actor->behaviorPhase == base + 1 ? 90 : missChance; \
            actor->behaviorPhase = randomBelow(100) < chance ? base + 2 : 100; \
        }                                                          \
        break;                                                     \
    case base + 2:                                                 \
        if (randomBelow(100) <= 100) {                             \
            actor->buttons = ButtonX;                              \
            actor->behaviorPhase = after;                          \
        }

#define WAIT_FOR_HIT(step, clip)                       \
        break;                                         \
    case step:                                         \
        if (actor->animation == clip)                  \
            actor->behaviorPhase = step + 1;           \
        break

#define THREE_HIT_INPUT(name, first, second, clip, miss1, miss2) \
    void name(Actor *actor)                                      \
    {                                                            \
        AttackSequence *attack = &actor->attack;                 \
        switch (actor->behaviorPhase) {                          \
            DECIDE_HIT(0, first, miss1, 3)                       \
            WAIT_FOR_HIT(3, clip);                               \
            DECIDE_HIT(4, second, miss2, 100)                    \
        }                                                        \
    }

THREE_HIT_INPUT(chooseEm02Type52Combo, em02Type52Windows[0], em02Type52Windows[1], 118, 50, 10)
THREE_HIT_INPUT(chooseEm02Type53Combo, em02Type53Windows[0], em02Type53Windows[1], 117, 50, 50)
THREE_HIT_INPUT(chooseEm04Type98Combo, em04Type98Windows[0], em04Type98Windows[1], 118, 50, 10)
THREE_HIT_INPUT(chooseEm04Type99Combo, em04Type99Windows[0], em04Type99Windows[1], 117, 10, 10)
THREE_HIT_INPUT(chooseEm10Combo, em10First, em10Second, 117, 50, 50)
THREE_HIT_INPUT(chooseEm23Combo, em23First, em23Second, 117, 50, 50)

#define FOUR_HIT_INPUT(name, windows)                 \
    void name(Actor *actor)                           \
    {                                                 \
        AttackSequence *attack = &actor->attack;      \
        turnTowardTarget(actor);                      \
        switch (actor->behaviorPhase) {               \
            DECIDE_HIT(0, windows[0], 50, 3)          \
            WAIT_FOR_HIT(3, 117);                     \
            DECIDE_HIT(4, windows[1], 10, 7)          \
            WAIT_FOR_HIT(7, 118);                     \
            DECIDE_HIT(8, windows[2], 10, 100)        \
        }                                             \
    }

FOUR_HIT_INPUT(chooseEm03Combo, em03Windows)
FOUR_HIT_INPUT(chooseEm28Combo, em28Windows)

void chooseEm07Combo(Actor *actor)
{
    switch (actor->behaviorPhase) {
    case 0:
        actor->behaviorPhase = randomBelow(3) ? 1 : 2;
        break;
    case 1:
        if (actor->lighting.motionFrame >= actor->lighting.lastFrame / 2.0f) {
            actor->buttons = ButtonX;
            actor->behaviorPhase = 2;
        }
        break;
    case 2:
        if (actor->animation == 117)
            actor->behaviorPhase = 3;
        break;
    case 3:
        actor->behaviorPhase = randomBelow(5) <= 3 ? 4 : 5;
        break;
    case 4:
        if (actor->lighting.motionFrame >= actor->lighting.lastFrame / 2.0f) {
            actor->buttons = ButtonX;
            actor->behaviorPhase = 5;
        }
    }
}

void chooseEm29Combo(Actor *actor)
{
    AttackSequence *attack = &actor->attack;
    approachEnemyHeading(actor, 1.5707964f);
    switch (actor->behaviorPhase) {
    case 0:
        actor->behaviorPhase = actor->attackVariant ? 1 : 2;
        break;
    case 1:
        if (actor->lighting.motionFrame >= attack->window->firstFrame) {
            actor->buttons = ButtonX;
            actor->behaviorPhase = 2;
        }
        break;
    case 2:
        if (actor->animation == 117)
            actor->behaviorPhase = 3;
        break;
    case 3:
        actor->behaviorPhase = actor->attackVariant == 2 ? 4 : 5;
        break;
    case 4:
        if (actor->lighting.motionFrame >= attack->window->firstFrame) {
            actor->buttons = ButtonX;
            actor->behaviorPhase = 5;
        }
    }
}
