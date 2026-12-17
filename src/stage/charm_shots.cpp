#include "actor_events.h"
#include "actor_terrain.h"
#include "body_list.h"
#include "charm_shots.h"
#include "ofuda_flight.h"
#include "screen.h"

void shootCharm(Actor *actor, int mode, float heading)
{
    Vec4 origin, dir;
    jointPosition(&origin, &actor->lighting, 4);
    dir.x = -sine(heading);
    dir.z = -cosine(heading);
    dir.y = 0;
    launchCharm(actor, mode, &origin, &dir);
}

void launchCharm(Actor *actor, int mode, Vec4 *origin, Vec4 *direction)
{
    CharmShot *shot = 0;
    switch (mode) {
    case CharmSpread:
        shot = (CharmShot *)createTask(updateSpreadCharm, 9300, sizeof(CharmShot), "CHM_H");
        break;
    case CharmDelayed:
        shot = (CharmShot *)createTask(updateDelayedCharm, 9300, sizeof(CharmShot), "CHM_A");
        break;
    case CharmDive:
        shot = (CharmShot *)createTask(updateDivingCharm, 9300, sizeof(CharmShot), "CHM_D");
    }
    if (shot) {
        initBody(shot, origin, &actor->lighting.rotation, actor->type->radius, actor->type->height,
                 actor->type->category);
        shot->owner = actor;
        shot->category = 13000;
        shot->bodyType = 0;
        shot->shape = 3;
        shot->flags9a = (gameFlags & SplitScreen) ? 0 : 1;
        shot->damageFlags = mode ? 0x800000 : 0x8f0020;
        shot->collisionFlags = 4;
        shot->damage = mode ? 18.0f : 1.0f;
        shot->radius = mode ? 10.0f : 60.0f;
        shot->height = 0;
        assignActorSerial(shot);
        copyVector(&shot->direction, direction);
        shot->direction.w = 1;
        // Both branches keep the same regional speed adjustment.
        shot->speed = mode ? ((gameFlags & Timing50Hz) ? 18.0f : 15.0f)
                           : ((gameFlags & Timing50Hz) ? 18.0f : 15.0f);
        shot->phase = 0;
        shot->distance = 0;
        shot->stopped = 0;
        shot->timer = 0;
        shot->triggered = 0;
        if (mode)
            registerActor(shot);
        shot->effect = (FlyingOfuda *)createOfuda(&shot->position, &shot->direction, mode);
    }
}

#define END_CHARM(last) \
    if ((stageSignals & EndStage) || ofuda->phase >= last) { \
        unregisterActor(ofuda); \
        if (ofuda->effect) \
            advanceOfuda(&ofuda->effect); \
        destroyTask((Task *)task); \
        return; \
    }

#define OFFSET_CHARM(radius) \
    setOrigin(&shift); \
    shift.x = -sine(ofuda->owner->rotation.y) * radius; \
    shift.z = -cosine(ofuda->owner->rotation.y) * radius; \
    shift.y = 0; \
    addDisplacement(&ofuda->position, &ofuda->position, &shift)

#define MOVE_CHARM(delta) \
    if (traceBody(ofuda, &delta, &collision, 0xffffff, 0x800000)) { \
        ofuda->stopped = 1; \
    } else { \
        addPosition(&ofuda->position, &delta); \
        ofuda->distance += ofuda->speed; \
        if (!aboveTerrain(ofuda, &height)) { \
            copyVector(&collision.point, &ofuda->position); \
            ofuda->stopped = 1; \
        } else \
            return; \
    }

void updateDelayedCharm(void *task)
{
    CharmShot *ofuda = (CharmShot *)task;
    CollisionResult collision;
    Vec4 step = {0, 0, 0, 1};
    float height;
    int unused = 0; // The original callback clears this scratch slot.
    Vec4 shift;
    END_CHARM(4);
    switch (ofuda->phase) {
    case 0:
        if (ofuda->timer++ < 40)
            break;
        OFFSET_CHARM(-40.0f);
        ofuda->timer = 0;
        ++ofuda->phase;
    case 1:
        scaleXYZ(&step, &ofuda->direction, ofuda->speed);
        if (ofuda->distance < 2400)
            break;
        ++ofuda->phase;
    case 2:
        unregisterActor(ofuda);
    case 3:
        if (ofuda->effect)
            advanceOfuda(&ofuda->effect);
        ++ofuda->phase;
        return;
    }
    // Zero displacement still tests contact and counts one speed step.
    if (ofuda->stopped)
        copyVector(&collision.point, &ofuda->position);
    else {
        MOVE_CHARM(step);
    }
    collision.point.w = 1;
    playActorSound(0xc38, ofuda);
    unregisterActor(ofuda);
    ofuda->phase = 3;
}

void updateSpreadCharm(void *task)
{
    Vec4 shift;
    int unused;
    float height;
    Vec4 travel;
    Actor *enemy;
    float distance;
    CollisionResult collision;
    CharmShot *ofuda = (CharmShot *)task;
    enemy = 0;
    travel.x = 0;
    travel.y = 0;
    travel.z = 0;
    travel.w = 1;
    unused = 0;
    END_CHARM(5);
    enemy = ofuda->owner->enemyTarget;
    switch (ofuda->phase) {
    case 0:
        OFFSET_CHARM(-40.0f);
        ++ofuda->phase;
        break;
    case 1:
        scaleXYZ(&travel, &ofuda->direction, ofuda->speed);
        if (!(gameFlags & SplitScreen)) {
            distance = horizontalDistanceSquared(&ofuda->position, &enemy->position);
            if (ofuda->distance < 800 && distance >= 14400)
                break;
        } else {
            if (ofuda->distance < 800 && !(ofuda->owner->buttons & ButtonX))
                break;
        }
        registerActor(ofuda);
        if (ofuda->effect)
            advanceOfuda(&ofuda->effect);
        ++ofuda->phase;
    case 2:
        if (ofuda->timer++ < 60)
            return;
        ofuda->timer = 0;
        ++ofuda->phase;
    case 3:
        if (ofuda->timer++ < 10)
            return;
        unregisterActor(ofuda);
        if (ofuda->effect)
            advanceOfuda(&ofuda->effect);
        ++ofuda->phase;
    case 4:
        ++ofuda->phase;
        return;
    }
    MOVE_CHARM(travel);
    collision.point.w = 1;
    if (!ofuda->triggered) {
        if (ofuda->effect)
            advanceOfuda(&ofuda->effect);
        ofuda->triggered = 1;
    }
    ofuda->phase = 2;
}

void updateDivingCharm(void *task)
{
    CharmShot *ofuda = (CharmShot *)task;
    CollisionResult collision;
    int index = 0;
    Vec4 step = {0, 0, 0, 1};
    float height;
    Actor *owner;
    int flag = 0;
    Vec4 shift;
    END_CHARM(5);
    owner = ofuda->owner;
    switch (ofuda->phase) {
    case 0:
        OFFSET_CHARM(-60.0f);
        ++ofuda->phase;
        return;
    case 1:
        scaleXYZ(&step, &ofuda->direction, ofuda->speed);
        if (ofuda->distance < 600)
            break;
        // This path adds a second list entry. Phases 3 and 5 remove one each.
        registerActor(ofuda);
        if (ofuda->effect)
            advanceOfuda(&ofuda->effect);
        ++ofuda->phase;
    case 2:
        if (ofuda->timer++ < 60)
            return;
        ofuda->timer = 0;
        ++ofuda->phase;
    case 3:
        if (ofuda->timer++ < 10)
            return;
        unregisterActor(ofuda);
        if (ofuda->effect)
            advanceOfuda(&ofuda->effect);
        ++ofuda->phase;
    case 4:
        ++ofuda->phase;
        return;
    }
    MOVE_CHARM(step);
    collision.point.w = 1;
    ofuda->phase = 100;
}

#undef MOVE_CHARM
#undef OFFSET_CHARM
#undef END_CHARM
