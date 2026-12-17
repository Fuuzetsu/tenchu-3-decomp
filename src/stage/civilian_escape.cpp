#include "actor_events.h"
#include "civilian.h"
#include "knockdown.h"

enum EscapePhase {
    StartEscape = 0, ChooseResponse = 1, CloseThreat = 10,
    PauseAndFace = 20, BackAway = 30, WalkAway = 40,
    RunUntilClose = 45, RunAway = 50
};

// Both escape speeds share the same response to head-on obstacles.
// A glancing hit leaves the blocked-frame count untouched.
#define CHECK_ESCAPE_PATH()                                                        \
    if (actor->flags & MovementBlocked) {                                          \
        if (glancingContact(actor))                                               \
            break;                                                                \
        if (actor->blockedFrames++ > 30) {                                         \
            actor->blockedFrames = 0;                                             \
            if (delta > -350.0f && !(flags & 0x200)) {                            \
                actor->combatFlags |= TargetVisible;                              \
                buttons |= ButtonA;                                               \
            } else {                                                              \
                if (canSeeActor(&actor->targetDistance, actor, actor->enemyTarget, 0)) \
                    actor->combatFlags |= TargetVisible;                          \
                else                                                              \
                    actor->combatFlags &= ~TargetVisible;                         \
            }                                                                     \
        }                                                                         \
    } else {                                                                      \
        actor->blockedFrames = 0;                                                 \
    }

unsigned fleeCivilianTarget(Actor *actor)
{
    unsigned buttons = 0;
    unsigned flags = actorState(actor->enemyTarget);
    float delta; // Target height relative to the civilian, positive down.
    int choice;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        if (actor->combatFlags & TargetVisible) {
            // Keep the current target.
        } else {
            actor->behaviorPhase = StartEscape;
            actor->alertState = 2;
            actor->behaviorTimer = 0;
            return buttons;
        }
        delta = actor->enemyTarget->position.y - actor->position.y;
        switch (actor->behaviorPhase) {
        case StartEscape:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case ChooseResponse:
            if ((actor->combatFlags & TargetVisible) && actor->targetDistance < 300.0f) {
                actor->behaviorPhase = CloseThreat;
                break;
            }
            choice = randomBelow(100);
            if (choice > 80) {
                actor->behaviorTimer = randomBelow(120) + 60;
                actor->behaviorPhase = PauseAndFace;
            } else if (choice > 60) {
                actor->behaviorPhase = BackAway;
                actor->behaviorTimer = randomBelow(180) + 120;
                actor->behaviorInput = Down;
                turnTowardTarget(actor);
            } else {
                playActorVoice(actor, 4);
                actor->behaviorTimer = randomBelow(180) + 900;
                actor->behaviorPhase = RunUntilClose;
                break;
            }
            break;
        case CloseThreat:
            choice = randomBelow(100);
            if (choice > 90) {
                actor->behaviorTimer = randomBelow(120) + 60;
                actor->behaviorPhase = PauseAndFace;
            } else if (choice > 80) {
                actor->behaviorTimer = randomBelow(180) + 120;
                actor->behaviorInput = Down;
                actor->behaviorPhase = BackAway;
            } else if (choice > 70) {
                actor->behaviorTimer = randomBelow(180) + 180;
                actor->behaviorPhase = WalkAway;
            } else {
                // Injury reverses the choice between running and the held reaction.
                if (actor->maxHealth > actor->health) {
                    if (choice > 60) {
                        actor->behaviorTimer = randomBelow(180) + 600;
                        actor->behaviorPhase = RunAway;
                    } else {
                        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
                        buttons = 0x2000000;
                        actor->behaviorPhase = CloseThreat;
                    }
                } else {
                    if (choice > 60) {
                        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
                        buttons = 0x2000000;
                        actor->behaviorPhase = CloseThreat;
                    } else {
                        actor->behaviorTimer = randomBelow(180) + 600;
                        actor->behaviorPhase = RunAway;
                    }
                }
            }
            break;
        case PauseAndFace:
            if (actor->behaviorTimer-- > 0) {
                if (actor->targetDistance < 200.0f)
                    actor->behaviorPhase = CloseThreat;
                else
                    buttons = 0;
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = CloseThreat;
            }
            break;
        case BackAway:
            if (actor->behaviorTimer-- > 0) {
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 3.1415927f);
                buttons = actor->behaviorInput;
            } else {
                actor->behaviorPhase = CloseThreat;
            }
            break;
        case WalkAway:
            if (actor->behaviorTimer-- > 0) {
                turnAwayFromTarget(actor);
                buttons = Up | BlackButton;
                CHECK_ESCAPE_PATH()
            } else {
                actor->behaviorPhase = StartEscape;
            }
            break;
        case RunUntilClose:
            if (actor->targetDistance < 300.0f) {
                actor->behaviorPhase = CloseThreat;
                break;
            }
        case RunAway:
            if (actor->behaviorTimer-- > 0) {
                if (facingTarget(actor, 2.9670599f))
                    turnAwayFromTarget(actor);
                buttons = Up;
                CHECK_ESCAPE_PATH()
            } else {
                actor->behaviorPhase = StartEscape;
            }
            break;
        default:
            actor->lighting.lightScale.y = FLOAT_COMPONENT(0.0f);
        }
    }
    return buttons;
}

#undef CHECK_ESCAPE_PATH
