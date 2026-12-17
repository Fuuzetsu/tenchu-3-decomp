#include "actor_events.h"
#include "em06_actions.h"
#include "item_use.h"
#include "linkage.h"
#include "player_motion.h"

DATA_SECTION ActorFrameEvent em06AttackEvents[] = {
    {21, FrameVisibility, 1, 0}, {23, FrameRandomSound, 1, 0}, {23, FrameVoice, 15, 0},
    {24, FrameDamage, 12, 12}, {24, FrameBeginAttack, 0, 0x50000}, {70, FrameEndAttack, 0, 0},
    {70, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

#define EM06_TURN(name, side, alert, patrol, jump, offset, events, rate)            \
    void name(Actor *actor)                                                         \
    {                                                                               \
        float heading;                                                              \
        switch (actor->phase) {                                                     \
        case 0:                                                                     \
            actor->phase = playStanceAnimation(actor, alert, patrol);               \
            break;                                                                  \
        case 1:                                                                     \
        case 2:                                                                     \
            actor->combatFlags &= ~MovementChanging;                                \
            if (actor->combatFlags & AlertStance) {                                 \
                if (tryEm06Patrol(actor))                                           \
                    break;                                                          \
            } else {                                                                \
                if (tryEm06Alert(actor))                                            \
                    break;                                                          \
            }                                                                       \
            if (actor->recentButtons & ButtonA) {                                   \
                setActorAction(actor, jump);                                        \
                actor->combatFlags |= MovementChanging;                             \
                return;                                                             \
            }                                                                       \
            if ((actor->buttons & Down) && (actor->combatFlags & AlertStance)) {    \
                setActorAction(actor, 2);                                           \
                actor->combatFlags |= MovementChanging;                             \
                return;                                                             \
            }                                                                       \
            if (!(actor->buttons & side)) {                                         \
                finishActorAction(actor, 26);                                       \
                actor->combatFlags |= MovementChanging;                             \
                return;                                                             \
            }                                                                       \
        }                                                                           \
        if ((actor->combatFlags & AlertStance) && (actor->buttons & BlackButton)) { \
            heading = turnHeading(actor->lighting.rotation.y, offset);              \
            addActorMovement(actor, heading, actor->type->strafeSpeed);             \
            if (actor->buttons & Up)                                                \
                addActorMovement(actor, heading, actor->type->walkSpeed);           \
            else if (actor->buttons & Down)                                         \
                addActorMovement(actor, heading, -actor->type->walkSpeed);          \
            playFrameEvents(actor, actor->type->eventLists[events]);                \
        } else {                                                                    \
            turnActor(actor, actor->type->turnRate * rate);                         \
        }                                                                           \
    }

EM06_TURN(em06TurnLeft, Left, 20, 14, 33, -1.4835299f, 5, -1.66f)
EM06_TURN(em06TurnRight, Right, 21, 15, 34, 1.4835299f, 4, 1.66f)

void em06Back(Actor *actor)
{
    actor->cameraMode = 3;
    actor->landingBlend = 28;
    if (actor->recentButtons & ButtonX) {
        if (actor->buttons & LeftTrigger)
            setActorAction(actor, 18);
        else
            setActorAction(actor, 60);
        return;
    }
    if ((actor->recentButtons & ButtonB) && tryGrabActor(actor))
        return;
    if ((actor->recentButtons & ButtonY) && useEnemyItem(actor))
        return;
    if (actor->buttons & LeftTrigger) {
        playActorAnimation(actor, 135, 4);
        setActorAction(actor, 16);
        return;
    }
    stepHeldDirection(actor, 8, Down, 8);
    addActorMovement(actor, actor->lighting.rotation.y, actor->type->lockedBackSpeed);
}

void em06Walk(Actor *actor)
{
    unsigned required;
    switch (actor->phase) {
    case 0:
        if (actor->combatFlags & AlertStance) {
            playActorAnimation(actor, 2, 8);
            actor->walk.speed = actor->type->lockedForwardSpeed;
        } else {
            playActorAnimation(actor, 13, 8);
            actor->walk.speed = actor->type->walkSpeed;
        }
        actor->walk.turn = actor->type->turnRate * 1.33f;
        actor->walk.brakingFrames = 10;
        actor->flags &= ~AnchorsSet;
        ++actor->phase;
        // Fall through to move on the first frame.
    case 1:
        if (actor->type->character >= 46 && actor->type->character <= 48 &&
            !(actor->combatFlags & AlertStance) && (actor->buttons & BlackButton)) {
            setActorAction(actor, 5);
            break;
        }
        actor->combatFlags &= ~MovementChanging;
        if (actor->combatFlags & AlertStance) {
            if (tryEm06Patrol(actor))
                break;
        } else {
            if (tryEm06Alert(actor))
                break;
        }
        if (actor->combatFlags & AlertStance)
            required = Up | BlackButton;
        else
            required = Up;
        if ((actor->buttons & required) != required) {
            if (required & BlackButton) {
                setActorAction(actor, 5);
            } else {
                if (--actor->walk.brakingFrames >= 0) {
                    actor->walk.speed -= actor->type->walkSpeed / 10.0f;
                    addActorMovement(actor, actor->lighting.rotation.y, actor->walk.speed);
                    break;
                }
                finishActorAction(actor, 67);
                actor->combatFlags |= MovementChanging;
            }
            break;
        }
        addActorMovement(actor, actor->lighting.rotation.y, actor->walk.speed);
        if (actor->buttons & Left)
            turnActor(actor, -actor->walk.turn);
        else if (actor->buttons & Right)
            turnActor(actor, actor->walk.turn);
        playFrameEvents(actor, actor->type->eventLists[actor->action == 2 ? 2 : 0]);
    }
}

void em06Run(Actor *actor)
{
    int anim;
    float factor;
    if (actor->recentButtons & ButtonX) {
        if (actor->buttons & LeftTrigger)
            setActorAction(actor, 18);
        else
            setActorAction(actor, 60);
        actor->flags &= ~0x40;
        return;
    }
    if ((actor->recentButtons & ButtonB) && tryGrabActor(actor))
        return;
    switch (actor->phase) {
    case 0:
        startForwardOffset(actor, actor->type->strideOffset, 2.0f);
        actor->postAction = advanceForwardOffset;
        actor->flags &= ~AnchorsSet;
        actor->cameraMode = 2;
        factor = 1.0f;
        actor->walk.speed = actor->type->runSpeed * factor;
        actor->walk.brakingFrames = 10;
        actor->walk.turn = actor->type->turnRate;
        if (actor->combatFlags & AlertStance) {
            playActorAnimation(actor, 6, 8);
        } else {
            anim = 7;
            playActorAnimation(actor, anim, 8);
        }
        ++actor->phase;
        actor->phaseFrame = 0;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[actor->combatFlags & AlertStance ? 1 : 17]);
        if (!(actor->buttons & Up)) {
            if (--actor->walk.brakingFrames >= 0) {
                factor = 1.0f;
                actor->walk.speed -= actor->type->runSpeed * factor / 10.0f;
                addActorMovement(actor, actor->lighting.rotation.y, actor->walk.speed);
                break;
            }
            finishActorAction(actor, 29);
            actor->flags &= ~0x40;
            break;
        }
        addActorMovement(actor, actor->lighting.rotation.y, actor->walk.speed);
        if (actor->buttons & Left)
            turnActor(actor, -actor->walk.turn);
        if (actor->buttons & Right)
            turnActor(actor, actor->walk.turn);
    }
}

void em06Attack(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        actor->stateFlags |= 0x300;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction | 64;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 116, 10);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, em06AttackEvents);
        if (hitPlayerBody(actor)) {
            endAttack(actor);
            releaseHorizontalAnchors(actor);
            playActorAnimation(actor, 23, 16);
            ++actor->phase;
        }
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        endAttack(actor);
        releaseHorizontalAnchors(actor);
        finishActorAction(actor, 60);
        actor->stateFlags &= ~0x300;
        actor->flags &= ~32;
        actor->combatFlags &= ~(InhibitPatrolAction | 64);
    }
}
