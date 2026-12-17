#include "civilian.h"
#include "guard_stance.h"
#include "item_use.h"
#include "player_motion.h"

void guardForwardStrike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->combatFlags |= InhibitPatrolAction;
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 115, 8);
        actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        playModelChannel(&actor->lighting, 1, 4, 1);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[7]);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playModelChannel(&actor->lighting, 0, 1, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

#define GUARD_TURN(name, side, strafe, alert, patrol, jump, offset, events, rate) \
    void name(Actor *actor)                                                      \
    {                                                                            \
        float heading;                                                           \
        switch (actor->phase) {                                                  \
        case 0:                                                                  \
            if (actor->buttons & BlackButton)                                    \
                actor->phase = playStanceAnimation(actor, strafe, strafe);        \
            else                                                                 \
                actor->phase = playStanceAnimation(actor, alert, patrol);         \
            break;                                                               \
        case 1:                                                                  \
        case 2:                                                                  \
            actor->combatFlags &= ~MovementChanging;                             \
            if (actor->combatFlags & AlertStance) {                              \
                if (tryAlertGesture(actor))                                      \
                    break;                                                       \
            } else {                                                             \
                if (tryPatrolGesture(actor))                                     \
                    break;                                                       \
            }                                                                    \
            if (actor->recentButtons & ButtonA) {                                \
                setActorAction(actor, jump);                                     \
                actor->combatFlags |= MovementChanging;                          \
                return;                                                          \
            }                                                                    \
            if (!(actor->buttons & side)) {                                      \
                finishActorAction(actor, 26);                                    \
                actor->combatFlags |= MovementChanging;                          \
                return;                                                          \
            }                                                                    \
        }                                                                        \
        if ((actor->combatFlags & AlertStance) && (actor->buttons & BlackButton)) { \
            heading = turnHeading(actor->lighting.rotation.y, offset);            \
            addActorMovement(actor, heading, actor->type->strafeSpeed);           \
            if (actor->buttons & Up)                                             \
                addActorMovement(actor, heading, actor->type->walkSpeed);         \
            else if (actor->buttons & Down)                                      \
                addActorMovement(actor, heading, -actor->type->walkSpeed);        \
            playFrameEvents(actor, actor->type->eventLists[events]);             \
        } else {                                                                 \
            turnActor(actor, actor->type->turnRate * rate);                       \
        }                                                                        \
    }

GUARD_TURN(guardTurnLeft, Left, 3, 20, 14, 33, -1.4835299f, 5, -1.66f)
GUARD_TURN(guardTurnRight, Right, 4, 21, 15, 34, 1.4835299f, 4, 1.66f)

void guardWalk(Actor *actor)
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
            if (tryAlertGesture(actor))
                break;
        } else {
            if (tryPatrolGesture(actor))
                break;
        }
        if (tryDirectionalJump(actor)) {
            actor->combatFlags |= MovementChanging;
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

void guardRun(Actor *actor)
{
    float scale;
    if (tryStrideInput(actor))
        return;
    if ((actor->recentButtons & ButtonY) && useEnemyItem(actor))
        return;
    switch (actor->phase) {
    case 0:
        startForwardOffset(actor, actor->type->strideOffset, 2.0f);
        actor->postAction = advanceForwardOffset;
        actor->flags &= ~AnchorsSet;
        actor->cameraMode = 2;
        if (actor->combatFlags & AlertStance) {
            if (actor->retreatState != 1)
                playActorAnimation(actor, 6, 8);
            else
                playActorAnimation(actor, 199, 8);
        } else {
            playActorAnimation(actor, 7, 8);
        }
        ++actor->phase;
        actor->phaseFrame = 0;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[actor->combatFlags & AlertStance ? 1 : 17]);
        if (!(actor->buttons & Up)) {
            finishActorAction(actor, 29);
            applyForwardOffset(actor, &actor->movement);
            actor->flags &= ~0x40;
            break;
        }
        scale = 1.0f;
        addActorMovement(actor, actor->lighting.rotation.y, actor->type->runSpeed * scale);
        if (actor->buttons & Left)
            turnActor(actor, -actor->type->turnRate);
        if (actor->buttons & Right)
            turnActor(actor, actor->type->turnRate);
    }
}
