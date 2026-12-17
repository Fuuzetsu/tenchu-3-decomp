#include "actor_movement.h"
#include "actor_terrain.h"
#include "actor_walls.h"
#include "enemy.h"
#include "item_use.h"
#include "math_api.h"
#include "screen.h"
#include "stealth.h"

#define CARRY_LIMIT (gameFlags & Timing50Hz ? 6.0f : 5.0f)

void subtractXZ(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

int tryWallCling(Actor *actor, int checkAngle, float heading)
{
    return beginWallCling(actor, checkAngle, heading);
}

int moveOnWall(Actor *actor)
{
    return followWall(actor);
}

// Only the branch that reverses the requested movement subtracts the
// applied step from the retained displacement.
#define APPLY_CARRY(axis, carry)                                           \
    if (actor->carry > 0) {                                                \
        step = actor->carry > CARRY_LIMIT ? CARRY_LIMIT : actor->carry;    \
        if (0.0f > actor->movement.axis) {                                 \
            actor->movement.axis = step;                                   \
            actor->carry -= step;                                          \
        } else if (actor->carry > actor->movement.axis) {                  \
            actor->movement.axis = actor->carry;                           \
        }                                                                  \
    } else if (0.0f > actor->carry) {                                      \
        step = -CARRY_LIMIT > actor->carry ? -CARRY_LIMIT : actor->carry;  \
        if (actor->movement.axis > 0) {                                    \
            actor->movement.axis = step;                                   \
            actor->carry -= step;                                          \
        } else if (actor->movement.axis > actor->carry) {                  \
            actor->movement.axis = actor->carry;                           \
        }                                                                  \
    }

void applyMovementCarry(Actor *actor)
{
    float step;
    if (!(actor->flags & 0x10000000))
        return;
    APPLY_CARRY(x, carryX)
    APPLY_CARRY(z, carryZ)
    if (actor->carryX == 0 && actor->carryZ == 0)
        actor->flags &= ~0x10000000;
}

int movePairedActor(Actor *actor)
{
    Actor *partner;
    if (!actor->partner)
        return 0;
    partner = actor->partner;
    if (actor->action != actor->pairedAction || partner->action != partner->pairedAction ||
        absoluteValue(partner->lighting.position.y - actor->lighting.position.y) > 60.0f) {
        unpairActors(actor);
        return 0;
    }
    actor->flags &= ~0x10000000;
    resolvePairMotion(actor);
    return 1;
}

#define LIMIT_MOVEMENT(axis, carry)                      \
    if (actor->movement.axis > s.limit) {                \
        actor->carry = actor->movement.axis - s.limit;   \
        actor->movement.axis = s.limit;                  \
        actor->flags |= 0x10000000;                      \
    } else if (-s.limit > actor->movement.axis) {        \
        actor->carry = actor->movement.axis - -s.limit;  \
        actor->movement.axis = -s.limit;                 \
        actor->flags |= 0x10000000;                      \
    } else {                                             \
        actor->carry = 0;                                \
    }

#define ADJUST_POSITION(axis)                                \
    s.difference = s.requested.axis - actor->movement.axis;  \
    actor->stagePosition.axis -= s.difference;               \
    actor->lighting.position.axis -= s.difference

#define CORRECT_AXIS(axis, carry)                                                            \
    if (s.requested.axis != actor->movement.axis) {                                          \
        if ((s.requested.axis >= 0 && 0.0f > actor->movement.axis) ||                        \
            (0.0f >= s.requested.axis && actor->movement.axis > 0)) {                        \
            LIMIT_MOVEMENT(axis, carry)                                                      \
        } else if (absoluteValue(s.requested.axis) < absoluteValue(actor->movement.axis)) {  \
            LIMIT_MOVEMENT(axis, carry)                                                      \
        }                                                                                    \
        ADJUST_POSITION(axis);                                                               \
    } else {                                                                                 \
        actor->carry = 0;                                                                    \
    }

void moveSingleActor(Actor *actor)
{
    struct {
        float limit, difference, travel;
        Vec4 start, requested;
        int contacts;
    } s;
    s.contacts = 0;
    actor->flags &= ~MovementBlocked;
    actor->changeFlags &= ~3;
    zeroVector(&actor->contactNormal);
    if (actor->attachment->id == 5 && !(actor->stateFlags & 32)) {
        actor->movement.x *= 0.8f;
        actor->movement.z *= 0.8f;
    }
    if (gameFlags & Timing50Hz)
        scaleXYZInPlace(&actor->movement, 1.2f);
    addPosition(&actor->lighting.position, &actor->movement);
    addPosition(&actor->stagePosition, &actor->movement);
    subtractXZ(&actor->movement, &actor->stagePosition, &actor->previousPosition);
    s.travel = absoluteValue(actor->movement.x) + absoluteValue(actor->movement.y) +
               absoluteValue(actor->movement.z);
    if (s.travel > 0 || (actor->flags & 0x10000000))
        actor->stateFlags |= 1;
    else {
        actor->stateFlags &= ~1;
        return;
    }
    vectorToApi((ApiVector3 *)&s.requested, &actor->movement);
    applyMovementCarry(actor);
    copyVector(&s.start, &actor->previousPosition);
    if (actor->flags & 64)
        applyForwardOffset(actor, &s.start);
    s.limit = CARRY_LIMIT;
    if (actor->stateFlags & StateOnWall) {
        if (!(actor->flags & ActorInEvent))
            s.contacts = moveOnWall(actor);
    } else if (actor->stateFlags & StateOnCeiling) {
        s.contacts = moveOnCeiling(actor);
    } else if (actor->action == 12 && isPlayerActor(actor)) {
        s.contacts = resolveCarefulStep(actor);
    } else {
        s.contacts = checkHorizontalMotion(actor, &s.start);
        if (s.contacts & AirContact) {
            s.contacts &= ~AirContact;
            s.limit = gameFlags & Timing50Hz ? 9.6f : 8.0f;
        }
    }
    if (s.requested.y != actor->movement.y) {
        ADJUST_POSITION(y);
    }
    CORRECT_AXIS(x, carryX)
    CORRECT_AXIS(z, carryZ)
    if (s.contacts & (WallX | WallZ))
        actor->flags |= MovementBlocked;
}

void moveOnTerrain(Actor *actor)
{
    if (!movePairedActor(actor))
        moveSingleActor(actor);
    checkVerticalMotion(actor);
    actor->stagePosition.w = 1;
    actor->lighting.position.w = 1;
}
