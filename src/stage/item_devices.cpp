#include "actor_events.h"
#include "camera_control.h"
#include "item_actions.h"
#include "replay_effects.h"
#include "screen.h"
#include "wind.h"

#define ITEM ((WorldItem *)data)

void armMine(void *data)
{
    WorldItem *mine = ITEM;
    switch (ITEM->phase) {
    case 0:
        mine->bodyType = 2;
        mine->shape = 0;
        mine->radius = 10.0f;
        mine->damage = 45.0f;
        mine->lighting.position.w = 1.0f;
        copyVector(&mine->position, &mine->lighting.position);
        registerWorldItem(ITEM);
        ++ITEM->phase;
    case 1:
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, throwWorldItem);
            mine->spawnMode = 9;
            mine->flags &= ~ActiveItem;
        }
        staggerItemContact(ITEM, 2, 0);
        if (!itemContactSource(ITEM))
            break;
        ++ITEM->phase;
    case 2:
        mine->bodyType = 0;
        mine->shape = 2;
        mine->collisionFlags |= 5;
        mine->damageFlags = 0xcf0003;
        mine->actionTime = gameFlags & Timing50Hz ? 8 : 10;
        ++ITEM->phase;
        startItemExplosion(mine, &mine->lighting.position);
    case 3:
        mine->radius += 15.0f;
        mine->height -= 20.0f;
        staggerItemContact(ITEM, 0, 2);
        if (mine->actionTime-- > 0)
            return;
        ++ITEM->phase;
        mine->actionTime = gameFlags & Timing50Hz ? 8 : 10;
    case 4:
        staggerItemContact(ITEM, 0, 2);
        if (mine->actionTime-- > 0)
            return;
        ++ITEM->phase;
    case 5:
        retireWorldItem(ITEM);
        return;
    }
    drawItemModel(ITEM);
}

void armPowderBox(void *data)
{
    WorldItem *box = ITEM;
    switch (ITEM->phase) {
    case 0:
        box->fuseHeight = 22.0f;
        box->lighting.position.w = 1.0f;
        copyVector(&box->position, &box->lighting.position);
        box->position.x += sine(box->lighting.rotation.y) * 14.0f;
        box->position.z += cosine(box->lighting.rotation.y) * 14.0f;
        box->position.y -= box->fuseHeight;
        ++ITEM->phase;
        break;
    case 1:
        if (box->owner->animation != 157) {
            createFuse(&box->lighting, &box->position);
            ITEM->flags |= ItemHasFuse;
            ++ITEM->phase;
        }
        break;
    case 2:
        box->fuseHeight -= gameFlags & Timing50Hz ? 0.036f : 0.03f;
        box->position.y += gameFlags & Timing50Hz ? 0.036f : 0.03f;
        playItemSound(ITEM, 7, 2, 18);
        if (16.0f > box->fuseHeight) {
            box->lighting.renderFlags |= 0x400;
            ITEM->flags &= ~ItemHasFuse;
            box->bodyType = 0;
            box->shape = 2;
            box->collisionFlags |= 5;
            box->damageFlags = 0xcb0003;
            box->actionTime = gameFlags & Timing50Hz ? 8 : 10;
            createFireBurst(&box->position);
            createGust(&box->position, 15.0f, 100.0f, 13.0f);
            shakeCamera(-1, 2, 0, &box->position);
            playItemSound(box, 28, 0, 10);
            registerWorldItem(ITEM);
            ++ITEM->phase;
        }
        break;
    case 3:
        box->radius += 30.0f;
        box->height -= 20.0f;
        staggerItemContact(ITEM, 0, 2);
        if (box->actionTime-- > 0)
            return;
        if (350.0f > box->radius)
            box->radius = 350.0f;
        ++ITEM->phase;
        box->actionTime = gameFlags & Timing50Hz ? 16 : 20;
    case 4:
        staggerItemContact(ITEM, 0, 2);
        if (box->actionTime-- > 0)
            return;
        ++ITEM->phase;
    case 5:
        retireWorldItem(ITEM);
        return;
    }
    drawItemModel(ITEM);
}
