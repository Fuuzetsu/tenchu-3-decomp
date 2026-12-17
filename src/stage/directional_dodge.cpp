#include "actor_contact.h"
#include "player_motion.h"

void stepDirectionalDodge(Actor *actor, int clip)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        if (actor->lighting.modelId == 17)
            actor->flags |= ActorInEvent;
        playActorAnimation(actor, clip, 0);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->events);
        if (actor->lighting.frame >= 10)
            actor->flags &= ~ActorInEvent;
        if (actor->lighting.frame >= 23) {
            actor->flags &= ~32;
            if (tryStandInput(actor))
                break;
        }
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, actor->landingBlend);
    }
}

void directionalStepForward(Actor *actor)
{
    EvasionMotion *evasion = &actor->dodge;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->landingBlend = 22;
        evasion->speed = 12.0f;
        break;
    case 1:
        actor->events = stepForwardEvents;
        if (actor->lighting.frame < 25) {
            addActorMovement(actor, actor->lighting.rotation.y, evasion->speed);
            evasion->speed *= 0.96f;
        }
    }
    stepDirectionalDodge(actor, 16);
    if (actor->queuedInput & 0x100) {
        if (actor->buttons & Up)
            setActorAction(actor, 35);
    } else if (actor->queuedInput & 2) {
        if (actor->buttons & Up)
            setActorAction(actor, 59);
    }
}

void directionalStepRight(Actor *actor)
{
    EvasionMotion *evasion = &actor->dodge;
    float angle;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->landingBlend = 24;
        evasion->speed = 12.0f;
        break;
    case 1:
        turnToLockTarget(actor, 0.20943952f);
        actor->events = stepRightEvents;
        if (actor->lighting.frame < 25) {
            angle = turnHeading(actor->lighting.rotation.y, -1.5707964f);
            addActorMovement(actor, angle, evasion->speed);
            evasion->speed *= 0.96f;
        }
    }
    stepDirectionalDodge(actor, 18);
}

void directionalStepLeft(Actor *actor)
{
    EvasionMotion *evasion = &actor->dodge;
    float angle;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->landingBlend = 25;
        evasion->speed = 12.0f;
        break;
    case 1:
        turnToLockTarget(actor, 0.20943952f);
        actor->events = stepLeftEvents;
        if (actor->lighting.frame < 25) {
            angle = turnHeading(actor->lighting.rotation.y, 1.5707964f);
            addActorMovement(actor, angle, evasion->speed);
            evasion->speed *= 0.96f;
        }
    }
    stepDirectionalDodge(actor, 19);
}

void directionalStepBack(Actor *actor)
{
    EvasionMotion *evasion = &actor->dodge;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->landingBlend = 23;
        evasion->speed = -12.0f;
        break;
    case 1:
        actor->events = stepBackEvents;
        if (actor->lighting.frame < 25) {
            addActorMovement(actor, actor->lighting.rotation.y, evasion->speed);
            evasion->speed *= 0.96f;
        }
    }
    stepDirectionalDodge(actor, 17);
    if (actor->queuedInput & 1) {
        if (actor->buttons & Down)
            setActorAction(actor, 58);
    } else if (actor->queuedInput & 4) {
        setActorAction(actor, 57);
    }
}
