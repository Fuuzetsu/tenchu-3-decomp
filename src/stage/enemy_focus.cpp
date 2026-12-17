#include "enemy_behavior.h"
#include "screen.h"

int hitPlayerBody(Actor *actor)
{
    CollisionBody *body;
    if (!(actor->stateFlags & 0x100))
        return 0;
    body = actor->contact;
    if (!body)
        return 0;
    if (body->category >= 1 && body->category <= 4)
        return 1;
    return 0;
}

void movePointForward(Vec4 *point, float heading, float distance)
{
    point->x -= sine(heading) * distance;
    point->z -= cosine(heading) * distance;
}

void turnTowardTargetAtRate(Actor *actor, float speed)
{
    float angle, rate;
    if (!actor->enemyTarget)
        return;
    angle = headingTo(&actor->enemyTarget->position, &actor->position) - actor->lighting.rotation.y;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    if (gameFlags & Timing50Hz)
        rate = speed * 6.0f / 5.0f;
    else
        rate = speed;
    actor->lighting.rotation.y += angle * rate;
}

unsigned targetAttackMask(Actor *actor)
{
    unsigned flags = 0;
    Actor *target;
    if (!actor->enemyTarget)
        return flags;
    target = actor->enemyTarget;
    if (target->lighting.renderFlags & 0x400000)
        flags = target->lighting.renderFlags & 0xf0000;
    return flags;
}

int waitOnRestrictedGround(Actor *actor)
{
    if (actor->combatFlags & RestrictedGround) {
        if (actor->combatFlags & TargetVisible) {
            if (actor->targetDistance <= 300.0f)
                return 0;
            turnTowardTarget(actor);
        }
        return 1;
    }
    return 0;
}
