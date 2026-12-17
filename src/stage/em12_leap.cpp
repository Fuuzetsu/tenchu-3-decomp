#include "actor_events.h"
#include "em12_actions.h"
#include "screen.h"

void stepEm12Leap(Actor *actor)
{
    float elapsed = (float)truncateFloat((float)actor->enemyDelay);
    if (gameFlags & Timing50Hz)
        elapsed *= 1.2f;
    actor->movement.y = -(actor->dropSpeed - actor->dropAcceleration * elapsed * elapsed);
    ++actor->enemyDelay;
    addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
    switch (actor->phaseFrame) {
    case 0:
        if (actor->movement.y > 0) {
            actor->flags |= 0x40000;
            ++actor->phaseFrame;
        }
    }
}

// Type 68 has a separate copy, including its own switch table.
#define LEAP_ACTION em12Leap
#include "em12_leap.inl"
#undef LEAP_ACTION

#define LEAP_ACTION em12Type68Leap
#include "em12_leap.inl"
#undef LEAP_ACTION
