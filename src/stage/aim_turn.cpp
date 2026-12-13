#include "item_use.h"
#include "enemy.h"

extern "C" float atanf(float x);

float headingFromOffset(float x, float z)
{
    float angle;
    if (0.0f > z) {
        angle = atanf(x / z);
        return turnHeading(angle, 0);
    } else if (z > 0.0f) {
        angle = atanf(x / z);
        return turnHeading(angle, 3.1415927f);
    } else {
        return 0.0f > x ? 1.5707964f : -1.5707964f;
    }
}

float headingTo(float targetX, float targetZ, float sourceX, float sourceZ)
{
    float x = targetX - sourceX;
    float z = targetZ - sourceZ;
    float angle;
    if (0.0f > z)
        angle = turnHeading(atanf(x / z), 0);
    else if (z > 0.0f)
        angle = turnHeading(atanf(x / z), 3.1415927f);
    else
        angle = 0.0f > x ? 1.5707964f : -1.5707964f;
    return angle;
}

#define TURN_AIM(comparison)                                                             \
    actor->turned += actor->turnStep;                                                     \
    if (actor->turnGoal comparison actor->turned) {                                       \
        actor->postAction = idleActor;                                       \
        actor->turnStep = actor->turnGoal - actor->turned + actor->turnStep;              \
    }                                                                                    \
    actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + actor->turnStep); \
    actor->turnStep *= 0.8f

void turnAimNegative(Actor *actor)
{
    TURN_AIM(>=);
}

void turnAimPositive(Actor *actor)
{
    TURN_AIM(<=);
}

int turnToAim(Actor *actor)
{
    actor->turned = 0.0f;
    actor->turnGoal = turnHeading(actor->turnGoal, -actor->lighting.rotation.y);
    if (0.0f > actor->turnGoal) {
        actor->turnStep = -0.34906587f;
        actor->postAction = turnAimNegative;
        return 0;
    } else {
        actor->turnStep = 0.34906587f;
        actor->postAction = turnAimPositive;
        return 1;
    }
}
