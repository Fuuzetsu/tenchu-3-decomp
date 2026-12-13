#include "item_actions.h"
#include "screen.h"

#define ITEM ((WorldItem *)data)

void flashProjectile(WorldItem *item)
{
    if (!(item->flags & ItemFlashed)) {
        playItemFlash(item, &item->lighting.position);
        item->flags |= ItemFlashed;
        recordNoise(&item->lighting.position, 1000000.0f);
    }
}

void hitDart(void *data)
{
    switch (ITEM->phase) {
    case 0:
        playItemFlash(ITEM, &ITEM->lighting.position);
        ++ITEM->phase;
        retireWorldItem(ITEM);
    }
}

int checkMagazineContact(WorldItem *item)
{
    WorldItem *magazine = item;
    CollisionBody *source = itemContactSource(item);
    if (source) {
        setItemAction(item, bounceMagazine);
        scaleXYZInPlace(&item->surfaceNormal, -1.0f);
        return 1;
    }
    return 0;
}

#define MOVE_PROJECTILE(move, land, bounce)                                      \
    void move(WorldItem *item, const Vec4 *step)                                 \
    {                                                                            \
        int hit = moveWorldItem(item, step, &item->lighting.position,              \
                                &item->surfaceNormal, 0.0f, &item->lowFlags);      \
        copyVector(&item->position, &item->lighting.position);                    \
        if (hit & ItemHitFloor) {                                                \
            setItemAction(item, land);                                           \
            item->lighting.position.y -= 10.0f;                                  \
        } else if (hit) {                                                        \
            if (hit & ItemHitCeiling)                                            \
                item->displacement.y = 0.0f;                                     \
            setItemAction(item, bounce);                                         \
        }                                                                        \
    }

MOVE_PROJECTILE(moveShuriken, landShuriken, deflectShuriken)
MOVE_PROJECTILE(moveNeedle, landNeedle, deflectNeedle)
MOVE_PROJECTILE(moveMagazine, landMagazine, bounceMagazine)

void deflectShuriken(void *data)
{
    WorldItem *blade = ITEM;
    switch (ITEM->phase) {
    case 0:
        flashProjectile(ITEM);
        scaleXYZ(&ITEM->displacement, &ITEM->surfaceNormal, gameFlags & Timing50Hz ? 2.4f : 2.0f);
        ITEM->displacement.y = 12.0f;
        directionAngles(&blade->lighting.rotation, &ITEM->displacement);
        ITEM->flags &= ~IgnoreItemOwner;
        ++ITEM->phase;
    }
    moveShuriken(ITEM, &ITEM->displacement);
    drawSpinningItem(ITEM);
    projectItemShadow(ITEM);
}

void deflectNeedle(void *data)
{
    WorldItem *needle = ITEM;
    switch (ITEM->phase) {
    case 0:
        flashProjectile(ITEM);
        scaleXYZ(&ITEM->displacement, &ITEM->surfaceNormal, gameFlags & Timing50Hz ? 2.4f : 2.0f);
        ITEM->displacement.y = gameFlags & Timing50Hz ? 14.4f : 12.0f;
        ITEM->flags &= ~IgnoreItemOwner;
        ++ITEM->phase;
    }
    moveNeedle(ITEM, &ITEM->displacement);
    directionAngles(&needle->lighting.rotation, &ITEM->displacement);
    drawNeedle(ITEM);
    projectItemShadow(ITEM);
}

void bounceMagazine(void *data)
{
    WorldItem *magazine = ITEM;
    switch (ITEM->phase) {
    case 0:
        scaleXYZ(&ITEM->displacement, &ITEM->surfaceNormal, gameFlags & Timing50Hz ? 2.4f : 2.0f);
        ITEM->displacement.y = gameFlags & Timing50Hz ? 14.4f : 12.0f;
        ++ITEM->phase;
    }
    moveMagazine(ITEM, &ITEM->displacement);
    drawSpinningItem(ITEM);
    projectItemShadow(ITEM);
}

#define PREPARE_PICKUP()                                 \
    ITEM->shadow.center.x = ITEM->lighting.position.x;    \
    ITEM->shadow.center.y = ITEM->lighting.position.y;    \
    ITEM->shadow.center.z = ITEM->lighting.position.z;    \
    ITEM->shadow.center.w = ITEM->lighting.position.w;    \
    ITEM->shadow.center.y += 8.0f;                        \
    ITEM->radius = 5.0f;                                  \
    ITEM->height = -10.0f

#define DROP_IF_UNSUPPORTED()                               \
    if (checkItemSupport(ITEM) == 2) {                      \
        setItemAction(ITEM, throwWorldItem);                \
        ITEM->spawnMode = 9;                                \
        ITEM->flags &= ~ActiveItem;                         \
    }

void landShuriken(void *data)
{
    switch (ITEM->phase) {
    case 0:
        PREPARE_PICKUP();
        activateWorldItem(ITEM);
        registerWorldItem(ITEM);
        untrackWorldItem(ITEM, ITEM->alternateRingIndex);
        ITEM->alternate = drawWorldItem;
        ITEM->lighting.rotation.z = 0.0f;
        ITEM->lighting.rotation.x = 0.0f;
        ++ITEM->phase;
    }
    DROP_IF_UNSUPPORTED()
    drawItemModel(ITEM);
    reuseItemShadow(ITEM);
    staggerItemContact(ITEM, 2, 0);
}

void landNeedle(void *data)
{
    WorldItem *needle = ITEM;
    switch (ITEM->phase) {
    case 0:
        PREPARE_PICKUP();
        ITEM->lighting.rotation.x = 0.0f;
        untrackWorldItem(ITEM, ITEM->alternateRingIndex);
        ITEM->alternate = drawWorldItem;
        activateWorldItem(ITEM);
        registerWorldItem(ITEM);
        ++ITEM->phase;
    }
    DROP_IF_UNSUPPORTED()
    drawItemModel(ITEM);
    reuseItemShadow(ITEM);
    staggerItemContact(ITEM, 2, 0);
}

void landMagazine(void *data)
{
    WorldItem *magazine = ITEM;
    switch (ITEM->phase) {
    case 0:
        PREPARE_PICKUP();
        untrackWorldItem(ITEM, ITEM->alternateRingIndex);
        ITEM->alternate = drawWorldItem;
        unregisterWorldItem(ITEM);
        makeItemNoticeable(ITEM);
        activateWorldItem(ITEM);
        zeroVector(&ITEM->lighting.rotation);
        ++ITEM->phase;
    }
    DROP_IF_UNSUPPORTED()
    staggerItemContact(ITEM, 2, 0);
    drawItemModel(ITEM);
}
