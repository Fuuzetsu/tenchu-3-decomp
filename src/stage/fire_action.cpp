#include "fire_breath.h"
#include "actor_events.h"
#include "body_list.h"
#include "enemy.h"
#include "screen.h"

void cancelFireBreath(Actor *actor)
{
    if (actor->enemyEffects[3]) {
        stopFireBreath((FireBreath *)actor->enemyEffects[3]);
        actor->enemyEffects[3] = 0;
    }
}

void fireBreathAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 0x20;
        actor->combatFlags |= 0x30000;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 119, 10);
        actor->releasePhase = 0;
        actor->phaseFrame = 0;
        ++actor->phase;
    case 1:
        if (actor->lighting.frame < (gameFlags & Timing50Hz ? 34 : 41))
            break;
        actor->enemyEffects[3] = (Task *)createFireBreath(&actor->lighting, gameFlags & Timing50Hz ? 98 : 118);
        playActorSound(0xc76, actor);
        ++actor->phase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 120, 6);
        ++actor->phase;
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phaseFrame;
        if (actor->phaseFrame < (gameFlags & Timing50Hz ? 100 : 120) - (gameFlags & Timing50Hz ? 34 : 41))
            break;
        playActorAnimation(actor, 121, 6);
        ++actor->phase;
    case 4:
        if (actor->lighting.frame < (gameFlags & Timing50Hz ? 12 : 15))
            break;
        if (actor->enemyEffects[3]) {
            stopFireBreath((FireBreath *)actor->enemyEffects[3]);
            actor->enemyEffects[3] = 0;
        }
        ++actor->phase;
    case 5:
        if (!(actor->flags & AnimationEnded))
            break;
        releaseActorAnchors(actor);
        finishActorAction(actor, 71);
        actor->flags &= ~0x20;
        actor->combatFlags &= ~0x30000;
    }
    turnTowardTarget(actor);
    if (actor->releasePhase < (gameFlags & Timing50Hz ? 98 : 118) && actor->enemyEffects[3]) {
        ++actor->releasePhase;
        if (!(actor->releasePhase % (gameFlags & Timing50Hz ? 13 : 16)))
            emitFirePulse(actor);
    }
}

void initAttackBody(AttackBody *body, Actor *owner, float damage, float radius,
                    float height, unsigned flags, signed char shape)
{
    body->owner = owner;
    body->category = 13000;
    body->bodyType = 0;
    body->shape = shape;
    body->flags9a = 1;
    body->damageFlags = flags;
    body->collisionFlags = 5;
    body->damage = FLOAT_COMPONENT(damage);
    body->radius = FLOAT_COMPONENT(radius);
    body->height = FLOAT_COMPONENT(height);
}

void emitFirePulse(Actor *actor)
{
    FirePulse *pulse = 0;
    pulse = (FirePulse *)createTask(updateFirePulse, 9300, sizeof(FirePulse), "FIRE7");
    if (pulse) {
        initBody(pulse, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&pulse->position, &actor->lighting, 10);
        initAttackBody(pulse, actor, 4, 10, 0, 0xc00000, 3);
        assignActorSerial(pulse);
        pulse->direction.x = -sine(actor->lighting.rotation.y);
        pulse->direction.z = -cosine(actor->lighting.rotation.y);
        pulse->direction.y = 0;
        pulse->direction.w = 1;
        pulse->speed = gameFlags & Timing50Hz ? 12.0f : 10.0f;
        pulse->phase = 0;
        pulse->distance = 0;
        registerActor((Actor *)pulse);
    }
}

void updateFirePulse(void *data)
{
    FirePulse *body = (FirePulse *)data;
    Vec4 delta;
    if ((stageSignals & EndStage) || body->phase >= 4) {
        unregisterActor((Actor *)body);
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        ++body->phase;
    case 1:
        scaleXYZ(&delta, &body->direction, body->speed);
        if (body->distance >= 200)
            ++body->phase;
        break;
    case 2:
        unregisterActor((Actor *)body);
    case 3:
        ++body->phase;
        return;
    }
    addPosition(&body->position, &delta);
    body->distance += body->speed;
    body->radius += 4;
}
