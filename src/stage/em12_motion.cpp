#include "em12_actions.h"

#define EM12_TURN(name, side, clip, blend, offset, events, rate)                   \
    void name(Actor *actor)                                                        \
    {                                                                              \
        float heading;                                                             \
        switch (actor->phase) {                                                    \
        case 0:                                                                    \
            playActorAnimation(actor, clip, 8);                                    \
            ++actor->phase;                                                        \
            break;                                                                 \
        case 1:                                                                    \
            actor->combatFlags &= ~MovementChanging;                               \
            if (actor->combatFlags & AlertStance) {                                \
                if (tryEm12Patrol(actor))                                          \
                    break;                                                         \
            } else {                                                               \
                if (tryEm12Alert(actor))                                           \
                    break;                                                         \
            }                                                                      \
            if (!(actor->buttons & side)) {                                        \
                finishActorAction(actor, blend);                                   \
                actor->combatFlags |= MovementChanging;                            \
                return;                                                            \
            }                                                                      \
        }                                                                          \
        if (actor->buttons & BlackButton) {                                        \
            heading = turnHeading(actor->lighting.rotation.y, offset);             \
            addActorMovement(actor, heading, actor->type->strafeSpeed);            \
            if (actor->buttons & Up)                                               \
                addActorMovement(actor, heading, actor->type->walkSpeed);          \
            else if (actor->buttons & Down)                                        \
                addActorMovement(actor, heading, -actor->type->walkSpeed);         \
            playFrameEvents(actor, actor->type->eventLists[events]);               \
        } else {                                                                   \
            turnActor(actor, actor->type->turnRate * rate);                        \
        }                                                                          \
    }

EM12_TURN(em12TurnLeft, Left, 20, 26, -1.4835299f, 5, -1.66f)
EM12_TURN(em12TurnRight, Right, 21, 27, 1.4835299f, 4, 1.66f)

void em12Walk(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        playActorAnimation(actor, 2, 8);
        if (actor->combatFlags & AlertStance) {
            actor->walk.speed = actor->type->walkSpeed;
            actor->walk.turn = 0.02617994f;
        } else {
            actor->walk.speed = actor->type->walkSpeed * 0.8f;
            actor->walk.turn = 0.020943953f;
        }
        actor->flags &= ~AnchorsSet;
        ++actor->phase;
    case 1:
        actor->combatFlags &= ~MovementChanging;
        if (actor->combatFlags & AlertStance) {
            if (tryEm12Patrol(actor))
                break;
        } else {
            if (tryEm12Alert(actor))
                break;
        }
        if (!(actor->buttons & Up)) {
            finishActorAction(actor, 67);
            actor->combatFlags |= MovementChanging;
            break;
        }
        addActorMovement(actor, actor->lighting.rotation.y, actor->walk.speed);
        if (actor->buttons & Left)
            turnActor(actor, -actor->walk.turn);
        else if (actor->buttons & Right)
            turnActor(actor, actor->walk.turn);
        playFrameEvents(actor, actor->type->eventLists[0]);
    }
}

void em12Run(Actor *actor)
{
    float scale;
    if (actor->recentButtons & ButtonX) {
        setActorAction(actor, 60);
        actor->flags &= ~64;
        return;
    }
    switch (actor->phase) {
    case 0:
        actor->flags &= ~AnchorsSet;
        actor->cameraMode = 2;
        playActorAnimation(actor, 6, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[1]);
        if (!(actor->buttons & Up)) {
            finishActorAction(actor, 29);
            break;
        }
        scale = 1.0f;
        addActorMovement(actor, actor->lighting.rotation.y, actor->type->runSpeed * scale);
        if (actor->buttons & Left)
            turnActor(actor, -actor->type->turnRate);
        else if (actor->buttons & Right)
            turnActor(actor, actor->type->turnRate);
    }
}
