#include "actor_movement.h"
#include "civilian.h"
#include "guard_stance.h"
#include "item_use.h"
#include "player_motion.h"
#include "revival.h"
#include "stage_ripple.h"

#define TURN_FROM_IDLE(direction, sideStep, turn, result)    \
    if (actor->buttons & direction) {                       \
        if (isPlayerActor(actor)) {                         \
            if (actor->buttons & ButtonB) {                 \
                setActorAction(actor, sideStep);            \
                return result;                              \
            }                                               \
            actor->stanceTime = 0;                          \
            setActorAction(actor, turn);                    \
            return result;                                  \
        }                                                   \
        actor->stanceTime = 0;                              \
        setActorAction(actor, turn);                        \
        return result;                                      \
    }

int tryStandMovement(Actor *actor)
{
    if (actor->buttons & Up) {
        setActorAction(actor, 5);
        return 1;
    }
    TURN_FROM_IDLE(Left, 6, 9, 1)
    TURN_FROM_IDLE(Right, 7, 10, 1)
    if (actor->buttons & Down) {
        setActorAction(actor, 1);
        return 1;
    }
    if (actor->buttons & LeftTrigger) {
        if (!tryWallCling(actor, 0, actor->lighting.rotation.y)) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
        }
        return 1;
    }
    if ((actor->recentButtons & ButtonY) && useActorItem(actor))
        return 1;
    return 0;
}

int tryStandInput(Actor *actor)
{
    if (tryGuardAttack(actor))
        return 1;
    if (tryDirectionalJump(actor))
        return 1;
    if (tryStandMovement(actor))
        return 1;
    return 0;
}

#define FOOT_RIPPLE(name, active, time, joint)              \
    void name(Actor *actor)                                \
    {                                                      \
        IdleRipples *ripples = &actor->ripples;               \
        Vec4 foot;                                     \
        switch (ripples->active) {                            \
        default:                                           \
            ripples->active = 1;                              \
            ripples->time = randomBelow(30) + 80;             \
            break;                                         \
        case 1:                                            \
            if (ripples->time-- < 0) {                        \
                if (!actor->viewType) {                    \
                    jointPosition(&foot, &actor->lighting, joint); \
                    createStageRipple(&foot);          \
                }                                          \
                ripples->active = 0;                          \
            }                                              \
        }                                                  \
    }

FOOT_RIPPLE(idleRipple24, active24, time24, 24)
FOOT_RIPPLE(idleRipple29, active29, time29, 29)

void standByAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0;
        resetActionState(actor);
        actor->ripples.active24 = 0;
        actor->ripples.active29 = 0;
        ++actor->phase;
        break;
    case 1:
        if (isPlayerActor(actor)) {
            idleRipple24(actor);
            idleRipple29(actor);
        }
        if (actor->phaseFrame++ > 360) {
            playActorAnimation(actor, 1, 8);
            ++actor->phase;
            actor->attack.readInput = 0;
        }
        break;
    case 2:
        if (isPlayerActor(actor))
            playFrameEvents(actor, idleShiftEvents);
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 0, 8);
            actor->phase = 1;
            actor->phaseFrame = 0;
        }
    }
    TURN_FROM_IDLE(Left, 6, 9, )
    TURN_FROM_IDLE(Right, 7, 10, )
    if (!(actor->flags & AnimationBlending))
        tryStandInput(actor);
}
