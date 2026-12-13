#include "camera_control.h"
#include "explosion.h"
#include "item_actions.h"
#include "screen.h"
#include "wind.h"

void startItemExplosion(CollisionBody *source, Vec4 *position)
{
    createGust(position, 15.0f, 100.0f, 13.0f);
    shakeCamera(-1, 2, 0, position);
    playItemSound(source, 28, 0, 10);
    startExplosion(position);
    recordNoise(position, 6250000.0f);
}

#define ITEM ((WorldItem *)data)

void explodeGrenade(void *data)
{
    WorldItem *bomb = ITEM;
    switch (ITEM->phase) {
    case 0:
        bomb->lighting.renderFlags |= 0x400;
        ITEM->flags &= ~ItemHasFuse;
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->collisionFlags |= 5;
        ITEM->damageFlags = 0xcf0003;
        ITEM->damage = 50.0f;
        ITEM->height = -10.0f;
        startItemExplosion(ITEM, &bomb->lighting.position);
        ++ITEM->phase;
        bomb->actionTime = gameFlags & Timing50Hz ? 8 : 10;
    case 1:
        ITEM->radius += 15.0f;
        ITEM->height -= 20.0f;
        ITEM->position.y += 10.0f;
        staggerItemContact(ITEM, 0, 2);
        if (bomb->actionTime-- < 0) {
            ++ITEM->phase;
            bomb->actionTime = gameFlags & Timing50Hz ? 8 : 10;
        }
        break;
    case 2:
        staggerItemContact(ITEM, 0, 2);
        if (bomb->actionTime-- < 0)
            retireWorldItem(ITEM);
    }
}

void checkPinwheelTrigger(void *data)
{
    Actor *owner;
    if (!ITEM->owner)
        return;
    if (ITEM->flags == ItemReserved)
        return;
    owner = ITEM->owner;
    if (!(owner->pressedButtons & RightThumb))
        return;
    if (owner->stateFlags & 0x40880c0)
        return;
    if (!areaIsActive(&ITEM->position, &ITEM->areaLayer))
        return;
    owner->pressedButtons &= ~RightThumb;
    ITEM->flags |= ItemConsumed | ItemReserved;
    ITEM->bodyType = 0;
    setItemAction(ITEM, explodePinwheel);
    ITEM->postAction = emptyTask;
}

void explodePinwheel(void *data)
{
    WorldItem *current = ITEM;
    Vec4 offset;
    switch (ITEM->phase) {
    case 0:
        current->bodyType = 0;
        current->shape = 2;
        current->collisionFlags |= 5;
        current->damageFlags = 0xcf0003;
        current->radius = 10.0f;
        current->damage = 45.0f;
        current->actionTime = gameFlags & Timing50Hz ? 8 : 10;
        registerWorldItem(ITEM);
        if (current->hitBody) {
            if (current->lighting.parent) {
                jointPosition(&ITEM->position, current->lighting.parent, current->lighting.parentJoint);
            } else {
                copyVector(&current->position, &current->hitBody->position);
                addPosition(&current->position, &current->lighting.position);
                copyVector(&current->lighting.position, &current->position);
            }
        }
        startItemExplosion(ITEM, &current->position);
        ++ITEM->phase;
        break;
    case 1:
        current->radius = 140.0f;
        current->height = -160.0f;
        ITEM->position.y += 8.0f;
        if (current->actionTime-- > 0)
            break;
        ++ITEM->phase;
        current->actionTime = gameFlags & Timing50Hz ? 10 : 12;
    case 2:
        if (current->actionTime-- > 0)
            break;
        ++ITEM->phase;
    case 3:
        retireWorldItem(ITEM);
        return;
    }
    if (!current->hitBody) {
        scaleXYZ(&offset, &ITEM->surfaceNormal, current->radius);
        current->position.x = current->lighting.position.x + offset.x;
        current->position.z = current->lighting.position.z + offset.z;
    }
    staggerItemContact(ITEM, 0, 2);
}
