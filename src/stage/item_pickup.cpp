#include "enemy.h"
#include "item_actions.h"
#include "screen.h"

unsigned short bundleAlternatives[6] = {10010, 10003, 10011, 10009, 10005, 0};

int classifyItemContact(Actor *actor, CollisionBody *body)
{
    if (body->category >= ItemCodeBase && body->category < ItemCodeBase + 34)
        return 1;
    if (body->category < ItemCodeBase + 41)
        return 3;
    if (body->category < 11000)
        return 1;
    if (body->category < 20000)
        return 2;
    return 0;
}

int canEatBait(Actor *actor)
{
    if (actor->combatFlags & 0x8000)
        return 0;
    if (actor->ateBait)
        return 0;
    return 1;
}

int selectBundleItem(Actor *actor, WorldItem *item)
{
    unsigned short code = item->contents;
    int choice;
    for (choice = 0; choice <= 5; ++choice) {
        if (code == ItemCodeBase + 5 && !(gameFlags & SplitScreen) && actor->type->character == 2)
            code = ItemCodeBase + 6;
        if (canCarryItem(code, &actor->bag)) {
            item->contents = code;
            return 1;
        }
        // Retail unconditionally stops before the alternate item search.
        if (1)
            return 0;
        switch (code) {
        case ItemCodeBase + 22:
        case ItemCodeBase + 36:
        case ItemCodeBase + 39:
        case ItemCodeBase + 45:
            return 0;
        }
        if (item->flags & FromLoadout)
            return 0;
        code = bundleAlternatives[choice];
    }
    return 0;
}

int pickupRestriction(int character)
{
    switch (character) {
    case 10:
    case 37:
    case 76:
    case 77:
    case 78:
        return 1;
    case 57:
    case 58:
    case 59:
    case 61:
    case 63:
    case 72:
        return 2;
    }
    return 0;
}

#define SHOW_FULL_BAG(actor)          \
    (actor)->bag.pickupStatus = 0;     \
    (actor)->bag.pickupTimer = 60

int canPickUpItem(Actor *actor, WorldItem *item)
{
    int code = item->category;
    switch (code) {
    case ItemCodeBase + 56:
    case ItemCodeBase + 57:
        return 1;
    case ItemCodeBase + 32:
    case ItemCodeBase + ItemId::Bow:
    case ItemCodeBase + 47:
        return 0;
    case ItemCodeBase + 53:
        if (!selectBundleItem(actor, item)) {
            SHOW_FULL_BAG(actor);
            return 0;
        }
        return 1;
    default:
        if (!canCarryItem(item->category, &actor->bag)) {
            SHOW_FULL_BAG(actor);
            return 0;
        }
        return 1;
    }
}

void reserveEquipment(WorldItem *item, Actor *actor)
{
    item->owner = actor;
    item->ownerAction = actor->action;
    item->flags |= ItemReserved;
    item->phase = 0;
}

int checkItemContact(Actor *actor)
{
    int canCarry;
    WorldItem *object, *candidate;
    if (1.0f > playerActors[0]->health)
        return 0;
    if ((gameFlags & SplitScreen) && 1.0f > playerActors[1]->health)
        return 0;
    if (actor->category == 3400)
        return 0;
    if ((unsigned)actor->action >= 17)
        return 0;
    object = (WorldItem *)actor->source;
    if (!object)
        return 0;
    if (actor->contactType)
        return 0;
    if (classifyItemContact(actor, object) == 1) {
        candidate = object;
        if (candidate->flags & ActiveItem) {
            if (candidate->flags & ItemReserved)
                return 0;
            switch (object->category) {
            case ItemCodeBase + 32:
            case ItemCodeBase + 47:
                switch (actor->type->character) {
                case 100:
                    return 0;
                }
            case ItemCodeBase + ItemId::Bow:
                if (!isPlayerActor(actor))
                    return 0;
                if (!canCarryItem(object->category, &actor->bag)) {
                    SHOW_FULL_BAG(actor);
                    return 0;
                }
                setActorAction(actor, 25);
                reserveEquipment(candidate, actor);
                break;
            case ItemCodeBase + 12:
                if (isPlayerActor(actor)) {
                    if (!canCarryItem(object->category, &actor->bag)) {
                        SHOW_FULL_BAG(actor);
                        return 0;
                    }
                    setActorAction(actor, 25);
                    reserveWorldItem(candidate, actor, &actor->lighting, 0);
                } else {
                    if (actor->lighting.modelId == 43 || actor->lighting.modelId == 54)
                        goto ordinary;
                    if (!canEatBait(actor)) {
                        discardBait(object, actor, &actor->lighting);
                        return 0;
                    }
                    switch (pickupRestriction(actor->type->character)) {
                    case 1:
                        return 0;
                    case 0:
                        actor->baitOwner = object->owner;
                        break;
                    case 2:
                        actor->baitOwner = 0;
                    }
                    setActorAction(actor, 70);
                    reserveWorldItem(candidate, actor, &actor->lighting, 1);
                }
                break;
            default:
            ordinary:
                if (pickupRestriction(actor->type->character))
                    return 0;
                if (object->category == ItemCodeBase + 53)
                    canCarry = selectBundleItem(actor, object);
                else
                    canCarry = canCarryItem(object->category, &actor->bag);
                if (!canCarry) {
                    if (isPlayerActor(actor)) {
                        SHOW_FULL_BAG(actor);
                    }
                    return 0;
                }
                // Funds skip the ordinary bag and character limits.
            case ItemCodeBase + 56:
            case ItemCodeBase + 57:
                setActorAction(actor, 25);
                reserveWorldItem(candidate, actor, &actor->lighting, 0);
            }
            actor->interactionItem = object;
            return 8;
        }
    }
    return 0;
}
