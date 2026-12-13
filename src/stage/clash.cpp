#include "actor_contact.h"
#include "body_list.h"

void startBladeClash(Actor *target, Actor *instigator)
{
    setActorAction(target, 74);
    target->clash.opponent = instigator;
    target->shotTarget = instigator;
    target->shotSubject = target;
    target->combatFlags |= 64;
    target->flags |= ActorInEvent;
    if (target->lighting.modelId != 15)
        setAttachmentVisibility(&target->lighting, 1, 0);
}

int checkBladeClash(Actor *actor)
{
    struct {
        float limit;
        Actor *target;
        float reach;
        CollisionBody *body;
        float z, distance, angle;
        int i;
        float x, height;
    } s;
    if (actor->playerIndex)
        return 0;
    if (!(actor->flags & AttackActive))
        return 0;
    if (!(actor->damageFlags & 0x100000))
        return 0;
    s.reach = actor->radius + 80;
    for (s.i = 0; s.i < actorBodyCount; ++s.i) {
        s.body = actorBodies[s.i];
        if (!s.body)
            continue;
        s.target = (Actor *)s.body;
        if (!(s.target->flags & AttackActive))
            continue;
        if (!(s.target->damageFlags & 0x100000))
            continue;
        s.height = absoluteValue(actor->position.y - s.body->position.y);
        if (s.height > 3)
            continue;
        s.x = s.body->position.x - actor->position.x;
        s.z = s.body->position.z - actor->position.z;
        s.distance = s.x * s.x + s.z * s.z;
        s.limit = s.reach + s.body->radius;
        s.limit *= s.limit;
        if (s.distance > s.limit)
            continue;
        s.angle = turnHeading(s.target->lighting.rotation.y, -actor->lighting.rotation.y);
        if (!(s.angle <= -2.0943952f || s.angle >= 2.0943952f))
            continue;
        s.angle = relativeHitAngle(s.x, s.z, actor->lighting.rotation.y);
        if (!(s.angle >= -0.5235988f && s.angle <= 0.5235988f))
            continue;
        if (randomBelow(100) > 50) {
            s.body->damageFlags &= ~0x100000;
            continue;
        }
        if (actorSightBlocked(actor, s.target, 6))
            continue;
        setActorAction(actor, 74);
        actor->clash.opponent = (Actor *)s.body;
        endAttack(actor);
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->shotTarget = actor;
        actor->shotSubject = s.target;
        startBladeClash(s.target, actor);
        return 1;
    }
    return 0;
}
