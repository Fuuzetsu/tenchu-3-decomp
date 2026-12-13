#include "stage.h"

int damageActor(Actor *actor, float damage, CollisionBody *source, unsigned flags)
{
    int result = 0;
    if (actor->category >= 3000 && actor->category < 5100)
        actor->previousHealth = actor->health;
    else {
        actor->lastAttacker = (Actor *)source;
        result = applyActorDamage(actor, damage, source, flags);
    }
    return result;
}

int damageActor(Actor *actor, float damage, CollisionBody *source)
{
    return damageActor(actor, damage, source, 0);
}
