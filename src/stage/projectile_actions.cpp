#include "item_use.h"
#include "linkage.h"

// The three middle rows survive in the table, though those items use
// dedicated handlers. Each row pairs two animations and two sounds.
DATA_SECTION ProjectileAction projectileActions[7] = {
    {103, 104,  5,   25,   54},
    {103, 104,  6,   25,   54},
    {200, 201,  7,   25,   54},
    {103, 104, 23,   25,   54},
    {219, 220, 26, 3129, 3124},
    {103, 104, 30,   25,   54},
    {103, 104, 25,   25,   54}
};

#define THROW_ITEM(index)                                          \
    switch (actor->phase) {                                        \
    case 0:                                                        \
        actor->projectile = &projectileActions[index];              \
        actor->landingBlend = 37;                                  \
        actor->itemMotion.cancelBlend = 38;                         \
    }                                                              \
    if (actor->stateFlags & 0x20000000)                             \
        throwLowProjectile(actor);                                 \
    else                                                           \
        throwProjectile(actor)

void useMagazine(Actor *actor)
{
    THROW_ITEM(6);
}

void useShuriken(Actor *actor)
{
    THROW_ITEM(0);
}

void usePinwheel(Actor *actor)
{
    THROW_ITEM(5);
}

void useNeedle(Actor *actor)
{
    THROW_ITEM(1);
}
