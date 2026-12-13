#include "item_actions.h"
#include "model_draw.h"
#include "replay_effects.h"

void giveWorldItem(WorldItem *item, Actor *owner, ModelLighting *model)
{
    if (item) {
        item->owner = owner;
        item->ownerAction = item->owner->action;
        setItemAction(item, itemDefinitions[item->category - ItemCodeBase].actions[ItemHeld]);
        item->flags |= ItemAttached;
    }
}

int itemOwnerMovedOn(WorldItem *item)
{
    return (unsigned short)item->ownerAction != item->owner->action;
}

#define ITEM ((WorldItem *)data)

void holdWorldItem(void *data)
{
    ModelLighting *model = &ITEM->owner->lighting;
    switch (ITEM->phase) {
    case 0:
        zeroVector(&ITEM->lighting.position);
        ITEM->lighting.position.w = 1.0f;
        zeroVector(&ITEM->lighting.rotation);
        ITEM->surfaceNormal.x = sine(model->rotation.x);
        ITEM->surfaceNormal.z = cosine(model->rotation.z);
        ITEM->surfaceNormal.w = 0.0f;
        ITEM->surfaceNormal.y = 0.0f;
        switch (model->modelId) {
        case 47:
            attachModel(&ITEM->lighting, model, 11, 0);
            break;
        default:
            attachModel(&ITEM->lighting, model, ITEM->joint, 0);
        }
        ITEM->flags |= ItemAttached;
        ITEM->phase = 1;
        switch (ITEM->category) {
        case ItemCodeBase + 27:
            ITEM->lighting.position.z = -10.0f;
        case ItemCodeBase + 23:
            ITEM->lighting.rotation.y = wrapAngle(ITEM->variant * -0.19634955f + -0.78539819f);
            ITEM->phase = 2;
            break;
        case ItemCodeBase:
        case ItemCodeBase + 1:
        case ItemCodeBase + 2:
            ITEM->lighting.rotation.x = -0.31415927f;
            ITEM->lighting.rotation.y = 1.5707964f;
            ITEM->lighting.position.y = 5.0f;
            ITEM->phase = 2;
            break;
        case ItemCodeBase + 30:
            ITEM->lighting.rotation.y = 3.1415927f;
            ITEM->lighting.position.y = 3.0f;
            ITEM->lighting.position.z = -20.0f;
            break;
        case ItemCodeBase + 6:
            ITEM->lighting.rotation.x = 0.0f;
            ITEM->lighting.rotation.y = 0.0f;
            ITEM->lighting.position.y = 5.0f;
            ITEM->lighting.position.z = -10.0f;
            break;
        case ItemCodeBase + 9:
            if (ITEM->spawnMode == 11) {
                createFuse(&ITEM->lighting, &ITEM->position);
                ITEM->flags |= ItemHasFuse;
                ITEM->phase = 7;
            }
        case ItemCodeBase + 3:
        case ItemCodeBase + 4:
        case ItemCodeBase + 14:
        case ItemCodeBase + 46:
        case ItemCodeBase + 48:
        case ItemCodeBase + 58:
            ITEM->lighting.rotation.x = 1.5707964f;
            ITEM->lighting.rotation.y = 0.0f;
            ITEM->lighting.position.y = 5.0f;
            if (model->modelId == 43) {
                if (ITEM->spawnMode == 11)
                    break;
                ITEM->flags |= ItemCulled;
                ITEM->phase = 3;
            }
            break;
        case ItemCodeBase + 12:
            ITEM->lighting.rotation.x = 1.5707964f;
            ITEM->lighting.rotation.y = 1.5707964f;
            ITEM->lighting.position.y = 5.0f;
            break;
        case ItemCodeBase + 26:
            attachModel(&ITEM->lighting, model, 5, 0);
            ITEM->flags |= ItemCulled;
            ITEM->phase = 2;
            break;
        case ItemCodeBase + 7:
            ITEM->lighting.position.x = -2.0f;
            ITEM->lighting.position.y = 3.0f;
            ITEM->lighting.position.z = 25.0f;
            ITEM->phase = 5;
            break;
        case ItemCodeBase + 8:
        case ItemCodeBase + 54:
        case ItemCodeBase + 55:
            ITEM->flags |= ItemCulled;
            ITEM->phase = 3;
            return;
        case ItemCodeBase + 15:
        case ItemCodeBase + 17:
        case ItemCodeBase + 20:
        case ItemCodeBase + 29:
            ITEM->flags |= ItemCulled;
            ITEM->phase = 4;
            return;
        default:
            ITEM->lighting.position.y = 3.0f;
        }
        break;
    case 1:
        if (itemOwnerMovedOn(ITEM)) {
            ITEM->flags &= ~ItemCulled;
            dropWorldItem(ITEM);
        }
        break;
    case 2:
        if (itemOwnerMovedOn(ITEM))
            retireWorldItem(ITEM);
        break;
    case 3:
        if (itemOwnerMovedOn(ITEM))
            retireWorldItem(ITEM);
        return;
    case 4:
        if (itemOwnerMovedOn(ITEM)) {
            dropWorldItem(ITEM);
            ITEM->flags &= ~ItemCulled;
        }
        return;
    case 7:
        jointPosition(&ITEM->position, &ITEM->owner->lighting, ITEM->joint);
        playItemSound(ITEM, 7, 2, 18);
    case 5:
        if (itemOwnerMovedOn(ITEM)) {
            if (ITEM->flags & ItemConsumed) {
                retireWorldItem(ITEM);
            } else {
                dropWorldItem(ITEM);
                ITEM->flags &= ~ItemCulled;
                return;
            }
        }
        break;
    case 6:
        if (itemOwnerMovedOn(ITEM)) {
            dropWorldItem(ITEM);
            ITEM->flags &= ~ItemCulled;
            return;
        }
    }
    if (!(ITEM->flags & ItemCulled))
        drawItemModel(ITEM);
}
