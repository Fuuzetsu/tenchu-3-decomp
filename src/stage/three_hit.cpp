#include "three_hit.h"
#include "enemy.h"
#include "linkage.h"

// A final {255, 0} window skips straight to waiting for animation end.
// BS08 and the generic guard reuse a separate window on hits 2 and 3.
DATA_SECTION AttackWindow bs08GuardFirst = {28, 50, 2};
DATA_SECTION AttackWindow bs08GuardLater = {35, 46, 2};
DATA_SECTION AttackWindow guardFirst = {30, 40, 2};
DATA_SECTION AttackWindow guardLater = {36, 49, 2};
DATA_SECTION AttackWindow bs08Windows[] = {{28, 50, 2}, {35, 46, 2}, {53, 67, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow bs21Windows[] = {{33, 52, 2}, {30, 48, 2}, {35, 60, 2}};
DATA_SECTION AttackWindow em02Type52Windows[] = {{16, 32, 2}, {24, 39, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em02Type53Windows[] = {{30, 42, 2}, {30, 40, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em04Type98Windows[] = {{16, 32, 2}, {24, 39, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em04Type99Windows[] = {{30, 42, 2}, {30, 40, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em07Windows[] = {{19, 23, 2}, {14, 19, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em29Windows[] = {{27, 35, 2}, {27, 36, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow em30Windows[] = {{21, 31, 2}, {24, 37, 2}, {255, 0, 2}};

DATA_SECTION ActorFrameEvent em07FirstHit[] = {
    {14, FrameVoice, 15, 0}, {14, FrameRandomSound, 1, 0}, {14, FrameDamage, 6, 6},
    {14, FrameBeginAttack, 0, 0xa0000}, {19, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent em07SecondHit[] = {
    {11, FrameVoice, 16, 0}, {11, FrameRandomSound, 1, 0}, {11, FrameDamage, 4, 4},
    {11, FrameBeginAttack, 0, 0x20000}, {14, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent em07ThirdHit[] = {
    {16, FrameVoice, 17, 0}, {16, FrameRandomSound, 1, 0}, {16, FrameDamage, 6, 6},
    {16, FrameBeginAttack, 0, 0x80000}, {22, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

int tryPlayerChainAction(Actor *actor)
{
    if (!isPlayerActor(actor))
        return 0;
    return tryChainAction(actor);
}

void readPlayerChainAction(Actor *actor)
{
    if (isPlayerActor(actor))
        tryChainAction(actor);
}

// The first reader handles the remaining frames of this swing. The
// second is installed when the queued animation actually starts.
#define CHAIN_READER(name, check, clip, current, next, phaseId, windows) \
    void name(Actor *actor) {                                            \
        if (!check(actor) && (actor->recentButtons & ButtonX)) {         \
            actor->attack.animation = clip;                             \
            actor->attack.readInput = current;                          \
            actor->attack.nextInput = next;                             \
            actor->attack.nextPhase = phaseId;                          \
            actor->attack.followup = ChainContinue;                     \
            actor->attack.nextWindow = &windows[phaseId - 1];           \
        }                                                               \
    }

CHAIN_READER(bs08Third, tryChainButtons, 127, pollChainButtons, readChainButtons, 3, bs08Windows)
CHAIN_READER(bs08Second, tryChainButtons, 126, pollChainButtons, bs08Third, 2, bs08Windows)
CHAIN_READER(bs21GuardThird, tryQueuedChain, 118, pollChainButtons, readChainButtons, 3, bs21Windows)
CHAIN_READER(bs21GuardSecond, tryQueuedChain, 117, pollChainButtons, bs21GuardThird, 2, bs21Windows)
CHAIN_READER(bs21Third, tryChainAction, 118, pollChainAction, readQueuedChain, 3, bs21Windows)
CHAIN_READER(bs21Second, tryChainAction, 117, pollChainAction, bs21Third, 2, bs21Windows)
CHAIN_READER(em04Type98Third, tryPlayerChainAction, 120, readPlayerChainAction, idleActor, 3, em04Type98Windows)
CHAIN_READER(em04Type98Second, tryPlayerChainAction, 118, idleActor, em04Type98Third, 2, em04Type98Windows)
CHAIN_READER(em29Third, tryChainButtons, 118, pollChainButtons, readChainButtons, 3, em29Windows)
CHAIN_READER(em29Second, tryChainButtons, 117, pollChainButtons, em29Third, 2, em29Windows)
CHAIN_READER(em30Third, tryChainButtons, 118, pollChainButtons, readChainButtons, 3, em30Windows)
CHAIN_READER(em30Second, tryChainButtons, 117, pollChainButtons, em30Third, 2, em30Windows)

void em04Type99Third(Actor *actor)
{
    if (!tryPlayerChainAction(actor) && (actor->recentButtons & ButtonX)) {
        actor->attack.animation = 118;
        actor->attack.readInput = idleActor;
        actor->attack.nextInput = idleActor;
        actor->attack.extraAnimation = 0;
        actor->attack.nextPhase = 3;
        actor->attack.followup = ChainContinue;
        actor->attack.nextWindow = &em04Type99Windows[2];
    }
}

CHAIN_READER(em04Type99Second, tryPlayerChainAction, 117, idleActor, em04Type99Third, 2, em04Type99Windows)

#define QUEUE_SECOND(name, input, clip, next, windowPtr) \
    void name(Actor *actor) {                            \
        if (actor->input & ButtonX) {                    \
            actor->attack.animation = clip;              \
            actor->attack.readInput = idleActor;         \
            actor->attack.nextInput = next;              \
            actor->attack.nextPhase = 2;                 \
            actor->attack.followup = ChainContinue;      \
            actor->attack.nextWindow = windowPtr;        \
        }                                                \
    }

#define QUEUE_THIRD(name, input, clip, windowPtr)       \
    void name(Actor *actor) {                            \
        if (actor->input & ButtonX) {                    \
            actor->attack.animation = clip;              \
            actor->attack.nextInput = idleActor;         \
            actor->attack.nextPhase = 3;                 \
            actor->attack.followup = ChainContinue;      \
            actor->attack.nextWindow = windowPtr;        \
        }                                                \
    }

QUEUE_THIRD(bs08GuardThird, recentButtons, 118, &bs08GuardLater)
QUEUE_SECOND(bs08GuardSecond, recentButtons, 117, bs08GuardThird, &bs08GuardLater)
QUEUE_THIRD(guardThird, recentButtons, 118, &guardLater)
QUEUE_SECOND(guardSecond, recentButtons, 117, guardThird, &guardLater)
QUEUE_THIRD(em02Type52Third, recentButtons, 120, &em02Type52Windows[2])
QUEUE_SECOND(em02Type52Second, recentButtons, 118, em02Type52Third, &em02Type52Windows[1])
QUEUE_THIRD(em07Third, pressedButtons, 118, &em07Windows[2])
QUEUE_SECOND(em07Second, pressedButtons, 117, em07Third, &em07Windows[1])

void em02Type53Third(Actor *actor)
{
    if (actor->recentButtons & ButtonX) {
        actor->attack.animation = 118;
        actor->attack.readInput = idleActor;
        actor->attack.nextInput = idleActor;
        actor->attack.extraAnimation = 0;
        actor->attack.nextPhase = 3;
        actor->attack.followup = ChainContinue;
        actor->attack.nextWindow = &em02Type53Windows[2];
    }
}

QUEUE_SECOND(em02Type53Second, recentButtons, 117, em02Type53Third, &em02Type53Windows[1])

#define BEGIN_CHAIN(clip, reader, windowPtr)        \
    actor->attack.animation = clip;                 \
    actor->attack.readInput = reader;               \
    actor->attack.nextWindow = windowPtr

#define RESET_CHAIN(rate)                                     \
    actor->attack.counters[3] = 0;                            \
    actor->attack.counters[2] = 0;                            \
    actor->attack.counters[1] = 0;                            \
    actor->attack.counters[0] = 0;                            \
    actor->attack.delay = 0;                                 \
    actor->attack.autoAim = 1;                               \
    actor->attack.holdTime = 0;                              \
    actor->attack.blend = rate

#define GUARD_CHAIN(name, reader, windowPtr, rate, step) \
    void name(Actor *actor) {                            \
        switch (actor->phase) {                          \
        case 0:                                          \
            BEGIN_CHAIN(116, reader, windowPtr);          \
            actor->attack.window = windowPtr;            \
            RESET_CHAIN(rate);                           \
            actor->events = actor->type->eventLists[8];  \
            break;                                       \
        case 2:                                          \
            actor->events = actor->type->eventLists[9];  \
            break;                                       \
        case 3:                                          \
            actor->events = actor->type->eventLists[10]; \
        }                                                \
        playFrameEvents(actor, actor->events);           \
        step(actor);                                     \
    }

GUARD_CHAIN(bs08GuardCombo, bs08GuardSecond, &bs08GuardFirst, 0, stepGuardChain)
GUARD_CHAIN(basicGuardCombo, guardSecond, &guardFirst, 0, stepGuardChain)
GUARD_CHAIN(em02Type53Combo, em02Type53Second, em02Type53Windows, 0, stepGuardChain)
GUARD_CHAIN(bs21GuardCombo, bs21GuardSecond, bs21Windows, 8, stepGuardChain)
GUARD_CHAIN(bs21Combo, bs21Second, bs21Windows, 8, stepAttackChain)

#define THREE_HIT_CHAIN(name, reader, windows, rate)     \
    void name(Actor *actor) {                            \
        switch (actor->phase) {                          \
        case 0:                                          \
            BEGIN_CHAIN(116, reader, windows);            \
            RESET_CHAIN(rate);                           \
            actor->events = actor->type->eventLists[8];  \
            break;                                       \
        case 2:                                          \
            actor->events = actor->type->eventLists[9];  \
            break;                                       \
        case 3:                                          \
            actor->events = actor->type->eventLists[10]; \
        }                                                \
        playFrameEvents(actor, actor->events);           \
        stepAttackChain(actor);                          \
    }

THREE_HIT_CHAIN(em02Type52Combo, em02Type52Second, em02Type52Windows, 0)
THREE_HIT_CHAIN(em04Type98Combo, em04Type98Second, em04Type98Windows, 0)
THREE_HIT_CHAIN(em04Type99Combo, em04Type99Second, em04Type99Windows, 0)
THREE_HIT_CHAIN(em29Combo, em29Second, em29Windows, 8)
THREE_HIT_CHAIN(em30Combo, em30Second, em30Windows, 8)

void em07Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_CHAIN(116, em07Second, em07Windows);
        RESET_CHAIN(0);
        actor->events = em07FirstHit;
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        break;
    case 2:
        actor->events = em07SecondHit;
        break;
    case 3:
        actor->events = em07ThirdHit;
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

void bs08Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_CHAIN(125, bs08Second, bs08Windows);
        RESET_CHAIN(8);
        actor->events = actor->type->eventLists[8];
        break;
    case 2:
        actor->events = actor->type->eventLists[9];
        break;
    case 3:
        actor->events = actor->type->eventLists[10];
        break;
    case 4:
        actor->events = actor->type->eventLists[11];
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}
