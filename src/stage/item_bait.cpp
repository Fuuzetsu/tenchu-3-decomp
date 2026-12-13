#include "item_actions.h"
#include "item_flight.h"
#include "screen.h"

extern "C" float acosf(float value);

void moveBait(WorldItem *item)
{
    int hit = moveWorldItem(item, &item->displacement, &item->lighting.position,
                            &item->surfaceNormal, 10.0f, &item->lowFlags);
    copyVector(&item->position, &item->lighting.position);
    if (hit & ItemHitFloor)
        setItemAction(item, landBait);
    else if (hit)
        setItemAction(item, bounceBait);
    else {
        ITEM_GRAVITY(item);
    }
}

#define ITEM ((WorldItem *)data)

void landBait(void *data)
{
    WorldItem *bait = ITEM;
    int bounces;
    float baseSpeed;
    switch (ITEM->phase) {
    case 0:
        bounces = 6;
        baseSpeed = 4.0f;
        // Retail keeps the original settings, then always chooses the lower pair.
        if (1) {
            bounces = 4;
            baseSpeed = 2.0f;
        }
        if (bait->timer++ < bounces) {
            bait->speed = randomUnit() * 1.5f + baseSpeed;
            bait->displacement.y = bait->bounceSpeed;
            bait->bounceSpeed *= randomUnit() * 0.2f + 0.5f;
            bait->displacement.w = 0.0f;
            ++ITEM->phase;
            ITEM->flags &= ~IgnoreItemOwner;
            if (gameFlags & Timing50Hz) {
                bait->speed *= 1.2f;
                bait->bounceSpeed *= 1.2f;
            }
        } else {
            ITEM->postAction = emptyTask;
            activateWorldItem(ITEM);
            ITEM->phase = 2;
            drawItemModel(ITEM);
            return;
        }
        break;
    case 2:
    case 3:
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, throwBait);
            bait->spawnMode = 9;
            ITEM->flags &= ~ActiveItem;
        }
        staggerItemContact(ITEM, 2, 0);
        drawItemModel(ITEM);
        return;
    }
    deflectItem(ITEM);
    STEP_ITEM_XZ(ITEM, bait);
    moveBait(ITEM);
    drawItemModel(ITEM);
    projectItemShadow(bait);
}

void bounceBait(void *data)
{
    WorldItem *bait = ITEM;
    switch (ITEM->phase) {
    case 0:
        bait->lighting.rotation.y = acosf(turnItemFromSurface(ITEM, &bait->velocity));
        bait->hitBody = 0;
        ITEM->speed *= 0.7f;
        ITEM->flags &= ~IgnoreItemOwner;
        ++ITEM->phase;
    }
    deflectItem(ITEM);
    STEP_ITEM_XZ(ITEM, bait);
    moveBait(ITEM);
    drawItemModel(ITEM);
    projectItemShadow(bait);
}

void throwBait(void *data)
{
    struct {
        Vec4 next;
        Actor *owner;
        float heading, sideAngle;
        WorldItem *body;
    } s;
    s.body = ITEM;
    s.owner = ITEM->owner;
    switch (ITEM->phase) {
    case 0:
        switch (s.body->spawnMode) {
        default:
            s.body->speed = 14.0f;
            s.heading = turnHeading(s.owner->lighting.rotation.y, 0.05235988f);
            break;
        case 1:
            s.body->speed = 7.0f;
            s.heading = turnHeading(s.owner->lighting.rotation.y, 2.792527f);
            s.sideAngle = wrapAngle(s.owner->lighting.rotation.y + 1.5707964f);
            s.body->position.x -= sine(s.sideAngle) * 20.0f;
            s.body->position.z -= cosine(s.sideAngle) * 20.0f;
            ITEM->flags |= ItemInFlight;
            break;
        case 2:
            s.body->speed = 7.0f;
            s.heading = turnHeading(s.owner->lighting.rotation.y, -2.792527f);
            s.sideAngle = wrapAngle(s.owner->lighting.rotation.y + 1.5707964f);
            s.body->position.x += sine(s.sideAngle) * 20.0f;
            s.body->position.z += cosine(s.sideAngle) * 20.0f;
            ITEM->flags |= ItemInFlight;
            break;
        case 8:
        case 9:
            s.body->speed = 0.0f;
            s.heading = s.owner->lighting.rotation.y;
        }
        if (gameFlags & Timing50Hz)
            s.body->speed *= 1.2f;
        s.body->timer = 0;
        s.body->postAction = spinDroppedItem;
        s.body->lighting.rotation.y = s.heading;
        s.body->lighting.rotation.x = 0.0f;
        aimThrownItem(ITEM, &s.body->velocity, s.heading);
        normalizedVector(&s.body->surfaceNormal, &s.body->velocity);
#include "item_release_y.inl"
        ++ITEM->phase;
        s.body->bodyType = 2;
        s.body->shape = 0;
        s.body->radius = 10.0f;
        ITEM->flags |= IgnoreItemOwner;
        s.body->hitBody = 0;
        makeItemNoticeable(ITEM);
        s.body->bounceSpeed = -4.0f;
    }
    deflectItem(ITEM);
    if (ITEM->flags & ItemInFlight) {
        STEP_ITEM_XZ(ITEM, s.body);
    } else {
        SWEEP_FROM_OWNER(ITEM, s.body, s.owner, s.next);
    }
    moveBait(ITEM);
    drawItemModel(ITEM);
    projectItemShadow(s.body);
}
