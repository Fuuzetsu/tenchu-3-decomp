#include "enemy.h"
#include "fade.h"
#include "item_actions.h"
#include "item_flight.h"
#include "replay_effects.h"
#include "screen.h"

#define ITEM ((WorldItem *)data)

void bounceSmokeBomb(void *data)
{
    WorldItem *bomb = ITEM;
    float savedRadius;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags &= ~IgnoreItemOwner;
        turnItemFromSurface(ITEM, &bomb->velocity);
        ++ITEM->phase;
    }
    STEP_ITEM_XZ(ITEM, bomb);
    savedRadius = bomb->radius;
    bomb->radius = 10.0f;
    resolveItemMovement(ITEM);
    bomb->radius = savedRadius;
    drawItemModel(ITEM);
    projectItemShadow(ITEM);
}

#define LAND landSmokeBomb
void throwSmokeBomb(void *data)
{
#define INITIAL_ARC
#include "item_bomb_throw.inl"
#undef INITIAL_ARC
}

void landSmokeBomb(void *data)
{
#include "item_bomb_land.inl"
}
#undef LAND

#define FLASH_BOMB
#define LAND landFlashBomb
void throwFlashBomb(void *data)
{
#define INITIAL_ARC
#include "item_bomb_throw.inl"
#undef INITIAL_ARC
}

void landFlashBomb(void *data)
{
#include "item_bomb_land.inl"
}
#undef LAND
#undef FLASH_BOMB

#define GRENADE
#define LAND landGrenade
void throwGrenade(void *data)
{
#include "item_bomb_throw.inl"
}

void landGrenade(void *data)
{
    struct {
        int hit;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags &= ~IgnoreItemOwner;
        ITEM->radius = 5.0f;
        ITEM->height = -10.0f;
        if (!s.body->timer++)
            s.body->bounceSpeed = gameFlags & Timing50Hz ? -4.8f : -4.0f;
        if (s.body->timer < 5) {
            ITEM->speed = 4.0f;
            ITEM->displacement.y = s.body->bounceSpeed;
            s.body->bounceSpeed *= 0.6f;
            ITEM->displacement.w = 0.0f;
            ++ITEM->phase;
        } else {
            ITEM->shadow.center.x = ITEM->lighting.position.x;
            ITEM->shadow.center.y = ITEM->lighting.position.y;
            ITEM->shadow.center.z = ITEM->lighting.position.z;
            ITEM->shadow.center.w = ITEM->lighting.position.w;
            ITEM->shadow.center.y += 8.0f;
            ITEM->phase = 2;
            drawItemModel(ITEM);
            reuseItemShadow(ITEM);
            return;
        }
        break;
    case 2:
    case 3:
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, throwGrenade);
            s.body->spawnMode = 9;
            ITEM->flags &= ~ActiveItem;
        }
        drawItemModel(ITEM);
        reuseItemShadow(ITEM);
        return;
    }
    STEP_ITEM_XZ(ITEM, s.body);
#include "item_bomb_step.inl"
}
#undef LAND
#undef GRENADE
