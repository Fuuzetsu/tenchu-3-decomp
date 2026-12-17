#include "camera_control.h"
#include "revival.h"
#include "player_motion.h"
#include "actor_contact.h"
#include "actor_fall.h"
#include "actor_movement.h"
#include "attack_target.h"
#include "character.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION ActorFrameEvent stepForwardEvents[] = {
    {2, FrameEffect, 2, 2}, {2, FrameFootstep, 4, 0}, {3, FrameEffect, 2, 3},
    {19, FrameEffect, 2, 3}, {19, FrameFootstep, 4, 0}, {23, FrameEffect, 2, 2},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent stepRightEvents[] = {
    {4, FrameEffect, 2, 3}, {4, FrameFootstep, 4, 0}, {6, FrameEffect, 2, 2},
    {16, FrameEffect, 2, 2}, {16, FrameFootstep, 4, 0}, {22, FrameEffect, 2, 3},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent stepLeftEvents[] = {
    {4, FrameEffect, 2, 2}, {4, FrameFootstep, 4, 0}, {6, FrameEffect, 2, 3},
    {14, FrameEffect, 2, 3}, {14, FrameFootstep, 4, 0}, {22, FrameEffect, 2, 2},
    {22, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent stepBackEvents[] = {
    {4, FrameEffect, 2, 2}, {4, FrameFootstep, 4, 0}, {6, FrameEffect, 2, 3},
    {17, FrameEffect, 2, 3}, {17, FrameFootstep, 4, 0}, {24, FrameEffect, 2, 2},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent dashRunEvents[] = {
    {2, FrameEffect, 1, 3}, {2, FrameFootstep, 4, 0}, {7, FrameEffect, 1, 2},
    {7, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent dashStopEvents[] = {
    {4, FrameEffect, 1, 3}, {6, FrameFootstep, 4, 0}, {9, FrameEffect, 1, 3},
    {13, FrameEffect, 1, 3}, {15, FrameFootstep, 4, 0}, {19, FrameEffect, 1, 2},
    {25, FrameEffect, 1, 3}, {30, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruRun[] = {
    {6, FrameEffect, 1, 3}, {11, FrameFootstep, 4, 0}, {20, FrameEffect, 1, 2},
    {25, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

int tryDualButtonSkill(Actor *actor)
{
    switch (actor->type->character) {
    case Rikimaru: case Ayame:
        if ((activeSkills[actor->playerIndex] & WrathOfHeaven) &&
            (actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB) && actor->health >= 2) {
            switch (actor->attachment->id) {
            case 1: case 20:
                setActorAction(actor, 57);
                return 1;
            }
        }
        break;
    case Tesshu:
        if ((activeSkills[actor->playerIndex] & Enrage) &&
            (actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB)) {
            setActorAction(actor, 56);
            return 1;
        }
        break;
    default:
        break;
    case 87: case 90: case 92: case 93: case 94:
    case 98: case 99: case 100: case 102: case 104:
        if (actor->attachment->id == 17)
            break;
        // Two more versus characters can use action 57 with any weapon.
    case 91: case 96:
        if ((actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB)) {
            setActorAction(actor, 57);
            return 1;
        }
        break;
    }
    return 0;
}

int tryFeignDeath(Actor *actor)
{
    if ((activeSkills[actor->playerIndex] & FeignDeath) &&
        (actor->recentButtons & LeftTrigger) && (actor->queuedInput & 0x30000)) {
        setActorAction(actor, 21);
        return 1;
    }
    return 0;
}

int tryGrabInput(Actor *actor)
{
    int command;
    int accepted = 0;
    if ((actor->recentButtons & ButtonB) && hasActorAction(actor, 76)) {
        switch (actor->type->character) {
        case 87:
            command = actor->queuedInput & 0x30000;
            if (tryRunningGrab(actor, command)) {
                if (actor->shotTarget == actor && command && actor->attachment->id != 17) {
                    actor->updateAction = actor->type->actions[52];
                    actor->shotSubject->updateAction = actor->type->actions[53];
                }
                accepted = 1;
            }
            break;
        default:
            accepted = tryRunningGrab(actor, 0);
            break;
        }
    }
    return accepted;
}

int tryHeldBlock(Actor *actor)
{
    if ((actor->buttons & ButtonB) && hasActorAction(actor, 1)) {
        setActorAction(actor, 1);
        return 1;
    }
    return 0;
}

void heldBlock(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        playModelChannel(&actor->lighting, 1, 3, 1);
        actor->cameraMode = 0;
        actor->flags |= 32;
        actor->stateFlags = 0;
        playActorAnimation(actor, 65, 4);
        ++actor->phase;
    case 1:
        if (actor->flags & AnimationBlending) {
            if (tryDualButtonSkill(actor))
                return;
        } else {
            if (actor->type->character == 90)
                setAttachmentVisibility(&actor->lighting, 1, 0);
            ++actor->phase;
        }
    case 2:
        if (!(actor->buttons & ButtonB)) {
            resetActorAction(actor, 6, 6);
            playModelChannel(&actor->lighting, 1, 2, 1);
            return;
        }
        break;
    }
    if (actor->buttons & LeftTrigger) {
        if (!tryWallCling(actor, 0, actor->lighting.rotation.y)) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
        }
    }
}

void runIntoLeap(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->cameraMode = 2;
        playActorAnimation(actor, 20, 0);
        actor->lighting.motionFlags &= ~1;
        ++actor->phase;
        return;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 21, 0);
            actor->speedDecay = 18;
            actor->slideSpeed = 0.98f;
            actor->slideTime = gameFlags & Timing50Hz ? 25 : 30;
            ++actor->phase;
        }
        return;
    case 2:
        if (--actor->slideTime < 0 || (actor->recentButtons & ButtonB)) {
            playActorAnimation(actor, 22, 0);
            actor->speedDecay = 13;
            actor->slideSpeed = 0.93f;
            ++actor->phase;
        } else {
            turnTowardStick(actor, 0.017453292f);
        }
        playFrameEvents(actor, dashRunEvents);
        break;
    case 3:
        if ((actor->recentButtons & ButtonX) && tryAirStealthAttack(actor))
            return;
        if (actor->flags & AnimationEnded) {
            resetActorAction(actor, 0, 0);
            return;
        }
        playFrameEvents(actor, dashStopEvents);
        break;
    }
    addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
    actor->speedDecay *= actor->slideSpeed;
}

void stepEvasion(Actor *actor)
{
    int anim;
    EvasionMotion *dodge = &actor->dodge;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->cameraMode = 0;
        actor->flags |= 32;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        dodge->heading = actor->stickHeading;
        if (actor->lockTarget) {
            playActorAnimation(actor, 8, 4);
            actor->phase = 3;
            break;
        }
        actor->landingBlend = 0;
        if (tryDualButtonSkill(actor)) {
            actor->preAction = actor->postAction = idleActor;
            break;
        }
        resetGrabGrace(actor, gameFlags & Timing50Hz ? 8 : 10);
        ++actor->phase;
    case 1:
        dodge->relative = wrapAngle(dodge->heading - actor->lighting.rotation.y);
        if (dodge->relative > -0.7853982f && dodge->relative < 0.7853982f) {
            anim = 16;
            dodge->speed = 12;
            actor->landingBlend = 22;
            actor->events = stepForwardEvents;
        } else if (dodge->relative >= 0.7853982f && dodge->relative < 2.3561945f) {
            anim = 19;
            dodge->speed = 12;
            actor->landingBlend = 25;
            actor->events = stepLeftEvents;
        } else if (dodge->relative > -2.3561945f && dodge->relative <= -0.7853982f) {
            anim = 18;
            dodge->speed = 12;
            actor->landingBlend = 24;
            actor->events = stepRightEvents;
        } else {
            anim = 17;
            dodge->speed = 12;
            actor->landingBlend = 23;
            actor->events = stepBackEvents;
        }
        playActorAnimation(actor, anim, 4);
        ++actor->phase;
    case 2:
        turnToLockTarget(actor, 0.10471976f);
        if (actor->lighting.frame >= 23) {
            actor->flags &= ~32;
            if (tryGrabInput(actor))
                break;
            if (actor->buttons & LeftTrigger) {
                playActorAnimation(actor, 135, 4);
                setActorAction(actor, 16);
                break;
            }
            if (actor->recentButtons & ButtonX) {
                if (!tryJumpAttack(actor))
                    setActorAction(actor, 60);
                break;
            }
            if (tryDualButtonSkill(actor))
                break;
            if (actor->recentButtons & ButtonA) {
                if (actor->buttons & RightTrigger) {
                    if (actor->stickSpeed > 0) {
                        setActorAction(actor, 19);
                        break;
                    }
                    setActorAction(actor, 36);
                    break;
                }
                if (actor->stickSpeed > 0) {
                    actor->lighting.rotation.y = actor->stickHeading;
                    setActorAction(actor, 31);
                    break;
                }
                setActorAction(actor, 30);
                break;
            }
        }
        if (actor->lighting.frame < 25) {
            addActorMovement(actor, wrapAngle(dodge->relative + actor->lighting.rotation.y), dodge->speed);
            dodge->speed *= 0.96f;
        }
        if (actor->animation == 16 && (actor->recentButtons & ButtonX) && hasActorAction(actor, 59)) {
            setActorAction(actor, 59);
            break;
        }
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, actor->landingBlend);
        break;
    case 3:
        if (turnToLockTarget(actor, 0.41887903f) != 1)
            actor->phase = 1;
        break;
    }
}

void evadeAction(Actor *actor)
{
    stepEvasion(actor);
}

int tryMovementInput(Actor *actor, int locked)
{
    if (tryGrabInput(actor))
        return 1;
    if (tryHeldBlock(actor))
        return 1;
    if (tryFeignDeath(actor))
        return 1;
    if (actor->buttons & LeftTrigger) {
        if (actor->flags & 64) {
            applyForwardOffset(actor, &actor->lighting.position);
            actor->flags &= ~64;
        }
        if (actor->recentButtons & ButtonX) {
            if (!tryJumpAttack(actor))
                setActorAction(actor, 18);
            return 1;
        }
        if (!tryWallCling(actor, 0, actor->lighting.rotation.y)) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
        }
        return 1;
    }
    if ((actor->recentButtons & ButtonY) && useActorItem(actor))
        return 1;
    if (locked) {
        if (actor->recentButtons & ButtonX) {
            if (!tryJumpAttack(actor))
                setActorAction(actor, 60);
            return 1;
        }
        if (actor->recentButtons & ButtonA) {
            setActorAction(actor, 19);
            return 1;
        }
    } else {
        if (actor->recentButtons & ButtonX) {
            if (!tryJumpAttack(actor)) {
                if (actor->stickSpeed > 0)
                    actor->lighting.rotation.y = actor->stickHeading;
                setActorAction(actor, 60);
            }
            return 1;
        }
        if (actor->recentButtons & ButtonA) {
            if (actor->stickSpeed > 0)
                actor->lighting.rotation.y = actor->stickHeading;
            setActorAction(actor, 31);
            return 1;
        }
    }
    return 0;
}

int tryModel43Input(Actor *actor, int locked)
{
    if (tryGrabInput(actor))
        return 1;
    if (actor->buttons & ButtonB) {
        setActorAction(actor, 1);
        return 1;
    }
    if (locked) {
        if (actor->recentButtons & ButtonX) {
            if (!tryJumpAttack(actor))
                setActorAction(actor, 60);
            return 1;
        }
        if (actor->recentButtons & ButtonA) {
            setActorAction(actor, 30);
            return 1;
        }
    } else {
        if (actor->recentButtons & ButtonX) {
            if (!tryJumpAttack(actor)) {
                if (actor->stickSpeed > 0)
                    actor->lighting.rotation.y = actor->stickHeading;
                setActorAction(actor, 60);
            }
            return 1;
        }
        if (actor->recentButtons & ButtonA) {
            if (actor->stickSpeed > 0)
                actor->lighting.rotation.y = actor->stickHeading;
            setActorAction(actor, 30);
            return 1;
        }
    }
    return 0;
}

void lockedMovement(Actor *actor)
{
    int anim;
    float angle, boost;
    PlayerStride *move = &actor->stride;
    if (!actor->stickSpeed) {
        finishActorAction(actor, 29);
        return;
    }
    boost = actor->enrageTime > 0 ? 1.09f : 1.0f;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        move->target = 0;
        move->gait = 2;
        ++actor->phase;
    case 1:
        if (actor->lockTarget) {
            if (actor->lockTarget != move->target) {
                playActorAnimation(actor, 8, 4);
                move->target = actor->lockTarget;
                actor->phase = 2;
                break;
            }
        } else {
            move->target = actor->lockTarget;
        }
        move->strafeHeading = actor->stickHeading;
        angle = wrapAngle(move->strafeHeading - actor->lighting.rotation.y);
        if (angle > -0.7853982f && angle < 0.7853982f) {
            anim = 2;
            actor->cameraMode = 1;
            move->speed = actor->type->lockedForwardSpeed;
            actor->events = actor->type->eventLists[2];
        } else if (angle >= 0.7853982f && angle < 2.3561945f) {
            anim = 4;
            actor->cameraMode = 1;
            move->speed = actor->type->strafeSpeed;
            actor->events = actor->type->eventLists[4];
        } else if (angle > -2.3561945f && angle <= -0.7853982f) {
            anim = 3;
            actor->cameraMode = 1;
            move->speed = actor->type->strafeSpeed;
            actor->events = actor->type->eventLists[5];
        } else {
            anim = 8;
            actor->cameraMode = 3;
            move->speed = actor->type->lockedBackSpeed;
            actor->events = actor->type->eventLists[3];
        }
        if (actor->animation != anim)
            playActorAnimation(actor, anim, 4);
        playFrameEvents(actor, actor->events);
        if (!turnToLockTarget(actor, 0.017453292f)) {
            if (actor->stickAxes.axis[0] <= 0)
                turnActor(actor, gameFlags & Timing50Hz ? -0.031415928f : -0.02617994f);
            else if (actor->stickAxes.axis[0] >= 7)
                turnActor(actor, gameFlags & Timing50Hz ? 0.031415928f : 0.02617994f);
        }
        addActorMovement(actor, move->strafeHeading, move->speed * boost);
        break;
    case 2:
        if (turnToLockTarget(actor, 0.41887903f) != 1)
            actor->phase = 1;
        break;
    }
    if (actor->lighting.modelId != 43) {
        if (tryMovementInput(actor, 1))
            return;
    } else {
        if (tryModel43Input(actor, 1))
            return;
    }
    if (!(actor->buttons & RightTrigger)) {
        actor->updateAction = freeMovement;
        actor->phase = 0;
    }
}

void chooseGait(Actor *actor)
{
    int anim;
    PlayerStride *move = &actor->stride;
    move->gait = actor->stickSpeed;
    switch (move->gait) {
    default:
        anim = 2;
        actor->cameraMode = 1;
        move->speed = actor->type->walkSpeed;
        break;
    case 2:
        anim = 6;
        actor->cameraMode = 2;
        move->speed = actor->type->runSpeed;
        break;
    }
    playActorAnimation(actor, anim, 4);
}

// Both turning and running keep the original constant branch around
// the walk and character-specific footstep tracks.
#define PLAY_STRIDE_EVENTS()                                                       \
    if (1) {                                                                       \
        if (actor->animation == 2)                                                 \
            playFrameEvents(actor, actor->type->eventLists[0]);                    \
        else if (actor->type->character == Rikimaru)                               \
            playFrameEvents(actor, rikimaruRun);                                   \
        else                                                                       \
            playFrameEvents(actor, actor->type->eventLists[1]);                    \
    } else {                                                                       \
        playFrameEvents(actor, actor->type->eventLists[1]);                        \
    }

void freeMovement(Actor *actor)
{
    PlayerStride *move = &actor->stride;
    float boost, turnLimit, error, change;
    turnLimit = gameFlags & Timing50Hz ? actor->type->turnRate * 6 / 5 : actor->type->turnRate;
    boost = actor->enrageTime > 0 ? 1.09f : 1.0f;
    if (displayFlags & 4)
        boost = 2.5f;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        move->turn = 6.2831855f;
        move->slowerFrames = 100;
        move->gait = 100;
        move->aligned = 0;
        chooseGait(actor);
        ++actor->phase;
    case 1:
        move->heading = actor->stickHeading;
        ++actor->phase;
    case 2:
        PLAY_STRIDE_EVENTS();
        error = wrapAngle(move->heading - actor->lighting.rotation.y);
        if (error <= -turnLimit) {
            change = -turnLimit;
        } else if (error >= turnLimit) {
            change = turnLimit;
        } else {
            change = error;
            actor->phase = 3;
            move->aligned = 1;
            startForwardOffset(actor, actor->type->strideOffset, 2.0f);
            actor->postAction = advanceForwardOffset;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + change);
        break;
    case 3:
        if (actor->stickSpeed == 0) {
            applyForwardOffset(actor, &actor->movement);
            actor->flags &= ~64;
            finishActorAction(actor, 29);
            return;
        }
        move->heading = actor->stickHeading;
    case 4:
        PLAY_STRIDE_EVENTS();
        if (move->gait != actor->stickSpeed) {
            if (actor->stickSpeed == 2 || ++move->slowerFrames > 6)
                chooseGait(actor);
        } else {
            move->slowerFrames = 0;
        }
        error = wrapAngle(move->heading - actor->lighting.rotation.y);
        if (error <= -turnLimit) {
            change = -turnLimit;
        } else if (error >= turnLimit) {
            change = turnLimit;
        } else {
            change = error;
            actor->phase = 3;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + change);
        addActorMovement(actor, actor->lighting.rotation.y, move->speed * boost);
        break;
    }
    if (actor->lighting.modelId != 43) {
        if (tryMovementInput(actor, 0))
            return;
    } else {
        if (tryModel43Input(actor, 0))
            return;
    }
    if (actor->buttons & RightTrigger) {
        actor->updateAction = lockedMovement;
        actor->phase = 0;
    }
}

void movePlayerAction(Actor *actor)
{
    if (actor->buttons & RightTrigger) {
        actor->updateAction = lockedMovement;
        lockedMovement(actor);
    } else {
        actor->updateAction = freeMovement;
        freeMovement(actor);
    }
}

DATA_SECTION ActorFrameEvent idleShiftEvents[] = {
    {26, FrameEffect, 3, 24}, {94, FrameEffect, 3, 29}, {120, FrameEffect, 3, 24},
    {160, FrameEffect, 3, 29}, {210, FrameEffect, 3, 24}, {-1, FrameEnd, ~0u, ~0u}
};

#define SHORT_IDLE
#include "player_idle.inl"
#undef SHORT_IDLE
#include "player_idle.inl"
