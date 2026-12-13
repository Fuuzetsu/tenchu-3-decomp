#include "knockback.h"
#include "screen.h"

void moveHeavyKnockback(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
    actor->speedDecay *= actor->slideSpeed;
    actor->movement.y -= actor->dropSpeed;
    if (-(gameFlags & Timing50Hz ? 35.0f : 45.0f) > actor->dropSpeed)
        actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
    actor->dropSpeed -= gameFlags & Timing50Hz ? actor->dropAcceleration * 6.0f / 5.0f : actor->dropAcceleration;
    if (actor->movement.y > 0) {
        actor->flags |= 0x40000;
        actor->flags &= ~ActorInEvent;
    }
}

void moveRisingHit(Actor *actor)
{
    float time = (float)truncateFloat((float)actor->fallDelay);
    if (gameFlags & Timing50Hz)
        time *= 1.2f;
    actor->movement.y = 0.0f - (actor->dropSpeed - actor->dropAcceleration * time * time);
    ++actor->fallDelay;
    addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
}

void moveFirstHit(Actor *actor)
{
    moveRisingHit(actor);
    if (actor->movement.y > 0) {
        actor->flags |= 0x40000;
        actor->flags &= ~ActorInEvent;
    }
}

void moveRepeatHit(Actor *actor)
{
    moveRisingHit(actor);
    if (actor->movement.y >= 0)
        actor->flags |= 0x40000;
}
