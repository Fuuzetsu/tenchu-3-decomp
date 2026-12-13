#include "actor_events.h"
#include "item_actions.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"

#define ITEM ((WorldItem *)data)

void openTrap(void *data)
{
    WorldItem *trap = ITEM;
    Actor *victim;
    if (ITEM->phase >= 1 && trap->trappedActor &&
        (trap->trappedActor->lighting.renderFlags & 0x400)) {
        retireWorldItem(ITEM);
        return;
    }
    switch (ITEM->phase) {
    case 0:
        trap->bodyType = 0;
        trap->shape = 2;
        trap->collisionFlags |= 5;
        trap->damageFlags = 0xa0000;
        trap->radius = 10.0f;
        trap->damage = 10.0f;
        trap->lighting.position.w = 1.0f;
        trap->trappedActor = 0;
        copyVector(&trap->position, &trap->lighting.position);
        registerWorldItem(ITEM);
        ++ITEM->phase;
    case 1:
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, throwWorldItem);
            trap->spawnMode = 9;
            trap->flags &= ~ActiveItem;
        }
        staggerItemContact(ITEM, 0, 2);
        if (!(trap->flags & ItemTriggered))
            break;
        ++ITEM->phase;
    case 2:
        unregisterWorldItem(ITEM);
        playActorSound(56, trap);
        ++ITEM->phase;
        return;
    case 3:
        ITEM->flags |= ItemCulled;
        releaseLegacyModel(&ITEM->lighting);
        ++ITEM->phase;
    case 4:
        initSharedModel(&ITEM->lighting, 0, 0, &legacyItems[62], 0);
        ++ITEM->phase;
        ITEM->lighting.viewDetail[1] = 128;
        ITEM->lighting.viewDetail[0] = 128;
        ITEM->lighting.unknown166 = 30;
        zeroVector(&ITEM->lighting.rotation);
        zeroVector(&ITEM->lighting.position);
        ITEM->lighting.position.w = 1.0f;
        attachModel(&ITEM->lighting, &trap->trappedActor->lighting, 24, 0);
        ITEM->flags |= ItemAttached;
        ITEM->flags &= ~ItemCulled;
    case 5:
        victim = trap->trappedActor;
        if (victim->action != 89) {
            trap->actionTime = 0;
            ++ITEM->phase;
        }
        break;
    case 6:
        ITEM->lighting.lightScale.w -= gameFlags & Timing50Hz ? 1.68f : 1.4f;
        if (10.0f > ITEM->lighting.lightScale.w)
            retireWorldItem(ITEM);
        ++trap->actionTime;
        if (!(trap->actionTime % 4))
            return;
    }
    drawItemModel(ITEM);
}

void breakEgg(void *data)
{
    WorldItem *egg = ITEM;
    switch (ITEM->phase) {
    case 0:
        copyVector(&ITEM->position, &ITEM->lighting.position);
        ++ITEM->phase;
        return;
    case 1:
        ITEM->flags |= ItemCulled;
        releaseLegacyModel(&ITEM->lighting);
        ++ITEM->phase;
    case 2:
        initSharedModel(&ITEM->lighting, 0, 0, &legacyItems[63], 0);
        ITEM->lighting.viewDetail[1] = 128;
        ITEM->lighting.viewDetail[0] = 128;
        ITEM->lighting.unknown166 = 30;
        copyVector(&ITEM->lighting.position, &ITEM->position);
        egg->actionTime = gameFlags & Timing50Hz ? 116 : 140;
        ITEM->flags &= ~ItemCulled;
        ++ITEM->phase;
    case 3:
        if (--egg->actionTime < 0)
            ++ITEM->phase;
        break;
    case 4:
        ITEM->lighting.lightScale.w -= gameFlags & Timing50Hz ? 1.68f : 1.4f;
        if (10.0f > ITEM->lighting.lightScale.w) {
            retireWorldItem(ITEM);
            return;
        }
        ++egg->actionTime;
        if (!(egg->actionTime % 4))
            return;
    }
    drawItemModel(ITEM);
}
