#include "actor_fall.h"
#include "attack_target.h"
#include "body_list.h"
#include "enemy.h"
#include "screen.h"

int contactTargetAngle(Actor *actor, CollisionBody *target, float *angle)
{
    float x, z;
    x = target->position.x - actor->position.x;
    z = target->position.z - actor->position.z;
    *angle = relativeHitAngle(x, z, actor->lighting.rotation.y);
    if (target->health < 1)
        return 0;
    return *angle >= -3.1415927f && *angle <= 3.1415927f;
}

void retainAttackTarget(Actor *actor, CollisionBody *other)
{
    AttackSequence *seq = &actor->attack;
    int keep, next;
    float currentAngle, newAngle;
    keep = next = 0;
    if (seq->target)
        keep = contactTargetAngle(actor, seq->target, &currentAngle);
    next = contactTargetAngle(actor, other, &newAngle);
    if (!keep && !next)
        seq->target = 0;
    else if (keep && next)
        seq->turn = FLOAT_COMPONENT(currentAngle);
    else if (!keep && next) {
        seq->target = other;
        seq->turn = FLOAT_COMPONENT(newAngle);
    } else
        seq->turn = FLOAT_COMPONENT(currentAngle);
}

void checkAttackContact(Actor *actor)
{
    CollisionBody *other;
    if (!(actor->stateFlags & 0x100))
        return;
    if (!(actor->flags & 0x200))
        return;
    other = actor->contact;
    if (!other)
        return;
    if (isPlayerActor(actor)) {
        if ((other->category >= 1000 && other->category < 10000) ||
            (other->category >= 1 && other->category <= 4)) {
            if (((Actor *)other)->type->character == 10)
                return;
            retainAttackTarget(actor, other);
        }
    } else if (other->category >= 1 && other->category <= 4) {
        if (((Actor *)other)->type->character == 10)
            return;
        retainAttackTarget(actor, other);
    }
}

CollisionBody *scanAttackTargets(Actor *actor, CollisionBody **bodies, int count)
{
    struct {
        float limit;
        Actor *candidate;
        float reach;
        CollisionBody *body;
        AttackSequence *attack;
        float z, distance, angle, best;
        int i;
        float x;
    } s;
    s.attack = &actor->attack;
    s.best = 0;
    s.attack->target = 0;
    s.reach = actor->radius + 240;
    for (s.i = 0; s.i < count; ++s.i) {
        s.body = bodies[s.i];
        if (!s.body)
            continue;
        if (!(s.body->category >= 1000 && s.body->category < 10000) &&
            !(s.body->category >= 1 && s.body->category <= 4))
            continue;
        if (((Actor *)s.body)->type->character == 10)
            return 0;
        if (absoluteValue(actor->position.y - s.body->position.y) >= 200)
            continue;
        s.candidate = (Actor *)s.body;
        if (s.candidate->stateFlags & 0x8480)
            continue;
        s.x = s.body->position.x - actor->position.x;
        s.z = s.body->position.z - actor->position.z;
        s.distance = s.x * s.x + s.z * s.z;
        s.limit = s.reach + s.body->radius;
        s.limit *= s.limit;
        if (s.distance > s.limit)
            continue;
        if (s.attack->target && s.distance >= s.best)
            continue;
        s.angle = relativeHitAngle(s.x, s.z, actor->lighting.rotation.y);
        if (!(s.angle >= -1.0471976f && s.angle <= 1.0471976f))
            continue;
        s.attack->target = s.body;
        s.attack->turn = FLOAT_COMPONENT(s.angle);
        s.best = FLOAT_COMPONENT(s.distance);
    }
    return s.attack->target;
}

CollisionBody *findAttackTarget(Actor *actor)
{
    int count;
    CollisionBody **bodies;
    CollisionBody *target = 0;
    count = actorBodyCount;
    bodies = actorBodies;
    target = scanAttackTargets(actor, bodies, count);
    if (isVersusStage() && !target) {
        count = 1;
        bodies = actor->playerIndex == 0 ? &playerBodies[1] : &playerBodies[0];
        target = scanAttackTargets(actor, bodies, count);
    }
    return target;
}

#define TURN_STEP (gameFlags & Timing50Hz ? 0.25132743f : 0.20943952f)

void turnAttackPositive(Actor *actor)
{
    AttackSequence *attack = &actor->attack;
    if (actor->stateFlags & 0x100) {
        attack->turn -= TURN_STEP;
        if (attack->turn <= 0) {
            actor->postAction = idleActor;
            return;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + TURN_STEP);
    } else
        actor->postAction = idleActor;
}

void turnAttackNegative(Actor *actor)
{
    AttackSequence *attack = &actor->attack;
    if (actor->stateFlags & 0x100) {
        attack->turn += TURN_STEP;
        if (attack->turn >= 0) {
            actor->postAction = idleActor;
            return;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y - TURN_STEP);
    } else
        actor->postAction = idleActor;
}

void aimPlayerAttack(Actor *actor)
{
    if (isPlayerActor(actor) && findAttackTarget(actor)) {
        if (actor->attack.turn < 0)
            actor->postAction = turnAttackNegative;
        else
            actor->postAction = turnAttackPositive;
    }
}

void turnTowardStick(Actor *actor, float limit)
{
    float step, delta;
    delta = wrapAngle(actor->stickHeading - actor->lighting.rotation.y);
    if (absoluteValue(delta) > 2.3561945f)
        return;
    if (delta <= -limit)
        step = -limit;
    else if (delta >= limit)
        step = FLOAT_COMPONENT(limit);
    else
        step = FLOAT_COMPONENT(delta);
    actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + step);
}
