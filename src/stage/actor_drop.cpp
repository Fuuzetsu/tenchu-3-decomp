#include "stage.h"
#include "screen.h"

int stepActorDrop(Actor *actor, float speed, float gravity)
{
    float offset;
    switch (actor->releasePhase) {
    case 0:
        actor->dropSpeed = speed;
        actor->releasePhase = 1;
    }
    if (actor->stateFlags & 0x200) {
        if (actor->flags & ActorLanded) {
            offset = actor->landingPosition.y - actor->stagePosition.y;
            actor->lighting.position.y += offset;
            actor->stagePosition.y = actor->landingPosition.y;
            actor->flags &= ~ActorLanded;
            actor->stateFlags &= ~0x200;
            actor->dropSpeed = speed;
            if (actor->flags & AnimationEnded)
                return 1;
        } else {
            if (-(gameFlags & Timing50Hz ? 35.0f : 45.0f) > actor->dropSpeed)
                actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
            actor->movement.y += actor->dropSpeed;
            actor->dropSpeed += gameFlags & Timing50Hz ? gravity * 6.0f / 5.0f : gravity;
            goto waiting;
        }
    } else if (actor->flags & AnimationEnded)
        return 1;
waiting:
    return 0;
}

void startActorDrop(Actor *actor)
{
    actor->flags |= 0x404a0;
    actor->flags &= ~ActorLanded;
    actor->lighting.motionFlags |= 1;
    actor->releasePhase = 0;
}

void finishActorDrop(Actor *actor)
{
    if (actor->flags & 0x400) {
        actor->flags &= ~0x60400;
        actor->stateFlags &= ~0x200;
    }
}

int stepJumpDrop(Actor *actor, float speed, float gravity)
{
    float offset;
    switch (actor->releasePhase) {
    case 0:
        actor->dropSpeed = speed;
        actor->dropAcceleration = gravity;
        actor->releasePhase = 1;
    }
    if (actor->stateFlags & 0x200) {
        if (actor->flags & ActorLanded) {
            offset = actor->landingPosition.y - actor->stagePosition.y;
            actor->lighting.position.y += offset;
            actor->stagePosition.y = actor->landingPosition.y;
            actor->flags &= ~ActorLanded;
            actor->stateFlags &= ~0x200;
            actor->dropSpeed = speed;
            if (actor->flags & AnimationEnded)
                return 1;
        } else {
            if (-(gameFlags & Timing50Hz ? 35.0f : 45.0f) > actor->dropSpeed)
                actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
            actor->movement.y += actor->dropSpeed;
            actor->dropSpeed += gameFlags & Timing50Hz ? gravity * 6.0f / 5.0f : gravity;
            if (actor->flags & AnimationEnded)
                return 2;
            goto waiting;
        }
    } else if (actor->flags & AnimationEnded)
        return 1;
waiting:
    return 0;
}

// This action can advance to another animation before the feet land.
int stepAirAnimation(Actor *actor, float speed, float gravity)
{
    int done = 0;
    float delta;
    switch (actor->releasePhase) {
    case 0:
        actor->dropSpeed = speed;
        actor->dropAcceleration = gravity;
        actor->releasePhase = 1;
    }
    if (actor->flags & AnimationEnded)
        done = 1;
    if (actor->stateFlags & 0x200) {
        if (actor->flags & ActorLanded) {
            delta = actor->landingPosition.y - actor->stagePosition.y;
            actor->lighting.position.y += delta;
            actor->stagePosition.y = actor->landingPosition.y;
            actor->flags &= ~ActorLanded;
            actor->stateFlags &= ~0x200;
            actor->dropSpeed = speed;
        } else {
            if (-(gameFlags & Timing50Hz ? 35.0f : 45.0f) > actor->dropSpeed)
                actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
            actor->movement.y += actor->dropSpeed;
            actor->dropSpeed += gameFlags & Timing50Hz ? gravity * 6.0f / 5.0f : gravity;
        }
    }
    return done;
}
