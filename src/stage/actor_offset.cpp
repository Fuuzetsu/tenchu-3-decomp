#include "item_use.h"
#include "enemy.h"

void startForwardOffset(Actor *actor, float distance, float step)
{
    actor->flags |= 0x40;
    actor->offsetGoal = distance;
    actor->forwardOffset = 0;
    actor->offsetStep = step;
}

void applyForwardOffset(Actor *actor, Vec4 *point)
{
    point->x -= sine(actor->lighting.rotation.y) * actor->forwardOffset;
    point->z -= cosine(actor->lighting.rotation.y) * actor->forwardOffset;
}

#define ORDER_LIMITS()                                          \
    if (actor->offsetStep > 0.0f) {                             \
        high = FLOAT_COMPONENT(actor->forwardOffset);            \
        low = FLOAT_COMPONENT(actor->offsetGoal);                \
    } else {                                                    \
        high = FLOAT_COMPONENT(actor->offsetGoal);               \
        low = FLOAT_COMPONENT(actor->forwardOffset);             \
    }

void advanceForwardOffset(Actor *actor)
{
    float high, low;
    actor->forwardOffset += actor->offsetStep;
    ORDER_LIMITS();
    if (high >= low) {
        actor->forwardOffset = actor->offsetGoal;
        actor->postAction = idleActor;
    }
}

void reverseForwardOffset(Actor *actor)
{
    float high, low;
    actor->forwardOffset -= actor->offsetStep;
    ORDER_LIMITS();
    if (low >= high) {
        actor->forwardOffset = actor->offsetGoal;
        actor->preAction = idleActor;
        actor->flags &= ~0x40;
    }
}
