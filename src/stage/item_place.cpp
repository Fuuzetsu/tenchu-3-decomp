#include "actor_events.h"
#include "item_actions.h"
#include "item_flight.h"
#include "screen.h"

#define ITEM ((WorldItem *)data)

// Mines and fireworks share this callback. The action table selects
// which device to activate once placement succeeds.
void placeExplosive(void *data)
{
#include "item_place.inl"
}

void placePowderBox(void *data)
{
#define POWDER_BOX
#include "item_place.inl"
#undef POWDER_BOX
}

void placeTrap(void *data)
{
#define TRAP
#include "item_place.inl"
#undef TRAP
}

void placeColoredRice(void *data)
{
#define RICE
#include "item_place.inl"
#undef RICE
}

void landColoredRice(void *data)
{
    WorldItem *rice = ITEM;
    switch (ITEM->phase) {
    case 0:
        rice->bodyType = 2;
        rice->shape = 0;
        rice->lighting.position.w = 1.0f;
        copyVector(&rice->position, &rice->lighting.position);
        registerWorldItem(ITEM);
        rice->flags |= ActiveItem;
        ++ITEM->phase;
    }
    if (checkItemSupport(ITEM) == 2) {
        setItemAction(ITEM, throwWorldItem);
        rice->spawnMode = 9;
        ITEM->flags &= ~ActiveItem;
    }
    drawItemModel(ITEM);
    staggerItemContact(ITEM, 2, 0);
}
