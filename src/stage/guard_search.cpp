#include "actor_events.h"
#include "enemy_responses.h"
#include "item_manager.h"
#include "screen.h"

#define END_SEARCH()                                                    \
    actor->alertState = 0;                                              \
    actor->behaviorPhase = 0;                                           \
    actor->behaviorTimer = 0;                                           \
    actor->scriptFlags &= ~CommandStarted;                              \
    actor->combatFlags &= ~(RecoverMovement | HasSearchPoint);          \
    buttons = LeftThumb

#define START_SEARCH_TIMER()                                             \
    if (actor->behaviorTimer <= 0)                                       \
        actor->behaviorTimer = gameFlags & Timing50Hz                     \
            ? (randomBelow(120) + 480) * 50 / 60 : randomBelow(120) + 480

// Phases 1 and 51 can both stop and turn. Resume the same search
// after the turn (151) and the pause that follows it (150).
#define STOP_ON_RESTRICTED_GROUND(resume)                                            \
    if ((actor->combatFlags & RestrictedGround) && actor->targetDistance >= 200.0f) { \
        actor->obstacleTimer = gameFlags & Timing50Hz ? 50 : 60;                    \
        actor->behaviorPhase = 150;                                                  \
        actor->resumeSearchPhase = resume;                                           \
        break;                                                                       \
    }

#define TURN_FROM_DROP(resume)                                         \
    if (!((actor->enemyFlags >> 1) & 1) && delta < -100.0f) {            \
        actor->behaviorInput = Right;                                   \
        actor->obstacleTimer = gameFlags & Timing50Hz ? 25 : 30;         \
        actor->behaviorPhase = 151;                                     \
        actor->resumeSearchPhase = resume;                              \
        break;                                                          \
    }

#define TURN_FROM_WALL(resume)                                      \
    actor->behaviorInput = Right;                                   \
    actor->obstacleTimer = gameFlags & Timing50Hz ? 50 : 60;         \
    actor->behaviorPhase = 151;                                     \
    actor->resumeSearchPhase = resume;                              \
    actor->blockedFrames = 0;                                       \
    break

unsigned guardSearchArea(Actor *actor)
{
    unsigned buttons = 0;
    float dist, heading, delta;
    if (itemAlertSoundActive())
        actor->behaviorTimer = 0;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        if (actor->behaviorPhase && actor->behaviorPhase != 50 &&
            actor->behaviorPhase != 100 && actor->behaviorPhase < 200) {
            if (actor->combatFlags & IgnoreTarget) {
                if (!(actor->combatFlags & MovementChanging)) {
                    playActorVoice(actor, 3);
                    END_SEARCH();
                }
                return buttons;
            }
            if (actor->combatFlags & (TargetVisible | PlayerContact)) {
                if (rankNearbyEnemy(actor)) {
                    playActorVoice(actor, 1);
                    setEnemyAlert(actor, 8);
                    actor->behaviorPhase = 0;
                    actor->behaviorTimer = 0;
                    actor->combatFlags |= TargetVisible;
                    actor->combatFlags &= ~HasSearchPoint;
                } else {
                    buttons = 0;
                    turnTowardTarget(actor);
                }
                return buttons;
            }
            if (!(missionFlags & 2) && stageActors.alertLevel != 8 && actor->behaviorTimer-- <= 0) {
                if (!(actor->combatFlags & MovementChanging)) {
                    if (!itemAlertSoundActive())
                        playActorVoice(actor, 3);
                    else
                        playActorVoice(actor, 7);
                    END_SEARCH();
                }
                return buttons;
            }
        }

        switch (actor->behaviorPhase) {
        case 0:
            START_SEARCH_TIMER();
            actor->blockedFrames = 0;
            actor->routeStep = 0;
            actor->obstacleTimer = 0;
            ++actor->behaviorPhase;
        case 1:
            if (actor->behaviorInput & Down)
                delta = actor->position.y - floorHeightAhead(actor, -120.0f);
            else
                delta = actor->position.y - floorHeightAhead(actor, 120.0f);
            STOP_ON_RESTRICTED_GROUND(1)
            TURN_FROM_DROP(1)
            if (actor->flags & MovementBlocked) {
                if (!glancingContact(actor)) {
                    if (actor->blockedFrames++ > 60) {
                        if (!(actor->enemyFlags & 1)) {
                            if (delta >= 50.0f && delta <= 110.0f) {
                                buttons |= ButtonA;
                                break;
                            }
                            TURN_FROM_WALL(1);
                        }
                        if (!(actor->combatFlags & InhibitAutoJump)) {
                            if (delta >= 50.0f && delta <= 340.0f) {
                                buttons |= ButtonA;
                                break;
                            }
                        }
                        TURN_FROM_WALL(1);
                    }
                }
            } else {
                actor->blockedFrames = 0;
            }
            if (actor->routeStep-- <= 0) {
                switch (randomBelow(6)) {
                default: actor->behaviorInput = 0; break;
                case 1: actor->behaviorInput = BlackButton | Up; break;
                case 2: actor->behaviorInput = BlackButton | Down; break;
                case 3: actor->behaviorInput = BlackButton | Up | Right; break;
                case 4: actor->behaviorInput = BlackButton | Up | Left; break;
                case 5:
                    actor->behaviorInput = 0x8000000;
                    actor->behaviorPhase = 152;
                }
                actor->routeStep = gameFlags & Timing50Hz
                    ? (randomBelow(90) + 60) * 50 / 60 : randomBelow(90) + 60;
            }
            buttons = actor->behaviorInput;
            break;
        case 2:
            actor->behaviorPhase = 1;
            break;
        case 50:
            START_SEARCH_TIMER();
            actor->routeStep = 0;
            ++actor->behaviorPhase;
        case 51:
            if (((actor->enemyFlags >> 2) & 3) > 1) {
                dist = horizontalDistanceSquared(&actor->position, &actor->homePosition);
                if (dist > actor->homeRadiusSquared) {
                    turnTowardTarget(actor);
                    return 0;
                }
            } else if (!((actor->enemyFlags >> 2) & 3)) {
                turnTowardTarget(actor);
                return 0;
            }
            if (!actor->routeStep) {
                if (horizontalDistanceSquared(&actor->routeTarget, &actor->position) < 1600.0f) {
                    actor->routeStep = 1;
                } else {
                    heading = headingTo(&actor->routeTarget, &actor->position);
                    if (turnInput(actor, heading) & Right)
                        buttons |= Right;
                    else
                        buttons |= Left;
                }
            } else {
                turnTowardTarget(actor);
            }
            if (actor->enemyTarget) {
                if (horizontalDistanceSquared(&actor->enemyTarget->position, &actor->position) > 10000.0f)
                    buttons |= Up;
                else {
                    actor->behaviorPhase = 1;
                    return 0;
                }
            } else {
                buttons |= Up;
            }
            STOP_ON_RESTRICTED_GROUND(51)
            delta = actor->position.y - floorHeightAhead(actor, 120.0f);
            TURN_FROM_DROP(51)
            if (actor->flags & MovementBlocked) {
                if (glancingContact(actor))
                    break;
                if (actor->blockedFrames++ > 60) {
                    if (!(actor->enemyFlags & 1)) {
                        if (delta >= 50.0f && delta <= 110.0f) {
                            buttons |= ButtonA;
                            break;
                        }
                        TURN_FROM_WALL(51);
                    }
                    if (!(actor->combatFlags & InhibitAutoJump)) {
                        if (delta >= 50.0f && delta <= 340.0f) {
                            if (!(buttons & Down))
                                buttons |= ButtonA;
                            break;
                        }
                    }
                    TURN_FROM_WALL(51);
                }
            } else {
                actor->blockedFrames = 0;
            }
            break;
        case 100:
            actor->behaviorPhase = 50;
            break;
        case 150:
            if (actor->obstacleTimer-- >= 0)
                buttons = 0;
            else
                actor->behaviorPhase = actor->resumeSearchPhase;
            break;
        case 151:
            if (actor->obstacleTimer-- >= 0) {
                buttons = actor->behaviorInput;
            } else {
                actor->obstacleTimer = gameFlags & Timing50Hz ? 50 : 60;
                actor->behaviorPhase = 150;
            }
            break;
        case 152:
            if (!(actor->flags & AnimationEnded))
                break;
            actor->behaviorPhase = 1;
            break;
        case 200:
            playActorAnimation(actor, 195, 0);
            ++actor->behaviorPhase;
            break;
        case 201:
            if (actor->lighting.frame == 90)
                setAttachmentVisibility(&actor->lighting, 1, 0);
            if (actor->flags & AnimationEnded) {
                playActorAnimation(actor, 0, 10);
                setActorAction(actor, 0);
                actor->combatFlags |= InhibitPatrolAction | MovementChanging;
                ++actor->behaviorPhase;
            }
            break;
        case 202:
            if (!(actor->flags & AnimationEnded))
                break;
            actor->behaviorPhase = 0;
            actor->phase = 0;
        }
    }
    return buttons;
}

#undef END_SEARCH
#undef START_SEARCH_TIMER
#undef STOP_ON_RESTRICTED_GROUND
#undef TURN_FROM_DROP
#undef TURN_FROM_WALL
