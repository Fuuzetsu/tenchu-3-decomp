#include "actor_events.h"
#include "body_list.h"
#include "camera_control.h"
#include "item_actions.h"
#include "karyu.h"
#include "replay_effects.h"
#include "screen.h"
#include "view.h"

#define RELEASE_CONTACT(body)                         \
    if ((body)->flags & ItemRegistered) {              \
        unregisterActor(body);                       \
        (body)->flags &= ~ItemRegistered;             \
    }

WorldItem *createKaryuContact(Actor *actor)
{
    WorldItem *body = 0;
    Karyu *effect = (Karyu *)createKaryu(&actor->position);
    if (effect) {
        body = (WorldItem *)allocateWorldItem(updateKaryuContact, updateKaryuContact, 0);
        if (body) {
            body->owner = actor;
            body->areaEffect.ring = effect;
            body->areaEffect.arm = 0;
            initBody(body, &actor->position, &actor->rotation, 90.0f, -100.0f, ItemCodeBase + 15);
            body->impactTime = 160;
            body->phase = 0;
            body->spawnMode = 0;
            playActorSound(0xc74, body);
        }
    }
    return body;
}

void updateKaryuContact(void *data)
{
    WorldItem *body = (WorldItem *)data;
    Karyu *effect = body->areaEffect.ring;
    if ((body->flags & RetireItem) || (stageSignals & EndStage) || effect->life <= 1) {
        RELEASE_CONTACT(body)
        releaseWorldItem((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        body->bodyType = 0;
        body->shape = 2;
        body->collisionFlags = 0;
        body->damageFlags = 0x490003;
        body->damage = 50.0f;
        assignActorSerial(body);
        registerActor(body);
        body->flags |= ItemRegistered;
        ++body->phase;
        return;
    case 1:
        if (effect->radius > 200.0f) {
            body->damageFlags = 0x490001;
            body->damage = 25.0f;
            ++body->phase;
        }
        break;
    case 2:
        if (effect->radius > 350.0f) {
            body->damageFlags = 0x490001;
            body->damage = 25.0f;
            assignActorSerial(body);
            ++body->phase;
            body->areaEffect.elapsed = 0;
        }
        break;
    case 3:
        if (!(++body->areaEffect.elapsed % 20))
            assignActorSerial(body);
    }
    if (++body->areaEffect.arm >= 8)
        body->areaEffect.arm = 0;
    copyVector(&body->position, &effect->points[body->areaEffect.arm]);
}

#define BARRIER_DURATION ((gameFlags & Timing50Hz ? 50 : 60) * 20)

WorldItem *createKekkaiContact(Actor *actor)
{
    WorldItem *body = 0;
    body = (WorldItem *)allocateWorldItem(updateKekkaiContact, emptyTask, 0);
    if (body) {
        body->owner = actor;
        initBody(body, &actor->position, &actor->rotation, 200.0f, -100.0f, ItemCodeBase + 43);
        body->impactTime = 0;
        body->areaEffect.remaining = BARRIER_DURATION;
        body->phase = 0;
        body->spawnMode = 0;
        playActorSound(0xc74, body);
    }
    createKekkai(&actor->position, BARRIER_DURATION);
    return body;
}

void updateKekkaiContact(void *data)
{
    WorldItem *body = (WorldItem *)data;
    if ((body->flags & RetireItem) || (stageSignals & EndStage))
        body->phase = 100;
    switch (body->phase) {
    case 0:
        body->category = ItemCodeBase + 43;
        body->bodyType = 0;
        body->shape = 2;
        body->collisionFlags = 1;
        body->damageFlags = 0x8f0020;
        body->damage = 0.0f;
        assignActorSerial(body);
        registerActor(body);
        body->flags |= ItemRegistered;
        ++body->phase;
    case 1:
        staggerItemContact(body, 0, 2);
        if (--body->areaEffect.remaining < 0)
            ++body->phase;
        break;
    case 2:
        RELEASE_CONTACT(body)
        ++body->phase;
    case 3:
        if (--body->areaEffect.remaining < -5)
            body->phase = 100;
        break;
    case 100:
        RELEASE_CONTACT(body)
        releaseWorldItem((Task *)data);
    }
}

WorldItem *createRangedShot(Actor *actor, const Vec4 *position)
{
    WorldItem *shot = 0;
    shot = (WorldItem *)allocateWorldItem(updateRangedShot, updateRangedShot, 0);
    if (shot) {
        shot->owner = actor;
        initBody(shot, position, &actor->rotation, 50.0f, 30.0f, ItemCodeBase + 54);
        shot->phase = 0;
        shot->spawnMode = 0;
    }
    return shot;
}

#define SHOT_STEP (gameFlags & Timing50Hz ? 72.0f : 60.0f)

void updateRangedShot(void *data)
{
    struct {
        Vec4 position;
        short flags, reserved;
        Vec4 normal;
        int contact;
        Actor *actor;
        WorldItem *item;
    } s;
    s.item = (WorldItem *)data;
    s.actor = s.item->owner;
    if ((s.item->flags & RetireItem) || (stageSignals & EndStage))
        s.item->phase = 100;
    switch (s.item->phase) {
    case 0:
        s.item->flags |= IgnoreItemOwner;
        s.item->bodyType = 0;
        s.item->shape = 2;
        s.item->damageFlags = 0x80002;
        s.item->collisionFlags |= 5;
        s.item->damage = 120.0f;
        assignActorSerial(s.item);
        registerActor(s.item);
        s.item->flags |= ItemRegistered;
        s.item->shot.direction.x = -sine(s.actor->lighting.rotation.y);
        s.item->shot.direction.z = -cosine(s.actor->lighting.rotation.y);
        s.item->shot.direction.y = 0.0f;
        if (isPlayerActor(s.actor) && cameraState(s.actor->playerIndex) == 2)
            subtractPosition(&s.item->shot.direction, &(*s.actor->cameraSlot)->target, &(*s.actor->cameraSlot)->eye);
        s.item->shot.direction.w = 0.0f;
        normalizeIntoXYZ(&s.item->shot.direction, &s.item->shot.direction);
        createGunFire(&s.actor->lighting, &s.item->shot.direction);
        playActorSound(0xc35, s.item);
        recordNoise(&s.item->position, 6250000.0f);
        s.item->shot.distance = 0.0f;
        ++s.item->phase;
    case 1:
        scaleXYZ(&s.item->shot.step, &s.item->shot.direction, SHOT_STEP);
        s.item->shot.distance += SHOT_STEP;
        if (s.item->shot.distance > 1000.0f)
            ++s.item->phase;
        break;
    case 2:
        s.item->shot.step.x = s.item->shot.direction.x * SHOT_STEP * 0.5f;
        s.item->shot.step.z = s.item->shot.direction.z * SHOT_STEP * 0.5f;
        s.item->shot.step.y = SHOT_STEP;
        if (s.item->position.y > 10.0f)
            s.item->phase = 100;
        break;
    case 100:
        RELEASE_CONTACT(s.item)
        releaseWorldItem((Task *)data);
        return;
    }
    s.contact = moveWorldItem(s.item, &s.item->shot.step, &s.position, &s.normal, 10.0f, &s.flags);
    copyVector(&s.item->position, &s.position);
    if (s.contact) {
        createGunHit(&s.item->position);
        playActorSound(0xc36, s.item);
        s.item->phase = 100;
    }
}
