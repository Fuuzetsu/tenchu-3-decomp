#include "actor_contact.h"
#include "actor_events.h"
#include "effect_surface.h"
#include "enemy.h"
#include "linkage.h"
#include "model.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent liftBodyEvents[] = {
    {4, FrameSound, 67}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent dragBodyEvents[] = {
    {33, FrameEffect, 1, 2}, {33, FrameFootstep, 2},
    {56, FrameEffect, 1, 3}, {56, FrameFootstep, 2},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent dropBodyEvents[] = {
    {2, FrameMaterialEffect, 999}, {14, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};

#define ONE_DEGREE 0.017453292f

// Three branches to phase seven are present but disabled in the retail build.
#define DRAG_INTERRUPTED 0

void dragBodyAction(Actor *actor)
{
    float angle, height;
    Vec4 normal;
    signed char turn;
    Actor *victim;
    int ground;
    victim = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        endAttack(actor);
        actor->flags |= 32;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 225, 4);
        ++actor->phase;
        return;
    case 1:
        playFrameEvents(actor, liftBodyEvents);
        victim = actor->grabPartner;
        if (DRAG_INTERRUPTED) {
            actor->phase = 7;
            break;
        }
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 227, 0);
            releaseActorAnchors(actor);
            ++actor->phase;
        }
        return;
    case 2:
        if (DRAG_INTERRUPTED) {
            actor->phase = 7;
            break;
        }
        if (!actor->stickSpeed || actor->stickAxes.axis[3] > 6)
            break;
        playActorAnimation(actor, 228, 0);
        actor->phase = 4;
    case 4:
        if (DRAG_INTERRUPTED) {
            actor->phase = 7;
            break;
        }
        playFrameEvents(actor, dragBodyEvents);
        if (!actor->stickSpeed || actor->stickAxes.axis[3] > 6) {
            playActorAnimation(actor, 227, 0);
            actor->phase = 2;
            break;
        }
        turn = actor->stickAxes.axis[2] - 4;
        angle = turn * ONE_DEGREE;
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + angle);
        addActorMovement(actor, actor->lighting.rotation.y, 2.8f);
        break;
    case 5:
        if (actor->lighting.frame >= 33) {
            playActorSound(48, actor);
            unpairActors(actor);
            actor->combatFlags &= ~64;
            ++actor->phase;
        }
    case 6:
        if (!(actor->flags & AnimationEnded))
            return;
        actor->phase = 7;
    case 7:
        actor->combatFlags &= ~64;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
        return;
    }
    actor->buttons |= RightTrigger;
    ground = traceEffectGround(&height, actor->lighting.position.x, actor->lighting.position.y,
                               actor->lighting.position.z, &normal);
    if (!(actor->buttons & ButtonB) || !(actor->buttons & LeftTrigger) || normal.y < 0.99f) {
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 226, 0);
        actor->phase = 5;
    }
}

int dragInterrupted(Actor *body, Actor *holder)
{
    if (holder->action != 100) {
        setActorAnchors(body, 0);
        body->lighting.motionFlags |= 1;
        playSharedAnimation(body, 230, 0);
        return 1;
    }
    return 0;
}

#define FOLLOW_HAND()                                                        \
    jointPosition(&body->lighting.position, &other->lighting, 6);             \
    body->lighting.position.y = other->lighting.position.y

void draggedBodyAction(Actor *body)
{
    int anim;
    signed char input;
    Actor *other = body->grabPartner;
    float angle;
    Model *model;
    switch (body->phase) {
    case 0:
        unregisterFallenActor(body);
        pairActors(other, body);
        FOLLOW_HAND();
        body->lighting.rotation.y = turnHeading(body->grabPartner->rotation.y, 0);
        setActorAnchors(body, 0);
        body->lighting.motionFlags |= 0x100;
        playSharedAnimation(body, 229, 3);
        body->turnGoal = 0;
        body->turned = 0;
        body->lighting.motionFlags |= 1;
        ++body->phase;
        break;
    case 1:
        if (dragInterrupted(body, other)) {
            body->phase = 5;
            break;
        }
        FOLLOW_HAND();
        body->lighting.rotation.y = turnHeading(body->grabPartner->rotation.y, 0);
        if (body->phase != other->phase) {
            playSharedAnimation(body, 231, 0);
            body->lighting.motionFlags &= ~1;
            ++body->phase;
        }
        break;
    case 2: case 3: case 4:
        if (body->phase == 4) {
            input = other->stickAxes.axis[2] - 4;
            if (!input) {
                if (body->turnGoal > 0) {
                    body->turnGoal -= ONE_DEGREE;
                    if (body->turnGoal < 0)
                        body->turnGoal = 0;
                } else {
                    body->turnGoal += ONE_DEGREE;
                    if (body->turnGoal > 0)
                        body->turnGoal = 0;
                }
            } else {
                angle = input * 0.3926991f;
                if (input > 0) {
                    if (body->turnGoal <= angle) {
                        body->turnGoal += ONE_DEGREE;
                        if (body->turnGoal < 0)
                            body->turnGoal += ONE_DEGREE;
                        if (body->turnGoal > angle)
                            body->turnGoal = angle;
                    } else {
                        body->turnGoal -= ONE_DEGREE;
                    }
                } else {
                    if (body->turnGoal >= angle) {
                        body->turnGoal -= ONE_DEGREE;
                        if (body->turnGoal > 0)
                            body->turnGoal -= ONE_DEGREE;
                        if (body->turnGoal < angle)
                            body->turnGoal = angle;
                    } else {
                        body->turnGoal += ONE_DEGREE;
                    }
                }
            }
            model = body->lighting.instance;
            model->rotateJoint(0, 0, body->turnGoal, 20);
        }
        body->lighting.rotation.y = turnHeading(body->grabPartner->rotation.y, 0);
        if (dragInterrupted(body, other)) {
            body->phase = 5;
            break;
        }
        FOLLOW_HAND();
        anim = body->animation;
        body->phase = other->phase;
        switch (other->phase) {
        case 2:
            anim = 231;
            break;
        case 4:
            anim = 232;
            body->lighting.motionFlags &= ~1;
            break;
        case 5:
            setActorAnchors(body, 41);
            anim = 230;
            body->lighting.motionFlags |= 1;
        }
        if (body->animation != anim)
            playSharedAnimation(body, anim, 0);
        break;
    case 5:
        ++body->phase;
    case 6:
        ++body->phase;
    case 7:
        body->preAction = body->postAction = idleActor;
        body->stateFlags |= 0x200;
        body->phase = 8;
        startActorDrop(body);
        break;
    case 8:
        playFrameEvents(body, dropBodyEvents);
        if (!stepActorDrop(body, 0.77f, 0.2f))
            break;
        finishActorDrop(body);
        body->phaseFrame = 0;
        ++body->phase;
    case 9:
        ++body->phase;
    case 10:
        body->areaLayer = enemyAreaLayer(&body->stagePosition, body->areaLayer);
        if (inFallZone(&body->stagePosition, body->areaLayer))
            body->combatFlags |= 0x10000000;
        setActorAction(body, body->previousAction);
        if (body->action == 23)
            body->phase = 4;
        else if (body->action == 24)
            body->phase = 1;
        body->phaseFrame = 100;
        registerFallenActor(body);
    }
}
