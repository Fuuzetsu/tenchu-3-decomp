#include "body_list.h"
#include "stage.h"
#include "projection.h"
#include "view.h"

void resetActorAction(Actor *actor, int rate, int alternateRate)
{
    if (actor->combatFlags & 0x8000) {
        playActorAnimation(actor, 0, alternateRate);
        setActorAction(actor, 0);
    } else {
        playActorAnimation(actor, 12, rate);
        setActorAction(actor, 3);
    }
}

void setActorAction(Actor *actor, int action)
{
    actor->updateAction = actor->type->actions[action];
    actor->previousAction = actor->action;
    actor->action = action;
    actor->phase = 0;
    actor->phaseFrame = 0;
}

void setActorAnchors(Actor *actor, int unused)
{
    Matrix4 rotation;
    if (actor->category == 5100) {
        copyVector(&actor->anchorB, &actor->lighting.position);
        applyRotationY(&rotation, &identity, actor->lighting.rotation.y);
        setProjection(&rotation);
        transformVector(&actor->anchorA, &actor->localAnchor);
        addVectorInPlace(&actor->anchorA, &actor->anchorB);
    } else {
        copyVector(&actor->anchorA, &actor->stagePosition);
        copyVector(&actor->anchorB, &actor->stagePosition);
    }
    actor->flags |= AnchorsSet;
}

void detachActor(Actor *actor)
{
    if (!(actor->flags & ActorDetached)) {
        actor->bodyType = 0;
        actor->shape = 0;
        actor->flags |= ActorDetached;
        if (actor->playerIndex < 2)
            unregisterPlayer(actor->playerIndex);
        else
            unregisterActor(actor);
    }
}

void setActorBehavior(Actor *actor, int behavior)
{
    if (actor->behavior != actor->type->behaviors[behavior]) {
        actor->behavior = actor->type->behaviors[behavior];
        actor->previousBehavior = actor->behaviorId;
        actor->behaviorId = behavior;
        actor->behaviorFrame = 0;
        actor->behaviorPhase = 0;
    }
}

void reattachActor(Actor *actor)
{
    if (actor->flags & ActorDetached) {
        actor->bodyType = 2;
        actor->shape = 0;
        actor->flags &= ~ActorDetached;
        if (actor->playerIndex < 2)
            registerPlayer(actor, actor->playerIndex);
        else
            registerActor(actor);
    }
}

void finishActorAction(Actor *actor, unsigned short action)
{
    ActionBlend *blend = &actor->actionBlends[action];
    if (actor->combatFlags & 0x8000) {
        playActorAnimation(actor, 0, blend->alternate);
        setActorAction(actor, 0);
    } else {
        playActorAnimation(actor, 12, blend->normal);
        setActorAction(actor, 3);
    }
}

void releaseActorAnchors(Actor *actor)
{
    Vec4 delta;
    if (actor->category == 5100) {
        jointPosition(&delta, &actor->lighting, 1);
        subtractVector(&delta, &delta, &actor->anchorA);
        actor->lighting.position.x = actor->anchorB.x + delta.x;
        actor->lighting.position.z = actor->anchorB.z + delta.z;
    } else {
        actor->lighting.position.x = actor->stagePosition.x;
        actor->lighting.position.z = actor->stagePosition.z;
        actor->lighting.position.y = actor->stagePosition.y;
    }
    actor->lighting.motionFlags |= 16;
    actor->flags &= ~AnchorsSet;
}

void releaseHorizontalAnchors(Actor *actor)
{
    if (actor->category == 5100) {
        releaseActorAnchors(actor);
    } else {
        actor->lighting.position.x = actor->stagePosition.x;
        actor->lighting.position.z = actor->stagePosition.z;
        actor->lighting.motionFlags |= 16;
        actor->flags &= ~AnchorsSet;
    }
}
