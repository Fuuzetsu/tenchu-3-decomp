#include "damage_contact.h"

float adjustItemDamage(Actor *actor, float amount)
{
    if (actor->category >= 9000 && actor->category < 10000)
        amount *= 0.5f;
    return amount;
}

int launchesOnBlast(Actor *actor, float damage)
{
    return isPlayerActor(actor) || 1.0f > actor->health || (actor->stateFlags & 0x200) || damage > 20 ? 1 : 0;
}

int itemResistance(Actor *actor)
{
    if (actor->category >= 3000 && actor->category < 5100)
        return ImmuneToItemDamage;
    if (actor->category == 9200 && actor->type->character == 37)
        return RejectItem;
    return TakesItemDamage;
}

int resistsBarrier(Actor *actor)
{
    switch (actor->type->character) {
    default:
        break;
    case 62: case 73: case 74: case 75: case 100:
        return 1;
    }
    return 0;
}
