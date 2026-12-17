#include "wall_cling.h"
#include "actor_events.h"
#include "actor_fall.h"
#include "linkage.h"
#include "view.h"

DATA_SECTION ActorFrameEvent wallJumpEvents[] = {
    {7, FrameEffect, 2, 3}, {8, FrameFootstep, 0, 0}, {9, FrameEffect, 2, 2},
    {40, FrameEffect, 2, 2}, {40, FrameFootstep, 0, 0}, {46, FrameEffect, 2, 3},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent wallJumpLeftEvents[] = {
    {7, FrameEffect, 2, 2}, {8, FrameFootstep, 0, 0}, {9, FrameEffect, 2, 3},
    {34, FrameEffect, 2, 2}, {34, FrameFootstep, 0, 0},
    {43, FrameEffect, 2, 3}, {43, FrameFootstep, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent wallJumpRightEvents[] = {
    {13, FrameEffect, 2, 2}, {13, FrameFootstep, 0, 0}, {14, FrameEffect, 2, 2},
    {35, FrameEffect, 2, 3}, {35, FrameFootstep, 0, 0},
    {44, FrameEffect, 2, 2}, {44, FrameFootstep, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent wallJumpBackEvents[] = {
    {12, FrameEffect, 2, 2}, {13, FrameFootstep, 0, 0}, {16, FrameEffect, 2, 3},
    {40, FrameEffect, 2, 2}, {40, FrameFootstep, 0, 0}, {45, FrameEffect, 2, 3},
    {-1, FrameEnd, ~0u, ~0u}
};

void advanceWallJump(Actor *actor, int animation)
{
    WallCling *wall = &actor->wall;
    ActorAnimation *motion;
    switch (actor->phase) {
    case 0:
        if (actor->flags & 0x100) {
            actor->lighting.rotation.y = actor->viewHeading;
            actor->flags &= ~0x100;
        }
        actor->stateFlags |= 2;
        actor->flags |= 32;
        playActorAnimation(actor, animation, 1);
        motion = &actor->animations[animation];
        if (motion->modelId == 6) {
            wall->jumpSpeed = 15.5f;
            actor->speedDecay = 0.935f;
        } else {
            wall->jumpSpeed = 7;
            actor->speedDecay = 0.99f;
        }
        actor->dropSpeed = 7;
        actor->dropAcceleration = 0.2f;
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 32) {
            if (actor->stateFlags & 0x200) {
                if (actor->buttons & ButtonX) {
                    if (!tryJumpAttack(actor)) {
                        actor->stateFlags &= ~2;
                        setActorAction(actor, 54);
                        actor->postAction = advanceFall;
                        actor->fallDelay = -1;
                    }
                    return;
                }
            } else if (actor->recentButtons & ButtonX) {
                if (!tryJumpAttack(actor)) {
                    actor->stateFlags &= ~2;
                    setActorAction(actor, 18);
                }
                actor->lighting.motionFlags &= ~1;
                return;
            }
        }
        playFrameEvents(actor, actor->events);
        switch (stepJumpDrop(actor, actor->dropSpeed, 0.2f)) {
        case 1:
            finishActorDrop(actor);
            playActorAnimation(actor, 135, 0);
            actor->lighting.motionFlags &= ~1;
            actor->flags |= 0x80;
            if ((actor->buttons & LeftTrigger) && actor->action != 65 &&
                tryWallCling(actor, 1, wall->jumpDirection))
                return;
            setActorAction(actor, 16);
            return;
        case 2:
            setActorAction(actor, 28);
            return;
        }
    }
    if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.5f)
        actor->flags &= ~0x80;
    scaleActorMovement(actor, wall->jumpDirection, wall->jumpSpeed, 0.3f);
    wall->jumpSpeed *= actor->speedDecay;
}

void wallJumpAction(Actor *actor)
{
    WallCling *wall = &actor->wall;
    switch (actor->phase) {
    case 0:
        if (actor->stateFlags & StateOnWall) {
            actor->lighting.rotation.y = wrapAngle((*actor->cameraSlot)->angles.y + 3.1415927f);
            actor->stateFlags &= ~StateOnWall;
        }
        actor->events = wallJumpEvents;
        wall->jumpDirection = actor->lighting.rotation.y;
    }
    advanceWallJump(actor, 142);
}

void wallJumpLeftAction(Actor *actor)
{
    WallCling *wall = &actor->wall;
    switch (actor->phase) {
    case 0:
        if (actor->stateFlags & StateOnWall) {
            actor->lighting.rotation.y = wrapAngle((*actor->cameraSlot)->angles.y + 3.1415927f);
            actor->stateFlags &= ~StateOnWall;
        }
        actor->events = wallJumpLeftEvents;
        wall->jumpDirection = wrapAngle(actor->lighting.rotation.y - 1.5707964f);
    }
    advanceWallJump(actor, 144);
}

void wallJumpRightAction(Actor *actor)
{
    WallCling *wall = &actor->wall;
    switch (actor->phase) {
    case 0:
        if (actor->stateFlags & StateOnWall) {
            actor->lighting.rotation.y = wrapAngle((*actor->cameraSlot)->angles.y + 3.1415927f);
            actor->stateFlags &= ~StateOnWall;
        }
        actor->events = wallJumpRightEvents;
        wall->jumpDirection = wrapAngle(actor->lighting.rotation.y + 1.5707964f);
    }
    advanceWallJump(actor, 145);
}

void wallJumpBackAction(Actor *actor)
{
    WallCling *wall = &actor->wall;
    switch (actor->phase) {
    case 0:
        if (actor->stateFlags & StateOnWall) {
            actor->lighting.rotation.y = wrapAngle((*actor->cameraSlot)->angles.y + 3.1415927f);
            actor->stateFlags &= ~StateOnWall;
        }
        actor->events = wallJumpBackEvents;
        wall->jumpDirection = wrapAngle(actor->lighting.rotation.y - 3.1415927f);
    }
    advanceWallJump(actor, 143);
}
