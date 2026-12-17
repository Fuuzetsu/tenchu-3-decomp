#pragma once

#include "boss_attacks.h"
#include "combat_decisions.h"

// Preserve the assignment even on a frame where combat is suspended.
#define CHECK_BOSS_TARGET()                                 \
    pendingDefeatSource = actor;                            \
    if (stageActors.playerEventFlags & 4)                   \
        return cmd;                                         \
    defenderFlags = actorState(actor->enemyTarget);          \
    if (defenderFlags & 0x80) {                             \
        actor->behaviorPhase = 0;                           \
        actor->behaviorTimer = 0;                           \
        return cmd;                                         \
    }

#define BOSS_ENGAGEMENT()                   \
    CHECK_BOSS_TARGET()                     \
    SAVE_VISIBLE_TARGET()                   \
    if (!canEngageTarget(actor))            \
        return cmd

// These tests can end the current phase before the next tactic roll.
#define COUNTER_INCOMING()                 \
    if (targetAttackMask(actor)) {         \
        cmd = ButtonB;                     \
        break;                             \
    }

#define TURN_BEFORE_CHOICE(aligned)                        \
    aligned = facingTarget(actor, 1.0471976f);       \
    if (!aligned) {                                 \
        turnTowardTarget(actor);                    \
        break;                                      \
    }

#define START_SIDESTEP()                                                               \
    actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;  \
    actor->behaviorPhase = 30;                                                        \
    actor->behaviorTimer = 120

#define SIDESTEP_OR_WAIT()                           \
    if (defenderFlags & 0x800000) {                  \
        if (randomBelow(100) > 60) {                 \
            cmd = 0x40000000;                        \
            break;                                   \
        }                                            \
        START_SIDESTEP();                            \
        break;                                       \
    }

// Tactic 8 picks action 35 or 36 based on distance.
#define SELECT_DISTANCE_ACTION()                  \
    if (action == 8) {                            \
        if (actor->targetDistance > 200.0f)       \
            actor->queuedInput = 0x100;           \
        else                                      \
            actor->queuedInput = 0x200;           \
    }

// Phase 42 can run on the same tick that phase 41 releases.
#define BOSS_FOLLOWUP(mask)                         \
    case 41:                                        \
        if (actor->flags & 32)                      \
            break;                                  \
        ++actor->behaviorPhase;                     \
    case 42:                                        \
        if (actor->flags & AnimationBlending)       \
            break;                                  \
        FACE_OPPONENT();                            \
        actor->queuedInput = mask;                  \
        actor->behaviorPhase = 10;                  \
        break

#define DEFEND_DURING_MOVE(range)                                        \
    turnTowardTarget(actor);                                             \
    if (actor->behaviorTimer-- > 0) {                                    \
        if (actor->targetDistance < 200.0f)                              \
            cmd = Down;                                                  \
        else                                                             \
            cmd = actor->behaviorInput;                                  \
        if (actor->targetDistance < range && targetAttackMask(actor)) {   \
            if (randomBelow(100) < 70)                                   \
                cmd = ButtonB;                                           \
            else                                                         \
                actor->queuedInput = 0x20000;                            \
            break;                                                       \
        }                                                                \
    } else {                                                             \
        actor->behaviorPhase = 0;                                        \
    }

// Some bosses switch between sets of weights before deciding on a move.
struct BossTacticTables {
    RangeTactics *choice, *movement, *attack;
};

#define USE_TACTICS(profile)                  \
    active.choice = &profile.choice;           \
    active.movement = &profile.movement;       \
    active.attack = &profile.attack

#define BOSS_RETREAT()                              \
    if (actor->behaviorTimer-- > 0) {                \
        cmd = retreatFromTarget(actor);              \
    } else {                                        \
        FACE_OPPONENT();                            \
        actor->behaviorPhase = 0;                   \
    }

#define EVADE_DURING_MOVE(range)                                        \
    turnTowardTarget(actor);                                            \
    if (actor->behaviorTimer-- > 0) {                                   \
        if (actor->targetDistance < 200.0f)                             \
            cmd = Down;                                                 \
        else                                                            \
            cmd = actor->behaviorInput;                                 \
        if (actor->targetDistance < range && targetAttackMask(actor)) {  \
            actor->queuedInput = 0x20000;                               \
            break;                                                      \
        }                                                               \
    } else {                                                            \
        actor->behaviorPhase = 0;                                       \
    }
