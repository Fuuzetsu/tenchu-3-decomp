#include "actor_contact.h"
#include "body_list.h"
#include "enemy.h"
#include "item_actions.h"
#include "item_use.h"
#include "screen.h"

int grabCanBeReversed(Actor *actor)
{
    if ((actionItem(actor) == 10003 || actionItem(actor) == 10058) && actor->phase >= 1)
        return !actor->interactionItem ? 1 : actor->interactionItem->flags & 0x10000;
    if (actor->animation == 70 || actor->animation == 72 || actor->animation == 80)
        return 1;
    return 0;
}

void beginGrabbedAction(Actor *target, Actor *attacker)
{
    Actor *owner = attacker;
    target->updateAction = owner->type->actions[77];
    target->action = 77;
    target->phase = 0;
    target->phaseFrame = 0;
    target->sharedAnimations = owner->animations;
    target->grabPartner = attacker;
    target->shotTarget = attacker;
    target->lastAttacker = attacker;
    target->stateFlags = 0x4000000;
    target->combatFlags |= 64;
    target->flags |= 0x2400;
    target->flags &= ~64;
    if (target->lighting.modelId != 15)
        setAttachmentVisibility(&target->lighting, 1, 0);
    setActorBehavior(target, 6);
}

int cannotGrab(Actor *target)
{
    if (target->health < 1)
        return 1;
    if (inStage9FinalPhase(target))
        return 1;
    if (target->stateFlags & 0x24689ac4)
        return 1;
    if (target->flags & AttackActive)
        return 1;
    if (target->grabGrace > 0)
        return 1;
    if (target->flags & GuardActive)
        return 1;
    if (target->combatFlags & OutsideActiveArea)
        return 1;
    if (target->flags & ActorInEvent)
        return 1;
    return 0;
}

#define GRAB_OTHER_PLAYER()                                                    \
    if ((gameFlags & SplitScreen) && !grab) {                                  \
        count = 1;                                                             \
        bodies = !actor->playerIndex ? &playerBodies[1] : &playerBodies[0];      \
        grab = grabStandingActor(actor, bodies, count);                         \
    }

#define GRAB_PLAYERS()                                         \
    count = gameFlags & SplitScreen ? 2 : 1;              \
    bodies = playerBodies;                                      \
    grab = grabStandingActor(actor, bodies, count)

int tryGrabActor(Actor *actor)
{
    int count;
    CollisionBody **bodies;
    int grab = 0;
    if (hasActorAction(actor, 76)) {
        if (isPlayerActor(actor)) {
            count = actorBodyCount;
            bodies = actorBodies;
            grab = grabStandingActor(actor, bodies, count);
            GRAB_OTHER_PLAYER()
        } else {
            GRAB_PLAYERS();
        }
    }
    return grab;
}

int tryRunningGrab(Actor *actor, int force)
{
    int count;
    CollisionBody **bodies;
    float angle;
    int grab = 0;
    if (!force) {
        if (actor->stickSpeed < 2)
            return grab;
        angle = absoluteValue(wrapAngle(actor->stickHeading - actor->lighting.rotation.y));
        if (angle > 0.34906587f)
            return grab;
    }
    if (isPlayerActor(actor)) {
        if (stageActors.alertLevel == 8) {
            count = actorBodyCount;
            bodies = actorBodies;
            grab = grabStandingActor(actor, bodies, count);
        }
        GRAB_OTHER_PLAYER()
    } else {
        GRAB_PLAYERS();
    }
    return grab;
}

int tryDragBody(Actor *actor, int unused)
{
    int count;
    float *squared;
    Actor **bodies;
    int grab = 0;
    if (hasActorAction(actor, 100)) {
        count = findFallenActors(&bodies, &squared, actor, 3600);
        grab = grabFallenActor(actor, bodies, count, squared);
    }
    return grab;
}
