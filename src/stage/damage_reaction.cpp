#include "damage_contact.h"
#include "enemy.h"

float protectedDamage(Actor *actor, CollisionBody *source)
{
    if (!(actor->statusFlags & 1))
        return source->damage;
    if (source->damageFlags == 0x440000)
        return source->damage * 0.5f;
    if ((source->damageFlags & 0xf0000) == 0x30000)
        return source->damage * 0.3f;
    return source->damage * 0.7f;
}

void stepHitRecoil(Actor *actor)
{
    float step = sine(wrapAngle(actor->recoilPhase)) * 6;
    actor->recoilPhase += 1.5707964f;
    addActorMovement(actor, actor->lighting.rotation.y, step);
    if (actor->recoilPhase >= 12.566371f)
        actor->preAction = idleActor;
}

int simpleDamage(Actor *actor, CollisionBody *source)
{
    int hit = NoReaction;
    hit = applyActorDamage(actor, source->damage, source, 0) ? Defeat : Flinch;
    return hit;
}

int selectDamageReaction(Actor *actor, CollisionBody *source)
{
    if (isPlayerActor(actor))
        return playerDamage(actor, source);
    switch (actor->lighting.modelId) {
    case 40: case 42: case 53:
        return em05Damage(actor, source);
    case 41: case 55: case 56: case 57:
        return em06Damage(actor, source);
    case 27:
        return bs11Damage(actor, source);
    case 50:
        return em15Damage(actor, source);
    case 18:
        return bs03Damage(actor, source);
    case 47: case 48: case 49:
        return em12Damage(actor, source);
    case 58:
        return em22Damage(actor, source);
    case 71:
        return Flinch;
    default:
        return enemyDamage(actor, source);
    }
}
