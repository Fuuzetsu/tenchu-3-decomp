#include "gero.h"
#include "body_list.h"
#include "enemy.h"
#include "item_manager.h"

void geroAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 0x20;
        actor->combatFlags |= 0x10000;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 117, 10);
        actor->lighting.renderFlags |= 0x60000;
        actor->phaseFrame = 0;
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 118, 6);
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        if (!(actor->lighting.frame % 16))
            createGeroContact(actor, 8, 0);
        ++actor->phaseFrame;
        if (actor->phaseFrame < 120)
            break;
        playActorAnimation(actor, 119, 6);
        ++actor->phase;
    case 3:
        ++actor->phase;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        releaseHorizontalAnchors(actor);
        finishActorAction(actor, 23);
        actor->stateFlags &= ~0x100;
        actor->flags &= ~0x20;
        actor->combatFlags &= ~0x10000;
        actor->lighting.renderFlags &= ~0x60000;
    }
}

GeroContact *createGeroContact(Actor *actor, float damage, unsigned flags)
{
    GeroContact *body = 0;
    GeroSpray *effect = createGeroSpray(&actor->lighting);
    if (effect) {
        body = (GeroContact *)createTask(updateGeroContact, 23000, sizeof(GeroContact), "ge_hit");
        if (body) {
            body->spray = effect;
            body->owner = actor;
            initBody(body, &effect->position[0], &actor->lighting.rotation, 40, 20, 13001);
            body->impactTime = 160;
            body->flags9a = 1;
            body->damageFlags = flags;
            body->damage = FLOAT_COMPONENT(damage);
            body->stop = 0;
            body->registered = 0;
            body->phase = 0;
        }
    }
    return body;
}

void updateGeroContact(void *data)
{
    GeroContact *body = (GeroContact *)data;
    GeroSpray *effect = body->spray;
    if (body->stop || (stageSignals & EndStage) || effect->life <= 2) {
        if (body->registered) {
            unregisterActor((Actor *)body);
            body->registered = 0;
        }
        body->update = retireGeroContact;
        body->phase = 0;
        return;
    }
    switch (body->phase) {
    case 0:
        body->bodyType = 0;
        body->shape = 2;
        body->collisionFlags = 0;
        assignActorSerial(body);
        registerActor((Actor *)body);
        body->registered = 1;
        ++body->phase;
    case 1:
        copyVector(&body->position, &effect->position[0]);
        staggerItemContact(body, 0, 2);
    }
}

void retireGeroContact(void *data)
{
    GeroContact *body = (GeroContact *)data;
    switch (body->phase) {
    case 0:
        ++body->phase;
        break;
    case 1:
        destroyTask((Task *)data);
        break;
    }
}
