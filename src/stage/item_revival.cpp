#include "actor_events.h"
#include "item_actions.h"
#include "item_flight.h"
#include "screen.h"

extern "C" float acosf(float value);

#define ITEM ((WorldItem *)data)
#define GROUND landRevivalItem
#define OBSTACLE bounceRevivalItem
#define FLAG_OWNER ITEM
#define KEEP_CEILING_SPEED

void updateRevivalContact(void *data)
{
    WorldItem *charm = ITEM;
    if (ITEM->flags & ItemTriggered) {
        ITEM->lighting.lightScale.w -= 0.8f;
        if (10.0f >= ITEM->lighting.lightScale.w) {
            unregisterWorldItem(ITEM);
            retireWorldItem(ITEM);
            ITEM->postAction = emptyTask;
            return;
        }
    }
    if (charm->actionTime-- > 0)
        staggerItemContact(ITEM, 0, 2);
    else
        unregisterWorldItem(ITEM);
}

struct RevivalStep {
    int hit;
    WorldItem *body;
};

void useRevivalItem(void *data)
{
    RevivalStep s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        s.body->speed = 0.0f;
        s.body->timer = 0;
        s.body->actionTime = (gameFlags & Timing50Hz ? 50 : 60) * 3;
        copyVector(&s.body->position, &ITEM->owner->position);
        copyVector(&s.body->lighting.position, &s.body->position);
        s.body->lighting.rotation.y = s.body->rotation.y;
        zeroVector(&s.body->velocity);
        s.body->displacement.y = 0.0f;
        s.body->displacement.w = 0.0f;
        s.body->bounceSpeed = -4.0f;
        ITEM->postAction = emptyTask;
        ITEM->spawnMode = 0;
        s.body->actionTime = gameFlags & Timing50Hz ? 50 : 60;
        ITEM->flags &= ~IgnoreItemOwner;
        ++ITEM->phase;
        break;
    case 1:
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->damageFlags = 0x8f0020;
        ITEM->collisionFlags |= 1;
        ITEM->damage = 10;
        ITEM->radius = 200;
        ITEM->height = -200;
        registerWorldItem(ITEM);
        playActorSound(9, ITEM);
        s.body->actionTime = gameFlags & Timing50Hz ? 75 : 90;
        spawnChangeEffect(&ITEM->lighting.position, gameFlags & Timing50Hz ? 75 : 90);
        ITEM->postAction = updateRevivalContact;
        ++ITEM->phase;
        break;
    case 2:
        if (s.body->actionTime > (gameFlags & Timing50Hz ? 75 : 90) - (gameFlags & Timing50Hz ? 50 : 60) / 4)
            break;
        ITEM->flags |= ItemConsumed;
        ++ITEM->phase;
    case 3:
        STEP_ITEM_XZ(ITEM, s.body);
#include "item_arc_step.inl"
    }
}

void bounceRevivalItem(void *data)
{
    RevivalStep s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        s.body->lighting.rotation.y = acosf(turnItemFromSurface(ITEM, &s.body->velocity));
        ++ITEM->phase;
    }
    STEP_ITEM_XZ(ITEM, s.body);
#include "item_arc_step.inl"
}

void landRevivalItem(void *data)
{
    RevivalStep s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        ITEM->phase = 3;
        drawItemModel(ITEM);
        return;
    case 2:
    case 3:
        drawItemModel(ITEM);
        return;
    }
    STEP_ITEM_XZ(ITEM, s.body);
#include "item_arc_step.inl"
}
