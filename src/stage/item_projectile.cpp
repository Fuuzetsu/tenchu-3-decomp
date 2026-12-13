#include "item_actions.h"
#include "item_trail.h"
#include "screen.h"
#include "replay_effects.h"
#include "settings.h"

#define ITEM ((WorldItem *)data)

void throwShuriken(void *data)
{
#define SHURIKEN
#include "item_projectile.inl"
#undef SHURIKEN
}

void throwNeedle(void *data)
{
#define NEEDLE
#include "item_projectile.inl"
#undef NEEDLE
}

void fireBlowpipe(void *data)
{
#define DART
#include "item_projectile.inl"
#undef DART
}

void tossMagazine(void *data)
{
#define MAGAZINE
#include "item_projectile.inl"
#undef MAGAZINE
}

void fireBambooGun(void *data)
{
    WorldItem *current = ITEM;
    Vec4 contact;
    Actor *actor = current->owner;
    Vec4 end;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags |= IgnoreItemOwner;
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->damageFlags = 0x80002;
        ITEM->collisionFlags |= 5;
        ITEM->damage = 120.0f;
        ITEM->radius = 80.0f;
        ITEM->height = 100.0f;
        registerWorldItem(ITEM);
        aimDart(ITEM, &current->velocity);
        ITEM->displacement.w = 0.0f;
        ITEM->speed = gameFlags & Timing50Hz ? 72.0f : 60.0f;
        current->travelDistance = 0.0f;
        ITEM->alternate = emptyTask;
        ++ITEM->phase;
        if (actor)
            createGunFire(&actor->lighting, &current->surfaceNormal);
        end.x = current->surfaceNormal.x * ITEM->speed + current->position.x;
        end.z = current->surfaceNormal.z * ITEM->speed + current->position.z;
        current->displacement.x = end.x - actor->lighting.position.x;
        current->displacement.y = current->surfaceNormal.y * ITEM->speed;
        current->displacement.z = end.z - actor->lighting.position.z;
        current->position.x = actor->lighting.position.x;
        current->position.z = actor->lighting.position.z;
        ITEM->flags |= ItemInFlight;
        current->actionTime = 0;
        break;
    case 1:
        scaleXYZ(&ITEM->displacement, &current->surfaceNormal, ITEM->speed);
        current->travelDistance += ITEM->speed;
        if (current->travelDistance > 500.0f)
            ITEM->phase = 2;
        break;
    case 2:
        retireWorldItem(ITEM);
        return;
    }
    moveWorldItem(current, &current->displacement, &current->lighting.position, &contact, 100, &current->lowFlags);
    copyVector(&current->position, &current->lighting.position);
}
