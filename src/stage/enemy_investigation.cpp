#include "enemy_behavior.h"
#include "model_draw.h"
#include "screen.h"

// Ground face 0x80 has a shorter timeout than a blocking wall.
// Test the previous count, including the extra frame at the limit.
#define FLOOR_TIMEOUT (gameFlags & Timing50Hz ? 50 : 60)
#define WALL_TIMEOUT (gameFlags & Timing50Hz ? 75 : 90)

#define ABANDON_SEARCH(flag)                                    \
    actor->blockedFrames = 0;                                   \
    actor->combatFlags |= RecoverMovement;                      \
    actor->combatFlags &= ~flag;                                \
    actor->recoveryFrames = gameFlags & Timing50Hz ? 25 : 30

#define STEER_TO(point)                                                      \
    heading = headingTo(point, &actor->position);                             \
    if (absoluteValue(actor->lighting.rotation.y - heading) > 0.08726647f) {   \
        if (turnInput(actor, heading) & Right)                               \
            buttons |= Right;                                                \
        else                                                                 \
            buttons |= Left;                                                 \
    }

#define ANSWER_ALERT(flag)                                                        \
    if (stageActors.alertLevel == 8 && actor->targetDistance < 2000.0f) {          \
        buttons = LeftThumb;                                                      \
        if (actor->combatFlags & TargetVisible) {                                 \
            actor->alertState = 8;                                                \
            actor->combatFlags &= ~HasSearchPoint;                                 \
        } else {                                                                  \
            actor->alertState = 2;                                                \
        }                                                                         \
        actor->behaviorTimer = 0;                                                 \
        actor->behaviorPhase = 0;                                                 \
        actor->combatFlags &= ~flag;                                              \
    } else if (actor->combatFlags & TargetVisible) {                              \
        actor->alertState = 4;                                                    \
        actor->combatFlags &= ~flag;                                              \
        actor->behaviorPhase = 0;                                                 \
    }

#define CONTACT_DURING_SEARCH()                                    \
    if (actor->combatFlags & PlayerContact) {                       \
        turnTowardTarget(actor);                                   \
        actor->alertRange = 500.0f;                                \
        actor->alertState = 8;                                     \
        actor->combatFlags &= ~HasSearchPoint;                      \
        buttons = LeftThumb;                                       \
        actor->behaviorPhase = 0;                                  \
        actor->combatFlags &= ~FoundFallen;                        \
        return buttons;                                            \
    }

unsigned investigateObject(Actor *actor)
{
    unsigned buttons = 0;
    float dist = 0.0f;
    float heading = 0.0f;
    if (actor->combatFlags & RestrictedGround) {
        if (actor->blockedFrames++ > FLOOR_TIMEOUT) {
            ABANDON_SEARCH(FoundObject);
        }
        return buttons;
    }
    if (actor->flags & MovementBlocked) {
        if (actor->blockedFrames++ > WALL_TIMEOUT) {
            ABANDON_SEARCH(FoundObject);
        }
    } else {
        actor->blockedFrames = 0;
    }
    if (!((actor->actorIndex + renderFrame) & 15)) {
        if (!findNearbyObject(&actor->routeTarget, actor)) {
            ABANDON_SEARCH(FoundObject);
        }
    }
    if (actor->combatFlags & FoundObject) {
        dist = horizontalDistanceSquared(&actor->routeTarget, &actor->position);
        if (dist < 1600.0f) {
            ABANDON_SEARCH(FoundObject);
        } else {
            buttons = Up;
            STEER_TO(&actor->routeTarget)
        }
    }
    if (!(actor->combatFlags & MovementChanging)) {
        if (actor->combatFlags & PlayerContact) {
            turnTowardTarget(actor);
            actor->alertRange = 500.0f;
            actor->alertState = 4;
            actor->combatFlags |= TurnOnLoss;
            actor->behaviorPhase = 0;
            actor->combatFlags &= ~FoundObject;
            return buttons;
        }
        if (stageActors.alertLevel == 8 && actor->targetDistance < 2000.0f) {
            buttons = LeftThumb;
            if (actor->combatFlags & TargetVisible) {
                actor->alertState = 8;
                actor->combatFlags &= ~HasSearchPoint;
            } else {
                actor->alertState = 2;
            }
            actor->behaviorPhase = 0;
            actor->behaviorTimer = 0;
            actor->combatFlags &= ~FoundObject;
        } else if (actor->combatFlags & TargetVisible) {
            actor->alertState = 4;
            actor->combatFlags &= ~FoundObject;
            actor->behaviorPhase = 0;
        }
    }
    return buttons;
}

unsigned returnToRoutePoint(Actor *actor)
{
    unsigned buttons = 0;
    float dist, heading;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            if (actor->flags & MovementBlocked) {
                if (actor->blockedFrames++ > WALL_TIMEOUT) {
                    ABANDON_SEARCH(ReturnToPoint);
                }
            } else {
                actor->blockedFrames = 0;
            }
            if (actor->combatFlags & ReturnToPoint) {
                dist = horizontalDistanceSquared(&actor->routeTarget, &actor->position);
                if (dist < 1600.0f) {
                    buttons = 0x8000000;
                    ++actor->behaviorPhase;
                } else {
                    buttons = Up;
                    STEER_TO(&actor->routeTarget)
                }
            }
            break;
        case 1:
            buttons = LeftThumb;
            actor->alertState = 2;
            actor->behaviorTimer = 0;
            actor->blockedFrames = 0;
            actor->behaviorPhase = 0;
            actor->combatFlags |= RecoverMovement;
            actor->combatFlags &= ~FoundFallen;
        }
    }

    // These exits clear the fallen or object bit, leaving ReturnToPoint set.
    if (!(actor->combatFlags & MovementChanging)) {
        CONTACT_DURING_SEARCH()
        ANSWER_ALERT(FoundObject)
    }
    return buttons;
}

unsigned investigateFallen(Actor *actor)
{
    unsigned buttons = 0;
    float dist, heading, delta;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->blockedFrames = 0;
            ++actor->behaviorPhase;
            break;
        case 1:
            if (actor->combatFlags & RestrictedGround) {
                if (actor->blockedFrames++ > FLOOR_TIMEOUT) {
                    ABANDON_SEARCH(FoundFallen);
                }
                break;
            }
            if (actor->flags & MovementBlocked) {
                if (actor->blockedFrames++ > WALL_TIMEOUT) {
                    if (!(actor->combatFlags & InhibitAutoJump)) {
                        delta = actor->position.y - floorHeightAhead(actor, 120.0f);
                        if (delta >= 50.0f && delta <= 340.0f) {
                            buttons = BlackButton | ButtonA | Up;
                            break;
                        }
                    }
                    ABANDON_SEARCH(FoundFallen);
                }
            } else {
                actor->blockedFrames = 0;
            }
            if (actor->combatFlags & FoundFallen) {
                dist = horizontalDistanceSquared(&actor->routeTarget, &actor->position);
                if (dist < 40000.0f) {
                    ++actor->behaviorPhase;
                } else {
                    buttons = BlackButton | Up;
                    STEER_TO(&actor->routeTarget)
                }
            }
            break;
        case 2:
            buttons = LeftThumb;
            actor->alertState = 2;
            actor->behaviorTimer = 0;
            actor->blockedFrames = 0;
            actor->behaviorPhase = 0;
            actor->combatFlags |= RecoverMovement;
            actor->combatFlags &= ~FoundFallen;
        }
    }
    CONTACT_DURING_SEARCH()
    ANSWER_ALERT(FoundFallen)
    return buttons;
}

unsigned followEnemyTarget(Actor *actor)
{
    unsigned buttons = 0;
    float dist, heading, delta;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->blockedFrames = 0;
            ++actor->behaviorPhase;
            break;
        case 1:
            if (actor->combatFlags & RestrictedGround) {
                if (actor->blockedFrames++ > FLOOR_TIMEOUT) {
                    ABANDON_SEARCH(FollowingTarget);
                }
                break;
            }
            if (actor->flags & MovementBlocked) {
                if (actor->blockedFrames++ > WALL_TIMEOUT) {
                    delta = actor->position.y - floorHeightAhead(actor, 120.0f);
                    if (!(actor->combatFlags & InhibitAutoJump) && delta >= 50.0f && delta <= 340.0f) {
                        buttons |= ButtonA;
                        break;
                    }
                    ABANDON_SEARCH(FollowingTarget);
                }
            } else {
                actor->blockedFrames = 0;
            }
            if (actor->combatFlags & FollowingTarget) {
                dist = horizontalDistanceSquared(&actor->enemyTarget->position, &actor->position);
                if (dist < 40000.0f) {
                    actor->blockedFrames = WALL_TIMEOUT;
                    ++actor->behaviorPhase;
                } else {
                    buttons = BlackButton | Up;
                    STEER_TO(&actor->enemyTarget->position)
                }
            }
            break;
        case 2:
            ++actor->behaviorPhase;
        case 3:
            if (actor->blockedFrames--)
                return buttons;
            buttons = LeftThumb;
            actor->alertState = 8;
            actor->blockedFrames = 0;
            actor->behaviorPhase = 0;
            actor->combatFlags |= RecoverMovement;
            actor->combatFlags &= ~FollowingTarget;
        }
    }
    return buttons;
}

#undef FLOOR_TIMEOUT
#undef WALL_TIMEOUT
#undef ABANDON_SEARCH
#undef STEER_TO
#undef CONTACT_DURING_SEARCH
#undef ANSWER_ALERT
