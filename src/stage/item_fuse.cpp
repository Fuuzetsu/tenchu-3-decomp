#include "actor_events.h"
#include "body_list.h"
#include "item_actions.h"
#include "replay_effects.h"
#include "screen.h"

CollisionBody *itemContactSource(WorldItem *item)
{
    CollisionBody *source = item->source;
    short category;
    if (!source)
        return 0;
    if ((item->flags & IgnoreItemOwner) && source == item->owner)
        return 0;
    if (item->contactType)
        return source;
    source = contactPlayerOne(item, &category);
    if (source)
        return source;
    if (gameFlags & SplitScreen) {
        source = contactPlayerTwo(item, &category);
        if (source)
            return source;
    }
    source = findOtherContact(item, &category);
    if (source)
        return source;
    return 0;
}

#define ITEM ((WorldItem *)data)

void updateSmokeBomb(void *data)
{
    WorldItem *bomb = ITEM;
    if (bomb->actionTime++ == (gameFlags & Timing50Hz ? 13 : 16)) {
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->damageFlags = 0x8f0020;
        ITEM->collisionFlags |= 1;
        ITEM->damage = 10.0f;
        ITEM->radius = 100.0f;
        ITEM->height = -200.0f;
        registerWorldItem(ITEM);
        playActorSound(9, ITEM);
        createSmokeBall(&ITEM->lighting, &ITEM->lighting.position);
    } else if (bomb->actionTime == (gameFlags & Timing50Hz ? 50 : 60) * 5 + 16) {
        ITEM->phase = 3;
        return;
    }
    if (bomb->actionTime > 16 && bomb->actionTime < (gameFlags & Timing50Hz ? 50 : 60) * 5 + 16) {
        if (!(bomb->actionTime % 13))
            playItemSound(ITEM, 10, 1, 11);
        staggerItemContact(ITEM, 0, 2);
    }
}

void updateGrenadeTimer(void *data)
{
    WorldItem *bomb = ITEM;
    if (bomb->actionTime-- < 0) {
        ITEM->postAction = emptyTask;
        if (randomBelow(10) || ITEM->spawnMode == 10 || ITEM->spawnMode == 11) {
            setItemAction(ITEM, explodeGrenade);
        } else {
            bomb->lighting.renderFlags |= 0x400;
            ITEM->flags &= ~ItemHasFuse;
            activateWorldItem(ITEM);
            ++ITEM->phase;
        }
        return;
    }
    staggerItemContact(ITEM, 2, 0);
    if (itemContactSource(ITEM)) {
        setItemAction(ITEM, explodeGrenade);
        ITEM->postAction = emptyTask;
        return;
    }
    if (!(bomb->actionTime % 20))
        playItemSound(ITEM, 7, 2, 18);
}

void startGrenadeTimer(WorldItem *item)
{
    WorldItem *bomb = item;
    item->postAction = updateGrenadeTimer;
    bomb->actionTime = (short)(gameFlags & Timing50Hz ? 360.0f : 300.0f);
    item->flags |= IgnoreItemOwner;
    item->bodyType = 2;
    item->shape = 0;
    item->collisionFlags = 0;
    item->damage = 0.0f;
    item->radius = 20.0f;
    item->height = 40.0f;
    registerWorldItem(item);
}

float grenadeRebound(float speed)
{
    float amount = -0.42f >= speed ? -0.42f : speed;
    return 0.0f > amount ? amount * 26.0f : 1.6f;
}

int deflectGrenade(WorldItem *item)
{
    WorldItem *bomb = item;
    CollisionBody *source = itemContactSource(item);
    if (source) {
        if (bomb->hitBody == source)
            return 0;
        bomb->hitBody = source;
        item->flags &= ~IgnoreItemOwner;
        bomb->velocity.x = -((randomUnit() * 0.6f + 0.7f) * bomb->velocity.x);
        bomb->velocity.z = -((randomUnit() * 0.6f + 0.7f) * bomb->velocity.z);
        bomb->velocity.w = 0.0f;
        normalizeXYZ(&bomb->velocity);
        bomb->speed *= 0.7f;
        bomb->lighting.rotation.x = turnHeading(bomb->lighting.rotation.x, 3.1415927f);
        bomb->timer += 2;
        return 1;
    }
    return 0;
}
