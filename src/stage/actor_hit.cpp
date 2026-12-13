#include "controller.h"
#include "enemy.h"
#include "fire_breath.h"
#include "gero.h"
#include "item_manager.h"

extern "C" float atanf(float x);

float relativeHitAngle(float x, float z, float heading)
{
    float angle;
    if (0.0f > z)
        angle = atanf(x / z);
    else if (z > 0.0f)
        angle = atanf(x / z) + 3.1415927f;
    else
        angle = 0.0f > x ? 1.5707964f : -1.5707964f;
    return turnHeading(angle, -heading);
}

// Direct actor contacts carry their own identity. Effects and equipment
// have different owner slots, and some stage hazards have no attacker.
Actor *attackOwner(CollisionBody *source)
{
    Actor *credit = (Actor *)source;
    WorldItem *sourceItem;
    ActorAttachment *attachment;
    if (source->category >= ItemCodeBase && source->category < 20000) {
        switch (source->category) {
        default:
            sourceItem = (WorldItem *)source;
            credit = sourceItem->spawnMode == 10 ? 0 : sourceItem->owner;
            break;
        case ItemCodeBase + 18:
        case ItemCodeBase + 31:
            attachment = (ActorAttachment *)source;
            if (attachment->owner)
                credit = attachment->owner->category == 13009 ? 0 : attachment->owner;
            else
                credit = 0;
            break;
        case 13000:
            credit = ((AttackBody *)source)->owner;
            break;
        case 13001:
            credit = ((GeroContact *)source)->owner;
            break;
        case ItemCodeBase + 32:
        case ItemCodeBase + 47:
        case 12000:
        case 13002:
        case 13003:
        case 13004:
        case 13005:
        case 13006:
        case 13007:
        case 13009:
        case 13010:
            credit = 0;
            break;
        case 11000:
            credit = 0;
        }
    }
    return credit;
}

void recordActorHit(Actor *actor, CollisionBody *source, unsigned flags)
{
    ActorImpact *hit;
    CollisionBody *body;
    if (!(flags & 1)) {
        hit = &actor->impact;
        if (source->category == ItemCodeBase + 2)
            body = ((WorldItem *)source)->owner;
        else
            body = source;
        hit->source = body;
        hit->offset.x = hit->source->position.x - actor->position.x;
        hit->offset.z = hit->source->position.z - actor->position.z;
        hit->offset.w = 0.0f;
        hit->offset.y = 0.0f;
        hit->angle = relativeHitAngle(hit->offset.x, hit->offset.z, actor->lighting.rotation.y);
        if (hit->angle >= -1.5707964f && 1.5707964f >= hit->angle)
            actor->combatFlags |= 0x40000000;
        else
            actor->combatFlags &= ~0x40000000;
        hit->unknown6f5 = 0;
        hit->category = source->category;
        hit->source = source;
    }
    actor->shotSubject = actor;
    actor->impactSource = source;
    actor->lastAttacker = attackOwner(source);
    if (onlineSessionActive()) {
        if (isPlayerActor(actor) && actor->lastAttacker) {
            actor->lastAttacker->previousHealth = actor->lastAttacker->health;
            displayActorHealth(actor->lastAttacker, actor, 1, actorEffect(actor) ? 1 : 0);
        }
    } else if (isPlayerActor(actor) && actor->lastAttacker && !isPlayerActor(actor->lastAttacker)) {
        actor->lastAttacker->previousHealth = actor->lastAttacker->health;
        displayActorHealth(actor->lastAttacker, actor, 1, actorEffect(actor) ? 1 : 0);
    }
}

void applyHitReaction(Actor *actor, CollisionBody *source, unsigned damageFlags)
{
    actor->previousHealth = actor->health;
    source->damageFlags = damageFlags;
    recordActorHit(actor, source, 0);
    actor->lighting.rotation.x = 0.0f;
    actor->impact.reaction = 1;
    actor->impact.count = 0;
    setActorBehavior(actor, 6);
    if (damageFlags & 0x10)
        setActorAction(actor, 81);
    else if (damageFlags & 4)
        setActorAction(actor, 75);
    else if (damageFlags & 2)
        setActorAction(actor, 73);
    else if (damageFlags & 0x1000)
        setActorAction(actor, 85);
    else if (damageFlags & 8)
        setActorAction(actor, 72);
    else if (damageFlags & 0x20)
        setActorAction(actor, 68);
    else
        setActorAction(actor, 71);
}
