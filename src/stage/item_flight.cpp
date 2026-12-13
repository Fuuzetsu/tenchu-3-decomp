#include "item_actions.h"
#include "item_flight.h"
#include "screen.h"

#define ITEM ((WorldItem *)data)

void throwWorldItem(void *data)
{
    struct {
        int result;
        Vec4 next;
        Actor *owner;
        float angle;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        s.angle = turnHeading(ITEM->owner->rotation.y, 0.08726647f);
        itemHeading(&s.body->velocity, s.angle);
        ITEM->lighting.rotation.y = ITEM->owner->rotation.y;
        if (ITEM->category == ItemCodeBase + 51)
            ITEM->lighting.rotation.y = wrapAngle(ITEM->owner->rotation.y + 1.5707964f);
        switch (s.body->spawnMode) {
        default:
            s.body->speed = gameFlags & Timing50Hz ? 14.4f : 12.0f;
            s.body->displacement.y = -2.0f;
            break;
        case 9:
            s.body->speed = 0.0f;
            s.body->displacement.y = 1.0f;
        }
        s.body->displacement.w = 0.0f;
        s.body->bounceSpeed = -4.0f;
        ++ITEM->phase;
    }
    START_ITEM_STEP(ITEM, s.body, s.owner, s.next)
#define BODY s.body
#define RESULT s.result
#include "item_flight.inl"
#undef BODY
#undef RESULT
    drawItemModel(ITEM);
    projectItemShadow(s.body);
}

void bounceWorldItem(void *data)
{
    WorldItem *body = ITEM;
    int result;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags &= ~IgnoreItemOwner;
        turnItemFromSurface(ITEM, &body->velocity);
        ++ITEM->phase;
    }
    STEP_ITEM_XZ(ITEM, body);
#define BODY body
#define RESULT result
#include "item_flight.inl"
#undef BODY
#undef RESULT
    drawItemModel(ITEM);
    projectItemShadow(ITEM);
}

void bounceGrenade(void *data)
{
    WorldItem *body = ITEM;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags &= ~IgnoreItemOwner;
        turnItemFromSurface(ITEM, &body->velocity);
        ++ITEM->phase;
    }
    STEP_ITEM_XZ(ITEM, body);
    resolveItemMovement(ITEM);
    drawItemModel(ITEM);
    projectItemShadow(ITEM);
}

void tossBaitAside(void *data)
{
    WorldItem *current = ITEM;
    float angle;
    int result;
    switch (ITEM->phase) {
    case 0:
        current->speed = gameFlags & Timing50Hz ? 4.8f : 4.0f;
        angle = turnHeading(ITEM->owner->rotation.y, 1.5707964f);
        current->postAction = spinDroppedItem;
        current->lighting.rotation.y = angle;
        itemHeading(&current->velocity, angle);
        current->displacement.y = -6.0f;
        current->displacement.w = 0.0f;
        ++ITEM->phase;
        current->bodyType = 0;
        current->shape = 0;
        ITEM->flags &= ~ActiveItem;
        current->timer = 0;
    }
    STEP_ITEM_XZ(ITEM, current);
    result = moveWorldItem(current, &ITEM->displacement, &current->lighting.position,
                           &current->surfaceNormal, 10.0f, &current->lowFlags);
    copyVector(&current->position, &current->lighting.position);
    if (result & ItemHitFloor)
        setItemAction(ITEM, landBait);
    else if (result)
        setItemAction(ITEM, bounceBait);
    else {
        ITEM_GRAVITY(ITEM);
    }
    drawItemModel(ITEM);
    projectItemShadow(ITEM);
}
