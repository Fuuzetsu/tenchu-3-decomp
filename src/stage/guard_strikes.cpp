#include "attack_selection.h"
#include "enemy.h"
#include "enemy_combo.h"

#define GUARD_READERS(name, windows)                            \
    void name##Third(Actor *actor)                              \
    {                                                          \
        if (actor->recentButtons & ButtonX) {                   \
            actor->attack.animation = 118;                     \
            actor->attack.nextInput = idleActor;               \
            actor->attack.nextPhase = 3;                       \
            actor->attack.followup = ChainContinue;            \
            actor->attack.blend = 8;                           \
            actor->attack.nextWindow = &windows[2];            \
        }                                                      \
    }                                                          \
    void name##Second(Actor *actor)                             \
    {                                                          \
        if (actor->recentButtons & ButtonX) {                   \
            actor->attack.animation = 117;                     \
            actor->attack.readInput = idleActor;               \
            actor->attack.nextInput = name##Third;             \
            actor->attack.nextPhase = 2;                       \
            actor->attack.followup = ChainContinue;            \
            actor->attack.blend = 8;                           \
            actor->attack.nextWindow = &windows[1];            \
        }                                                      \
    }

GUARD_READERS(em03, em03Windows)
GUARD_READERS(em28, em28Windows)

void em28PlayerThird(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->recentButtons & ButtonX)) {
        if (!useDirectionalAttack(actor)) {
            actor->attack.animation = 118;
            actor->attack.readInput = pollChainAction;
            actor->attack.nextInput = idleActor;
            actor->attack.nextPhase = 3;
            actor->attack.followup = ChainContinue;
            actor->attack.blend = 8;
            actor->attack.nextWindow = &em28Windows[2];
        } else {
            actor->attack.animation = 120;
            actor->attack.readInput = pollChainAction;
            actor->attack.nextInput = idleActor;
            actor->attack.nextPhase = 5;
            actor->attack.followup = ChainContinue;
            actor->attack.blend = 8;
            actor->attack.nextWindow = &em28Windows[2];
        }
    }
}

void em28PlayerSecond(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->recentButtons & ButtonX)) {
        actor->attack.animation = 117;
        actor->attack.readInput = pollChainAction;
        actor->attack.nextInput = em28PlayerThird;
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->attack.blend = 8;
        actor->attack.nextWindow = &em28Windows[1];
    }
}

void em03Combo(Actor *actor)
#include "guard_strikes.inl"

#define EM28
void em28Combo(Actor *actor)
#include "guard_strikes.inl"
#undef EM28
