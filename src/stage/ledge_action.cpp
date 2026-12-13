#include "actor_events.h"
#include "enemy.h"
#include "item_use.h"
#include "ledge.h"
#include "linkage.h"
#include "stage_maps.h"

DATA_SECTION ActorFrameEvent ledgeGrabEvents[] = {
    {1, FrameEffect, 2, 15}, {3, FrameEffect, 2, 19}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ledgeClimbEvents[] = {
    {52, FrameEffect, 4, 1}, {52, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void hangLedgeAction(Actor *actor)
{
    int slideAnimations[2];
    unsigned direction[2];
    float angles[2], move;
    slideAnimations[0] = 58;
    slideAnimations[1] = 59;
    direction[0] = Left;
    direction[1] = Right;
    angles[0] = -1.5707964f;
    angles[1] = 1.5707964f;
    if (actor->preAction == idleActor && actor->phase >= 1)
        turnAlongLedge(actor);

    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 3);
        actor->flags &= ~0x100;
        playActorSound(14, actor);
        if (actor->flags & 0x400000)
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->cameraMode = 18;
        actor->flags |= 0x20;
        actor->lighting.motionFlags &= ~1;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->combatFlags |= 8;
        if (actor->lighting.rotation.x != 0.0f) {
            actor->turnGoal = actor->lighting.rotation.x;
            actor->turnStep = 0.34906587f;
            actor->preAction = levelGrapplePitch;
        }
        startForwardOffset(actor, -(actor->type->ledgeInset), -(actor->type->ledgeInset));
        actor->postAction = advanceForwardOffset;
        beginLedgeAlignment(actor);
        setActorAnchors(actor, 0);
        if (actor->flags & 0x200000) {
            playActorAnimation(actor, 61, 6);
            actor->stateFlags &= ~32;
            actor->flags &= ~0x200000;
            actor->phase = 1;
        } else {
            playActorAnimation(actor, 62, actor->flags & 0x400000 ? 0 : 4);
            actor->phase = 2;
        }
        actor->stateFlags = 4;
        actor->flags &= ~0x562000;
        actor->stateFlags |= 0x200;
        actor->flags |= 0x2000000;
        actor->ledge.aligned = 0;
        actor->ledge.releaseDelay = 22;
        actor->ledge.canRelease = !isPlayerActor(actor);
        actor->events = ledgeGrabEvents;
        break;
    case 1:
        if (!actor->ledge.aligned)
            alignWithLedge(actor);
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 62, 0);
            ++actor->phase;
        }
        break;
    case 2:
        actor->flags &= ~0x80000;
        actor->alignTime = 8;
        ++actor->phase;
        // Fall through to the first alignment step.
    case 3:
        if (!actor->ledge.aligned)
            alignWithLedge(actor);
        --actor->alignTime;
        if (actor->alignTime < 0) {
            actor->lighting.rotation.y = actor->ledge.heading;
            actor->ledge.aligned = 1;
            actor->events = 0;
            ++actor->phase;
        }
        if (actor->events)
            playFrameEvents(actor, actor->events);
        break;
    case 4:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 57, 0);
            ++actor->phase;
        }
        // Input is already active during the transition to the idle hang.
    case 5: case 6:
        if (actor->ledge.canRelease && (actor->buttons & Up)) {
            if (canClimbLedge(actor))
                actor->phase = 10;
            break;
        }
        if (actor->ledge.canRelease && (actor->buttons & Down)) {
            setActorAction(actor, 27);
            break;
        }
        if (actor->buttons & Left) {
            actor->flags |= 0x80010;
            actor->cameraMode = 19;
            actor->phase = 7;
            actor->phaseFrame = 0;
            actor->ledge.blockedSides &= ~2;
            break;
        }
        if (actor->buttons & Right) {
            actor->flags |= 0x80010;
            actor->cameraMode = 20;
            actor->phase = 7;
            actor->phaseFrame = 1;
            actor->ledge.blockedSides &= ~1;
            break;
        }
        break;
    case 7:
        playActorAnimation(actor, slideAnimations[actor->phaseFrame], 8);
        ++actor->phase;
        break;
    case 8:
        if (actor->lighting.frame >= 23) {
            playActorSound(14, actor);
            actor->phase = 9;
        }
    case 9:
        if (!(actor->buttons & direction[actor->phaseFrame])) {
            playActorAnimation(actor, 62, 8);
            actor->cameraMode = 18;
            actor->phase = 2;
            actor->ledge.canRelease = 1;
            return;
        }
        if (actor->ledge.blockedSides != actor->phaseFrame + 1) {
            actor->ledge.slideHeading = turnHeading(actor->lighting.rotation.y, angles[actor->phaseFrame]);
            addActorMovement(actor, actor->ledge.slideHeading, 0.85f);
        }
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~AnimationEnded;
            actor->phase = 8;
        }
        break;
    case 10:
        actor->cameraMode = 0;
        actor->stateFlags |= 0x200;
        actor->flags &= ~0x2000000;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 60, 0);
        ++actor->phase;
        break;
    case 11:
        ++actor->phase;
    case 12:
        if (actor->ledge.terrain == 1 && actor->lighting.motionFrame >= actor->lighting.lastFrame * 0.5f) {
            if (actor->lighting.lastFrame != 0.0f) {
                move = 2.0f * heightMapSpacing / actor->lighting.lastFrame;
                addActorMovement(actor, actor->lighting.rotation.y, move);
            } else {
                actor->lighting.lastFrame = 1;
            }
        }
        actor->movement.y -= ledgeHeightOffset(actor) / actor->lighting.lastFrame;
        if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.91f && (actor->buttons & LeftTrigger)) {
            actor->flags &= ~0x60;
            actor->stateFlags &= ~0x204;
            releaseActorAnchors(actor);
            addActorMovement(actor, actor->lighting.rotation.y, 5);
            playActorAnimation(actor, 135, 10);
            setActorAction(actor, 16);
            break;
        }
        playFrameEvents(actor, ledgeClimbEvents);
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~0x60;
            actor->stateFlags &= ~0x204;
            releaseActorAnchors(actor);
            finishActorAction(actor, 9);
        }
        break;
    case 13:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 57, 0);
            ++actor->phase;
        }
    case 14:
        if (!(actor->buttons & direction[actor->phaseFrame])) {
            actor->phase = 2;
            return;
        }
    }
    if (actor->flags & 0x2000000)
        actor->viewHeight = actor->lighting.position.y + 220;
    if (!actor->ledge.canRelease) {
        --actor->ledge.releaseDelay;
        if (actor->ledge.releaseDelay < 0)
            actor->ledge.canRelease = 1;
    }
}
