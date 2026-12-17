#include "screen.h"
#include "actor_events.h"
#include "actor_fall.h"
#include "actor_terrain.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"
#include "player_motion.h"
#include "save.h"

DATA_SECTION JumpProfile playerJumps[] = {
    {13.7f, 0.7f, 0, 0.994f}, {13.7f, 0.7f, 6, 0.994f},
    {5, 0.5f, 12, 0.98f}, {4.3f, 0.3f, 4, 0.98f},
    {10, 0.375f, 10, 0.985f}, {4.3f, 0.3f, 6, 0.98f}
};

DATA_SECTION JumpProfile enemyJumps[] = {
    {13.7f, 0.585f, 0.5f, 0.98f}, {13.7f, 0.585f, 6, 0.994f},
    {16, 0.8f, 20, 0.97f}, {12, 0.65f, 10, 0.985f},
    {10, 0.375f, 10, 0.985f}, {4.3f, 0.3f, 4, 0.98f}
};

DATA_SECTION ActorFrameEvent ayameJumpEvents[] = {
    {1, FrameEffect, 4, 0}, {1, FrameSound, 24, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent jumpEvents[] = {
    {1, FrameEffect, 4, 0}, {1, FrameSound, 24, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent doubleJumpEvents[] = {
    {1, FrameSound, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent enemyDoubleJumpEvents[] = {
    {1, FrameEffect, 4, 0}, {1, FrameSound, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent backJumpEvents[] = {
    {1, FrameSound, 24, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent flipEvents[] = {
    {1, FrameEffect, 4, 0}, {1, FrameSound, 24, 0}, {-1, FrameEnd, ~0u, ~0u}
};

int tryLandingInput(Actor *actor)
{
    if (isPlayerActor(actor)) {
        if (actor->buttons & LeftTrigger) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
            return 1;
        }
        if (tryDualButtonSkill(actor))
            return 1;
        if (actor->recentButtons & ButtonA) {
            if (actor->buttons & RightTrigger) {
                if (actor->stickSpeed > 0) {
                    setActorAction(actor, 19);
                    return 1;
                }
                setActorAction(actor, 36);
                return 1;
            }
            if (actor->stickSpeed > 0) {
                actor->lighting.rotation.y = actor->stickHeading;
                setActorAction(actor, 31);
                return 1;
            }
            setActorAction(actor, 30);
            return 1;
        }
    } else if (actor->recentButtons & ButtonA) {
        if (actor->buttons & LeftTrigger) {
            actor->stateFlags &= ~2;
            setActorAction(actor, 17);
            return 1;
        }
        if (actor->queuedInput & 0x100) {
            setActorAction(actor, 35);
            return 1;
        }
        if (actor->queuedInput & 0x200) {
            setActorAction(actor, 36);
            return 1;
        }
        if (actor->buttons & Up) {
            setActorAction(actor, 31);
            return 1;
        }
        if (actor->buttons & Down) {
            setActorAction(actor, 32);
            return 1;
        }
        setActorAction(actor, 30);
        return 1;
    }
    return 0;
}

int prepareWallRebound(Actor *actor)
{
    if (!(actor->changeFlags & 2) && actor->action == 35 &&
        (actor->pressedButtons & ButtonA) && (actor->flags & MovementBlocked) &&
        !(actor->stateFlags & 4) && !(actor->flags & ActorLanded)) {
        actor->jump.wallHeading = wrapAngle(headingFromOffset(actor->contactNormal.x, actor->contactNormal.z) + 3.1415927f);
        return 1;
    }
    return 0;
}

void advanceJump(Actor *actor)
{
    float boost;
    if (actor->dropSpeed < -(gameFlags & Timing50Hz ? 35.0f : 45.0f))
        actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
    actor->movement.y -= actor->dropSpeed;
    actor->dropSpeed -= gameFlags & Timing50Hz ? actor->dropAcceleration * 6 / 5 : actor->dropAcceleration;
    if (actor->movement.y > 0) {
        actor->flags |= 0x40000;
        if (actor->action == 36) {
            actor->flags |= 0x400000;
            actor->flags &= ~0x80;
        }
        actor->flags &= ~0x100000;
    }
    boost = actor->enrageTime > 0 ? 1.09f : 1.0f;
    addActorMovement(actor, actor->launchHeading, actor->speedDecay * boost);
    actor->speedDecay *= actor->slideSpeed;
    if (actor->stickSpeed > 0)
        addActorMovement(actor, actor->stickHeading, 3.6f * actor->slideSpeed);
    else if (!(actor->jump.flags & ActorJump::NoForwardDrift))
        addActorMovement(actor, actor->launchHeading, 3.6f * actor->slideSpeed);
}

void advanceWallRebound(Actor *actor)
{
    float boost;
    if (actor->dropSpeed < -(gameFlags & Timing50Hz ? 35.0f : 45.0f))
        actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
    actor->movement.y -= actor->dropSpeed;
    actor->dropSpeed -= gameFlags & Timing50Hz ? actor->dropAcceleration * 6 / 5 : actor->dropAcceleration;
    if (actor->movement.y > 0) {
        actor->flags |= 0x40000;
        if (actor->action == 36)
            actor->flags |= 0x400000;
        actor->flags &= ~0x100000;
    }
    boost = actor->enrageTime > 0 ? 1.09f : 1.0f;
    addActorMovement(actor, actor->launchHeading, actor->speedDecay * boost);
    actor->speedDecay *= actor->slideSpeed;
    if (actor->stickSpeed > 0)
        addActorMovement(actor, actor->stickHeading, 4.5f * actor->slideSpeed);
    else
        addActorMovement(actor, actor->launchHeading, 4.5f * actor->slideSpeed);
}

void wallRebound(Actor *actor)
{
    ActorJump *jump = &actor->jump;
    switch (actor->phase) {
    case 0:
        actor->flags |= 0x80;
        actor->flags &= ~0x540100;
        actor->preAction = actor->postAction = idleActor;
        actor->lighting.rotation.y = actor->jump.wallHeading;
        actor->launchHeading = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        jump->flags = 0;
        playActorAnimation(actor, 56, 8);
        actor->lighting.motionFlags |= 1;
        actor->dropSpeed = playerJumps[5].lift;
        actor->dropAcceleration = playerJumps[5].gravity;
        actor->speedDecay = playerJumps[5].speed - 4.5f;
        actor->slideSpeed = playerJumps[5].drag;
        if (actor->attachment->id == 5)
            actor->dropSpeed *= 0.8f;
        clearActorFloor(actor, actor->type->height * 0.5f - 30);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 83, 0);
            actor->postAction = advanceWallRebound;
            ++actor->phase;
        }
        break;
    case 2:
        playFrameEvents(actor, wallKickEvents);
        if (actor->flags & ActorLanded) {
            actor->preAction = actor->postAction = idleActor;
            actor->flags &= ~0x60100;
            actor->stateFlags &= ~0x200;
            actor->lighting.motionFlags &= ~1;
            actor->combatFlags |= 8;
            playActorAnimation(actor, 70, 0);
            actor->lighting.position.y = actor->landingPosition.y;
            if (jump->startHeight - actor->lighting.position.y < -180.0f)
                actor->events = longFallEvents;
            else
                actor->events = actor->action == 35 ? longFallEvents : landingEvents;
            actor->phase = 3;
            break;
        }
        if (actor->flags & 0x40000) {
            if (tryWallKick(actor))
                break;
            if (actor->buttons & ButtonX) {
                if (isPlayerActor(actor) && tryAirStealthAttack(actor))
                    break;
                setActorAction(actor, 54);
                break;
            }
        }
        break;
    case 3:
        if (tryLandingInput(actor))
            break;
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, actor->landingBlend);
        break;
    }
}

void stepJump(Actor *actor)
{
    ActorJump *jump = &actor->jump;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 1);
        actor->stateFlags = 0x200;
        copyVector(&actor->lighting.position, &actor->stagePosition);
        jump->startHeight = actor->lighting.position.y;
        if (actor->flags & 64)
            applyForwardOffset(actor, &actor->lighting.position);
        actor->preAction = actor->postAction = idleActor;
        actor->flags |= 32;
        actor->flags &= ~0x560050;
        if (jump->animation == 81)
            actor->flags |= 0x80;
        else
            actor->flags &= ~0x80;
        playActorAnimation(actor, jump->animation, jump->blendFrames);
        actor->lighting.motionFlags |= 1;
        actor->dropSpeed = jump->profile->lift;
        if (actor->attachment->id == 5)
            actor->dropSpeed *= 0.8f;
        actor->dropAcceleration = jump->profile->gravity;
        actor->speedDecay = jump->flags & ActorJump::NoForwardDrift ? 0.0f : jump->profile->speed;
        actor->slideSpeed = jump->profile->drag;
        // The steering contribution is added back by advanceJump.
        if (actor->speedDecay >= 3.6f)
            actor->speedDecay -= 3.6f;
        actor->phase = actor->action == 30 ? 1 : 2;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            ++jump->animation;
            playActorAnimation(actor, jump->animation, 0);
            ++actor->phase;
        }
        break;
    case 2:
        actor->cameraMode = 14;
        actor->flags |= 0x100000;
        actor->postAction = advanceJump;
        ++actor->phase;
    case 3:
        if (actor->lighting.position.y - jump->startHeight < -100.0f) {
            actor->flags &= ~0x100000;
            ++actor->phase;
        }
    case 4:
        playFrameEvents(actor, actor->events);
        if (actor->flags & ActorLanded) {
            actor->preAction = actor->postAction = idleActor;
            actor->flags &= ~0x60110;
            actor->stateFlags &= ~0x200;
            actor->lighting.motionFlags &= ~1;
            actor->combatFlags |= 8;
            if (actor->flags & 0x400000) {
                actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
                actor->flags &= ~0x400000;
            }
            ++jump->animation;
            playActorAnimation(actor, jump->animation, 0);
            actor->lighting.position.y = actor->landingPosition.y;
            if (jump->startHeight - actor->lighting.position.y < -180.0f)
                actor->events = longFallEvents;
            else
                actor->events = actor->action == 35 ? longFallEvents : landingEvents;
            actor->cameraMode = 0;
            actor->phase = 5;
            break;
        }
        if (isPlayerActor(actor) && actor->lighting.frame >= 8) {
            if (tryWallKick(actor))
                break;
            if (prepareWallRebound(actor)) {
                actor->preAction = actor->postAction = idleActor;
                setActorAction(actor, 37);
                actor->flags |= 0x100000;
                break;
            }
        }
        if ((actor->flags & 0x40000) && (actor->buttons & ButtonX)) {
            if (isPlayerActor(actor) && tryAirStealthAttack(actor))
                break;
            setActorAction(actor, 54);
            break;
        }
        if (actor->lighting.frame >= 11 && (actor->recentButtons & ButtonA)) {
            switch (actor->action) {
            case 30:
                jump->flags |= ActorJump::NoForwardDrift;
            case 31:
                setActorAction(actor, 35);
                break;
            }
        }
        break;
    case 5:
        playFrameEvents(actor, actor->events);
        if (tryLandingInput(actor))
            break;
        if (actor->flags & AnimationEnded) {
            actor->lighting.motionFlags |= 0x200;
            finishActorAction(actor, actor->landingBlend);
        }
        break;
    }
}

void reverseView(Actor *actor)
{
    actor->viewHeading = turnHeading(actor->lighting.rotation.y, 3.1415927f);
    actor->flags |= 0x100;
}

// A second copy of the player parameters precedes Tesshu's actor record.
DATA_SECTION JumpProfile tesshuJumps[] = {
    {13.7f, 0.7f, 0, 0.994f}, {13.7f, 0.7f, 6, 0.994f},
    {5, 0.5f, 12, 0.98f}, {4.3f, 0.3f, 4, 0.98f},
    {10, 0.375f, 10, 0.985f}, {4.3f, 0.3f, 6, 0.98f}
};
