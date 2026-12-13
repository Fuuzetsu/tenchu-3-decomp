#include "item_actions.h"
#include "item_flight.h"
#include "model_motion.h"
#include "screen.h"
#include "view.h"

void movePotion(WorldItem *item)
{
    int hit = moveWorldItem(item, &item->displacement, &item->lighting.position,
                            &item->surfaceNormal, 10.0f, &item->lowFlags);
    copyVector(&item->position, &item->lighting.position);
    if (hit & ItemHitFloor) {
        setItemAction(item, landPotion);
    } else if (hit) {
        if (hit & ItemHitCeiling)
            item->displacement.y = 0.0f;
        setItemAction(item, bounceWorldItem);
    } else {
        item->displacement.y += 0.5f;
    }
}

#define ITEM ((WorldItem *)data)

void tossPotion(void *data)
{
    WorldItem *current = ITEM;
    float direction;
    Actor *actor;
    Vec4 end;
    switch (ITEM->phase) {
    case 0:
        direction = turnHeading(current->owner->rotation.y, -2.792527f);
        itemHeading(&current->velocity, direction);
        ITEM->speed = gameFlags & Timing50Hz ? 8.4f : 7.0f;
        current->displacement.y = 8.0f;
        current->displacement.w = 0.0f;
        ++ITEM->phase;
        current->timer = 0;
    }
    START_ITEM_STEP_FROM(ITEM, current, actor, end, current)
    movePotion(ITEM);
    drawItemModel(ITEM);
    projectItemShadow(ITEM);
}

void landPotion(void *data)
{
    WorldItem *potion = ITEM;
    int stride;
    switch (ITEM->phase) {
    case 0:
        if (!potion->timer) {
            potion->bounceSpeed = -6.0f;
            potion->actionTime = 0;
        }
        ++potion->timer;
        if (potion->timer > 3) {
            ITEM->phase = 2;
            potion->lighting.rotation.x = 0.0f;
            potion->lighting.position.y -= 2.0f;
            potion->position.y -= 2.0f;
            break;
        }
        potion->verticalSpeed = randomUnit() * -2.0f + potion->bounceSpeed;
        potion->bounceSpeed *= 0.8f;
        potion->speed = randomUnit() * 1.0f + 1.4f;
        if (gameFlags & Timing50Hz) {
            potion->speed *= 1.2f;
            potion->verticalSpeed *= 1.2f;
        }
        potion->lighting.rotation.y = turnHeading(potion->rotation.y, randomUnit() * -3.1415927f);
        ++ITEM->phase;
    case 1:
        // Both horizontal components use the same sine.
        potion->displacement.x = -sine(potion->lighting.rotation.y) * potion->speed;
        potion->displacement.y = potion->verticalSpeed;
        potion->displacement.z = -sine(potion->lighting.rotation.y) * potion->speed;
        potion->verticalSpeed += 0.5f;
        potion->lighting.rotation.x = turnHeading(potion->lighting.rotation.x, 0.5235988f);
        movePotion(ITEM);
        break;
    case 2:
        if (!(ITEM->flags & ItemConsumed)) {
            potion->bodyType = 2;
            potion->shape = 0;
            registerWorldItem(ITEM);
            potion->lighting.rotation.z = 0.0f;
            potion->lighting.rotation.x = 0.0f;
            ITEM->flags |= ActiveItem;
            ITEM->phase = 4;
            break;
        }
        ITEM->phase = 3;
        break;
    case 4:
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, throwWorldItem);
            potion->spawnMode = 9;
            ITEM->flags &= ~ActiveItem;
        }
    }
    if (ITEM->flags & ItemConsumed) {
        if (potion->actionTime >= 40) {
            retireWorldItem(ITEM);
            return;
        }
        stride = potion->actionTime / 10 + 1;
    } else {
        stride = 1;
    }
    applyRotationX(&potion->lighting.transform, &identity, potion->lighting.rotation.x);
    applyRotationY(&potion->lighting.transform, &potion->lighting.transform, potion->lighting.rotation.y);
    translateMatrix(&ITEM->lighting.transform, &potion->lighting.transform, &potion->lighting.position);
    resetJointWorld(&ITEM->lighting);
    if (!(potion->actionTime++ % stride))
        drawItemModel(ITEM);
    projectItemShadow(ITEM);
    staggerItemContact(ITEM, 2, 0);
}
