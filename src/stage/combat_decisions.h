#pragma once

#include "actor_events.h"
#include "combat_tactics.h"
#include "enemy_responses.h"
#include "knockdown.h"
#include "screen.h"

// Common steps are expanded in each handler. The order matters, including
// whether a decision exits the handler or just ends the current phase.
#define SAVE_VISIBLE_TARGET()                                                  \
    if (actor->combatFlags & TargetVisible) {                                   \
        copyVector(&actor->routeTarget, &actor->enemyTarget->position);         \
        actor->combatFlags |= HasSearchPoint;                                   \
    }

// A reaction can change the phase and queue an action. These handlers
// suppress even the ButtonX return from the close-range reaction.
#define CHECK_AIM(range, options)                                                           \
    cmd = respondToTargetAim(actor, range, gameFlags & Timing50Hz ? 50 : 60, options);       \
    if (cmd)                                                                                \
        return 0

#define CHECK_RETREAT()                                \
    cmd = tryLowHealthRetreat(actor);                    \
    if (cmd)                                            \
        return cmd

#define FACE_OPPONENT()                                                               \
    actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position)

#define SELECT_MODE(profile, close, far)                                             \
    action = selectRangeTactic(actor, &profile.choice, close, far);                   \
    actor->behaviorPhase = action ? 40 : 12

#define SELECT_MOVEMENT(profile, close, far, duration)                                \
    action = selectRangeTactic(actor, &profile.movement, close, far);                 \
    startEnemyTactic(actor, action, duration)

#define FACE_AND_PRESS(button, duration)              \
    cmd = button;                                     \
    actor->behaviorPhase = 35;                        \
    actor->behaviorTimer = duration;                   \
    FACE_OPPONENT()

#define WAIT_FOR_FACING()                                \
    aligned = facingTarget(actor, 1.0471976f);            \
    if (!aligned) {                                       \
        actor->behaviorTimer = randomBelow(100) + 20;      \
        actor->behaviorPhase = 20;                        \
        actor->behaviorInput = 0;                         \
        break;                                            \
    }

#define REPEAT_ATTACK_WHILE_BUSY()                                      \
    if (!(actor->combatFlags & MovementChanging)) {                      \
        if (actor->behaviorPhase == 35) {                                 \
            if (actor->behaviorTimer-- > 0)                               \
                cmd = ButtonX;                                           \
            else                                                         \
                actor->behaviorPhase = 10;                               \
        }                                                                \
    }

// Attack option 2 or a preparatory backstep can lead to action 59.
// Wait a separate frame for each condition before sending the command.
#define DELAYED_FOLLOWUP()                      \
    case 41:                                    \
        if (actor->flags & 32)                   \
            break;                              \
        ++actor->behaviorPhase;                 \
        break;                                  \
    case 42:                                    \
        if (actor->flags & AnimationBlending)    \
            break;                              \
        FACE_OPPONENT();                        \
        actor->queuedInput = 4;                 \
        actor->behaviorPhase = 10;              \
        break

#define BACKSTEP_IF_CLOSE()                            \
    if (actor->targetDistance < 170.0f)                 \
        actor->queuedInput = 0x20000;                  \
    else                                               \
        cmd = actor->behaviorInput

#define TRACK_DURING_MOVEMENT()                                \
    if (actor->behaviorTimer-- > 0) {                          \
        BACKSTEP_IF_CLOSE();                                   \
        if (actor->combatFlags & TargetVisible)                \
            approachEnemyHeading(actor, 1.0471976f);           \
    } else {                                                   \
        actor->behaviorPhase = 10;                             \
    }

#define RESTART_OUT_OF_RANGE(distance)                                                     \
    if (actor->behaviorPhase != 20 && actor->behaviorPhase != 30 &&                         \
        actor->behaviorPhase > 5 && actor->targetDistance > distance && actor->behaviorPhase != 41) \
        actor->behaviorPhase = 0

#define PURSUE_AND_CHOOSE(profile, range, close, far)         \
    case 0:                                                  \
        actor->behaviorFrame = 0;                            \
        ++actor->behaviorPhase;                              \
    case 1:                                                  \
        cmd = pursueAsGuard(actor, 1, range);                \
        break;                                               \
    case 10:                                                 \
        WAIT_FOR_FACING()                                    \
        SELECT_MODE(profile, close, far);                     \
        break;                                               \
    case 12:                                                 \
        SELECT_MOVEMENT(profile, close, far, 30);             \
        break

#define TURN_OR_BACKSTEP()                               \
    case 20:                                             \
        TRACK_DURING_MOVEMENT()                          \
        break;                                           \
    case 30:                                             \
        if (actor->behaviorTimer-- > 0) {                 \
            BACKSTEP_IF_CLOSE();                         \
            if (actor->combatFlags & TargetVisible)       \
                turnTowardTarget(actor);                 \
        } else {                                         \
            actor->behaviorPhase = 10;                   \
        }                                                \
        break

#define ATTACK_ALTERNATIVES()                           \
    case 15: cmd = 0x40000000; break;                   \
    case 16: actor->behaviorPhase = 12; break;          \
    case 17: actor->behaviorPhase = 10
