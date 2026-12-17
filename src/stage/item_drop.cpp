#include "item_actions.h"
#include "item_hook.h"
#include "item_flight.h"
#include "replay_effects.h"
#include "screen.h"


void resolveItemMovement(WorldItem *item)
{
    int hit = moveWorldItem(item, &item->displacement, &item->lighting.position,
                            &item->surfaceNormal, 10.0f, &item->lowFlags);
    copyVector(&item->position, &item->lighting.position);
    if (hit & ItemHitFloor) {
        switch (item->category) {
        default:
            setItemAction(item, CONTACT_ACTION(item, ItemGround));
            break;
        case ItemCodeBase + 9:
        case ItemCodeBase + 11:
        case ItemCodeBase + 59:
            if (item->flags & ItemCanBounce)
                setItemAction(item, bounceDroppedItem);
            else
                setItemAction(item, CONTACT_ACTION(item, ItemGround));
            break;
        case ItemCodeBase + 2:
            setItemAction(item, returnHook);
            item->flags |= ItemCanBounce;
            break;
        case ItemCodeBase + 30:
            setItemAction(item, CONTACT_ACTION(item, ItemGround));
            item->lighting.position.y -= 20.0f;
            item->position.y -= 20.0f;
            item->radius = 10.0f;
            item->height = -10.0f;
            activateWorldItem(item);
            registerWorldItem(item);
            break;
        case ItemCodeBase + 22:
            setItemAction(item, settleWorldItem);
        }
    } else if (hit) {
        if (hit & ItemHitCeiling)
            item->displacement.y = 0.0f;
        setItemAction(item, CONTACT_ACTION(item, ItemObstacle));
        switch (item->category) {
        default:
            setItemAction(item, CONTACT_ACTION(item, ItemObstacle));
            break;
        case ItemCodeBase + 2:
            setItemAction(item, returnHook);
            item->flags |= ItemCanBounce;
            break;
        case ItemCodeBase + 30:
            if (!(item->flags & ItemOnSpecialWall)) {
                setItemAction(item, CONTACT_ACTION(item, ItemGround));
                activateWorldItem(item);
                registerWorldItem(item);
                break;
            }
            setItemAction(item, CONTACT_ACTION(item, ItemObstacle));
            item->radius = 10.0f;
            item->height = -10.0f;
            break;
        case ItemCodeBase + 22:
            setItemAction(item, bounceGrenade);
        }
    } else {
        ITEM_GRAVITY(item);
    }
}

#define ITEM ((WorldItem *)data)

void bounceDroppedItem(void *data)
{
    WorldItem *current = ITEM;
    switch (ITEM->phase) {
    case 0:
        if (current->timer-- > 0) {
            ITEM->speed = randomUnit() * 1.5f + 4.0f;
            ITEM->displacement.y = current->bounceSpeed;
            current->bounceSpeed = (randomUnit() * 0.2f + 0.5f) * current->bounceSpeed;
            ITEM->displacement.w = 0.0f;
            if (gameFlags & Timing50Hz)
                ITEM->speed *= 1.2f;
            ++ITEM->phase;
        } else {
            activateWorldItem(ITEM);
            registerWorldItem(ITEM);
            current->postAction = emptyTask;
            ITEM->phase = 2;
            drawItemModel(ITEM);
            return;
        }
        break;
    case 2:
    case 3:
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, throwBait);
            current->spawnMode = 9;
            ITEM->flags &= ~ActiveItem;
        }
        staggerItemContact(ITEM, 2, 0);
        drawItemModel(ITEM);
        return;
    }
    STEP_ITEM_XZ(ITEM, current);
    resolveItemMovement(ITEM);
    drawItemModel(ITEM);
    staggerItemContact(ITEM, 2, 0);
}

void updateDroppedItem(void *data)
{
    WorldItem *current = ITEM;
    Actor *actor;
    Vec4 next;
    switch (ITEM->phase) {
    case 0:
        current->bounceSpeed = -2.0f;
        switch (ITEM->category) {
        default:
            current->timer = 0;
            break;
        case ItemCodeBase + 5:
        case ItemCodeBase + 6:
        case ItemCodeBase + 15:
        case ItemCodeBase + 17:
        case ItemCodeBase + 18:
        case ItemCodeBase + 20:
        case ItemCodeBase + 25:
        case ItemCodeBase + 29:
        case ItemCodeBase + ItemId::DoorKey:
        case ItemCodeBase + 53:
            current->timer = 0;
            break;
        case ItemCodeBase + 8:
            current->timer = 3;
            return;
        case ItemCodeBase + 30:
            current->postAction = checkPinwheelTrigger;
            current->actionState = 0;
            break;
        case ItemCodeBase + 9:
            if (randomBelow(10) < 3 || (current->spawnMode != 5 && current->spawnMode != 7)) {
                startGrenadeTimer(ITEM);
                if (!(ITEM->flags & ItemHasFuse)) {
                    createFuse(&current->lighting, &current->lighting.position);
                    ITEM->flags |= ItemHasFuse;
                }
                current->timer = 0;
            } else {
                ITEM->flags |= ItemCanBounce;
                current->bounceSpeed = -2.0f;
                current->timer = 3;
            }
            break;
        case ItemCodeBase + 11:
            if (randomBelow(10) < 3) {
                current->postAction = updateSmokeBomb;
                current->actionTime = 0;
                current->timer = 0;
            } else {
                ITEM->flags |= ItemCanBounce;
                current->bounceSpeed = -2.0f - randomUnit();
                current->timer = randomBelow(3) + 2;
            }
            break;
        case ItemCodeBase + 59:
            if (randomBelow(10) < 3) {
                current->actionTime = 0;
                current->timer = 0;
            } else {
                ITEM->flags |= ItemCanBounce;
                current->bounceSpeed = -2.0f - randomUnit();
                current->timer = randomBelow(3) + 2;
            }
            break;
        case ItemCodeBase + 12:
            current->actionState = 0;
            ITEM->flags &= ~ItemReserved;
            makeItemNoticeable(ITEM);
            current->postAction = spinDroppedItem;
            current->timer = 0;
            current->lighting.rotation.y = current->heading;
            current->bounceSpeed = -2.0f - randomUnit();
        }
        itemHeading(&current->velocity, current->heading);
        switch (current->spawnMode) {
        case 5:
            current->speed = 3.0f;
            current->displacement.y = -8.0f - randomUnit();
            break;
        case 7:
            current->speed = 6.0f;
            current->displacement.y = -10.0f - randomUnit();
            break;
        default:
            current->speed = 4.0f;
            current->displacement.y = -9.0f - randomUnit();
        }
        current->displacement.w = 0.0f;
        if (gameFlags & Timing50Hz) {
            ITEM->speed *= 1.2f;
            current->displacement.y *= 1.2f;
        }
        ++ITEM->phase;
    }
    START_ITEM_STEP(ITEM, current, actor, next)
    resolveItemMovement(ITEM);
    drawItemModel(ITEM);
}
