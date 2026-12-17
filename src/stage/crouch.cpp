#include "player_motion.h"
#include "actor_contact.h"
#include "actor_events.h"
#include "actor_fall.h"
#include "camera_control.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"
#include "screen.h"
#include "wall_cling.h"

DATA_SECTION ActorFrameEvent sneakForwardEvents[] = {
    {32, FrameEffect, 1, 3}, {32, FrameFootstep, 0, 0}, {53, FrameEffect, 1, 2},
    {53, FrameFootstep, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent sneakBackEvents[] = {
    {32, FrameEffect, 1, 2}, {32, FrameFootstep, 0, 0}, {53, FrameEffect, 1, 3},
    {53, FrameFootstep, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent sneakTurnEvents[] = {
    {32, FrameEffect, 1, 2}, {32, FrameFootstep, 0, 0}, {53, FrameEffect, 1, 3},
    {53, FrameFootstep, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent crouchFlipEvents[] = {
    {2, FrameEffect, 1, 3}, {3, FrameEffect, 1, 2}, {3, FrameFootstep, 2, 0},
    {40, FrameEffect, 1, 3}, {42, FrameEffect, 1, 2}, {42, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

void crouchWalk(Actor *actor)
{
    int anim;
    int alignment = 0;
    float approach, turn, delta;
    int jump;
    if (!actor->stickSpeed) {
        playActorAnimation(actor, 135, 4);
        setActorAction(actor, 16);
        return;
    }
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 2;
        actor->lighting.motionFlags &= ~1;
        ++actor->phase;
        actor->wall.alignmentPhase = 0;
    case 1:
        if (!turnToLockTarget(actor, 0.10471976f)) {
            if (actor->stickAxes.axis[0] <= 0)
                turnActor(actor, -0.02617994f);
            else if (actor->stickAxes.axis[0] >= 7)
                turnActor(actor, 0.02617994f);
        }
        delta = absoluteValue(wrapAngle(actor->lastStickHeading - 3.1415927f));
        if (delta < 0.5235988f) {
            anim = 136;
            actor->cameraMode = 7;
            actor->events = sneakForwardEvents;
            approach = actor->lighting.rotation.y;
            addActorMovement(actor, actor->lighting.rotation.y, 2.2f);
            if (displayFlags & 4)
                addActorMovement(actor, actor->lighting.rotation.y, 20);
            alignment = checkStageAlignment(actor);
            if (alignment == 2) {
                setActorAction(actor, 8);
                return;
            }
        } else if (delta < 1.9198623f) {
        strafe:
            actor->wall.alignmentPhase = 0;
            if (actor->lastStickHeading < 0) {
                anim = 138;
                actor->events = sneakForwardEvents;
                turn = wrapAngle(actor->lighting.rotation.y - 1.5707964f);
                approach = turn;
            } else {
                anim = 139;
                actor->events = sneakBackEvents;
                turn = wrapAngle(actor->lighting.rotation.y + 1.5707964f);
                approach = turn;
            }
            actor->cameraMode = 7;
            if (actor->lighting.frame < 50)
                addActorMovement(actor, turn, actor->lighting.frame * 0.10471976f * 0.5f);
        } else if (delta < 2.6179938f) {
            if (actor->buttons & RightTrigger)
                goto strafe;
            if (actor->lastStickHeading < 0)
                turn = -0.02617994f;
            else
                turn = 0.02617994f;
            anim = 137;
            actor->cameraMode = 8;
            actor->events = sneakTurnEvents;
            turnActor(actor, gameFlags & Timing50Hz ? turn * 6 / 5 : turn);
            approach = turn;
        } else {
            anim = 137;
            actor->cameraMode = 7;
            actor->events = sneakBackEvents;
            addActorMovement(actor, actor->lighting.rotation.y, -1.5f);
            approach = wrapAngle(actor->lighting.rotation.y - 3.1415927f);
        }
        if (actor->animation != anim)
            playActorAnimation(actor, anim, 8);
        playFrameEvents(actor, actor->events);
        break;
    }
    if (!(actor->buttons & LeftTrigger)) {
        resetActorAction(actor, 4, 4);
        return;
    }
    if ((actor->recentButtons & ButtonB) && tryDragBody(actor, 0))
        return;
    if (actor->recentButtons & ButtonA) {
        delta = wrapAngle(actor->stickHeading - actor->lighting.rotation.y);
        if (delta >= -0.7853982f && delta <= 0.7853982f)
            jump = 64;
        else if (delta > 0.7853982f && delta <= 2.3561945f)
            jump = 67;
        else if (delta >= -2.3561945f && delta < -0.7853982f)
            jump = 66;
        else
            jump = 65;
        setActorAction(actor, jump);
        return;
    }
    if ((actor->recentButtons & ButtonY) && useActorItem(actor))
        return;
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor)) {
            actor->stateFlags &= ~2;
            setActorAction(actor, 18);
        }
        return;
    }
    if (wantsAnimalCall(actor)) {
        setActorAction(actor, 55);
        return;
    }
    if (!alignment && actor->animation != 137)
        tryWallCling(actor, 1, approach);
}

void crouchIdle(Actor *actor)
{
    int anim;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 6;
        actor->lighting.motionFlags &= ~1;
        actor->stateFlags = 2;
        actor->flags &= ~0x120;
        ++actor->phase;
        break;
    }
    if (!(actor->buttons & LeftTrigger)) {
        resetActorAction(actor, 4, 4);
        return;
    }
    if ((actor->recentButtons & ButtonB) && tryDragBody(actor, 0))
        return;
    if ((actor->recentButtons & ButtonY) && useActorItem(actor))
        return;
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor))
            setActorAction(actor, 18);
        return;
    }
    if (actor->stickSpeed > 0) {
        setActorAction(actor, 12);
        return;
    }
    if (actor->recentButtons & ButtonA) {
        if (actor->stickSpeed > 0 && (actor->buttons & RightTrigger))
            setActorAction(actor, 64);
        else
            setActorAction(actor, 17);
        return;
    }
    if (wantsAnimalCall(actor)) {
        setActorAction(actor, 55);
        return;
    }
    if (isPlayerActor(actor) && !turnToLockTarget(actor, 0.41887903f)) {
        if (cameraState(actor->playerIndex)) {
            anim = 135;
        } else if (actor->stickAxes.axis[0] <= 0) {
            turnActor(actor, gameFlags & Timing50Hz ? -0.031415928f : -0.02617994f);
            anim = 137;
        } else if (actor->stickAxes.axis[0] >= 7) {
            turnActor(actor, gameFlags & Timing50Hz ? 0.031415928f : 0.02617994f);
            anim = 137;
        } else {
            anim = 135;
        }
        if (actor->animation != anim)
            playActorAnimation(actor, anim, 8);
    }
}

void stepCrouch(Actor *actor, int animation, unsigned direction)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 2;
        playActorAnimation(actor, animation, 8);
        ++actor->phase;
        break;
    case 1:
        if (actor->animation == 135 || !(actor->flags & AnimationBlending))
            ++actor->phase;
        break;
    }
    if (actor->flags & AnimationEnded)
        actor->stateFlags &= ~StateOnWall;
    if (!(actor->buttons & LeftTrigger)) {
        resetActorAction(actor, 4, 4);
        return;
    }
    if (actor->recentButtons & ButtonA) {
        setActorAction(actor, 17);
        return;
    }
    if (!(actor->buttons & direction)) {
        playActorAnimation(actor, 135, 4);
        setActorAction(actor, 16);
    }
}

void crouchForward(Actor *actor)
{
    stepCrouch(actor, 136, Up);
    if (checkStageAlignment(actor)) {
        actor->stateFlags &= ~StateOnWall;
        setActorAction(actor, 8);
        return;
    }
    if (actor->recentButtons & ButtonY) {
        actor->stateFlags &= ~StateOnWall;
        if (useActorItem(actor))
            return;
    }
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor))
            setActorAction(actor, 18);
        return;
    }
    if (actor->phase == 2)
        playFrameEvents(actor, sneakForwardEvents);
    if (actor->phase >= 1)
        addActorMovement(actor, actor->lighting.rotation.y, 1.5f);
    if (actor->recentButtons & ButtonA)
        setActorAction(actor, 64);
}

void crouchBack(Actor *actor)
{
    stepCrouch(actor, 137, Down);
    if (actor->recentButtons & ButtonY) {
        actor->stateFlags &= ~StateOnWall;
        if (useActorItem(actor))
            return;
    }
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor))
            setActorAction(actor, 18);
        return;
    }
    if ((actor->buttons & Left) || (actor->buttons & Right)) {
        actor->stateFlags &= ~StateOnWall;
        setActorAction(actor, 11);
        return;
    }
    if (!(actor->flags & AnimationBlending) && !(actor->stateFlags & StateOnWall)) {
        if (tryWallCling(actor, 1, wrapAngle(actor->lighting.rotation.y - 3.1415927f)))
            return;
    }
    if (actor->phase == 2)
        playFrameEvents(actor, sneakBackEvents);
    if (actor->phase >= 1)
        addActorMovement(actor, actor->lighting.rotation.y, -1.5f);
    if (actor->recentButtons & ButtonA)
        setActorAction(actor, 65);
}

void crouchLeft(Actor *actor)
{
    float heading;
    if (actor->recentButtons & ButtonY) {
        actor->stateFlags &= ~StateOnWall;
        if (useActorItem(actor))
            return;
    }
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor))
            setActorAction(actor, 18);
        return;
    }
    if (actor->buttons & Down) {
        actor->stateFlags &= ~StateOnWall;
        setActorAction(actor, 11);
        return;
    }
    heading = turnHeading(actor->lighting.rotation.y, -1.5707964f);
    stepCrouch(actor, 138, Left);
    if (!(actor->flags & AnimationBlending) && !(actor->stateFlags & StateOnWall)) {
        if (tryWallCling(actor, 1, wrapAngle(actor->lighting.rotation.y - 1.5707964f)))
            return;
    }
    if (actor->phase == 2)
        playFrameEvents(actor, sneakForwardEvents);
    if (actor->lighting.frame < 50)
        addActorMovement(actor, heading, actor->lighting.frame * 0.10471976f * 0.5f);
    if (actor->recentButtons & ButtonA)
        setActorAction(actor, 66);
}

void crouchRight(Actor *actor)
{
    float heading;
    if (actor->recentButtons & ButtonY) {
        actor->stateFlags &= ~StateOnWall;
        if (useActorItem(actor))
            return;
    }
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor))
            setActorAction(actor, 18);
        return;
    }
    if (actor->buttons & Down) {
        actor->stateFlags &= ~StateOnWall;
        setActorAction(actor, 11);
        return;
    }
    heading = turnHeading(actor->lighting.rotation.y, 1.5707964f);
    stepCrouch(actor, 139, Right);
    if (!(actor->flags & AnimationBlending) && !(actor->stateFlags & StateOnWall)) {
        if (tryWallCling(actor, 1, wrapAngle((float)(actor->lighting.rotation.y + (double)1.5707964f))))
            return;
    }
    if (actor->phase == 2)
        playFrameEvents(actor, sneakBackEvents);
    if (actor->lighting.frame < 50)
        addActorMovement(actor, heading, actor->lighting.frame * 0.10471976f * 0.5f);
    if (actor->recentButtons & ButtonA)
        setActorAction(actor, 67);
}

void crouchFlip(Actor *actor)
{
    float moveX, dz;
    ActorAnimation *animation;
    actor->cameraMode = 6;
    switch (actor->phase) {
    case 0:
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        if (actor->flags & 0x400000)
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->stateFlags &= ~StateOnWall;
        setActorAnchors(actor, 135);
        actor->flags |= 32;
        playActorAnimation(actor, 140, !(actor->stateFlags & 2) && !(actor->flags & 0x400000) ? 4 : 0);
        actor->flags &= ~0x400000;
        ++actor->phase;
        animation = &actor->animations[140];
        if (animation->modelId == 6) {
            actor->wall.flipFrame = 15;
            actor->wall.reverseViewFrame = 23;
        } else {
            actor->wall.flipFrame = 23;
            actor->wall.reverseViewFrame = 30;
        }
        actor->dropSpeed = 6;
        actor->dropAcceleration = 0.2f;
        startActorDrop(actor);
        break;
    case 1:
        if (actor->lighting.frame >= actor->wall.flipFrame) {
            actor->flags |= 0x400000;
            actor->flags &= ~0x80;
            actor->cameraMode = 6;
            ++actor->phase;
        }
    case 2:
        if (actor->lighting.frame >= actor->wall.reverseViewFrame) {
            actor->viewHeading = turnHeading(actor->lighting.rotation.y, 3.1415927f);
            actor->cameraMode = 10;
            actor->flags |= 0x100;
            ++actor->phase;
            break;
        }
    case 3:
        playFrameEvents(actor, crouchFlipEvents);
        switch (stepJumpDrop(actor, actor->dropSpeed, 0.2f)) {
        case 1:
            actor->lighting.motionFlags &= ~1;
            oppositeMotionOffset(actor, 135, &moveX, &dz);
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
            releaseActorAnchors(actor);
            actor->lighting.position.x -= moveX;
            actor->lighting.position.z -= dz;
            playActorAnimation(actor, 135, 0);
            setActorAction(actor, 16);
            actor->flags &= ~0x400100;
            actor->flags |= 0x80;
            return;
        case 2:
            setActorAction(actor, 28);
            return;
        }
        break;
    }
    actor->flags |= AnchorsSet;
}

void enemyCrouchIdle(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 6;
        actor->stateFlags |= 2;
        actor->flags &= ~32;
        actor->wall.alignmentPhase = 0;
        ++actor->phase;
        break;
    }
    if (!(actor->buttons & LeftTrigger)) {
        resetActorAction(actor, 4, 4);
        return;
    }
    if (actor->recentButtons & ButtonY) {
        actor->stateFlags &= ~StateOnWall;
        if (useActorItem(actor))
            return;
    }
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor))
            setActorAction(actor, 18);
    }
}
