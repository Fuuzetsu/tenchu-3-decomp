#include "actor_events.h"
#include "body_list.h"
#include "charm_shots.h"
#include "ofuda_flight.h"
#include "projection.h"
#include "view.h"

void positionCharmCircle(void *task)
{
    CharmCircle *circle = (CharmCircle *)task;
    int index;
    Vec4 local = {0, 0, 0, 1};
    Matrix4 matrix;
    int side;
    if (stageSignals & EndStage) {
        for (index = 0; index < 6; ++index) {
            if (circle->effects[index])
                advanceOfuda(&circle->effects[index]);
        }
        destroyTask((Task *)task);
        return;
    }
    local.z = circle->radius;
    for (index = 0, side = 0; index < 6; ++index) {
        if (index == 3)
            side = 1;
        circle->angles[index] = wrapAngle(circle->angles[index] + circle->spin);
        applyRotationY(&matrix, &identity, circle->angles[index]);
        applyRotationX(&matrix, &matrix, circle->tilt[side]);
        setProjection(&matrix);
        applyProjection(&circle->positions[index], &local);
        addVectorInPlace(&circle->positions[index], &circle->center);
        circle->positions[index].y -= circle->height[side];
    }
}

void updateCharmCircle(void *task)
{
    CharmCircle *circle = (CharmCircle *)task;
    int index;
    if (stageSignals & EndStage)
        circle->phase = 100;
    switch (circle->phase) {
    case 0:
        circle->radius += 10;
        if (circle->radius >= 100) {
            circle->radius = 100;
            ++circle->phase;
            circle->timer = 10;
        }
        break;
    case 1:
        --circle->timer;
        if (circle->timer > 0)
            break;
        circle->spin = 0.17453294f;
        circle->timer = 40;
        ++circle->phase;
    case 2:
        --circle->timer;
        if (circle->timer < 0)
            circle->phase = 100;
        break;
    case 100:
        for (index = 0; index < 6; ++index) {
            if (circle->effects[index])
                advanceOfuda(&circle->effects[index]);
        }
        destroyTask((Task *)task);
        return;
    }
    positionCharmCircle(task);
}

CharmCircle *createCharmCircle(Actor *actor)
{
    Vec4 dir = {0, 0, 1, 0};
    float angle;
    int index;
    CharmCircle *group;
    float interval;
    group = (CharmCircle *)createTask(updateCharmCircle, 9300, sizeof(CharmCircle), "CHM_D");
    if (group) {
        interval = 2.0943952f;
        group->owner = actor;
        group->radius = 10;
        group->action = actor->action;
        group->spin = 0;
        group->phase = 0;
        copyVector(&group->center, &group->owner->stagePosition);
        group->tilt[0] = 0.5235988f;
        group->height[0] = 80;
        group->tilt[1] = -0.34906587f;
        group->height[1] = 130;
        angle = 0;
        // The upper triangle starts halfway between the lower charms.
        for (index = 0; index < 6; ++index) {
            if (index == 3)
                angle = interval / 2.0f;
            copyVector(&group->positions[index], &group->center);
            group->angles[index] = angle;
            angle += interval;
            group->effects[index] = (FlyingOfuda *)createOfuda(&group->positions[index], &dir, CharmDive);
        }
        group->alternate = positionCharmCircle;
    }
    return group;
}

void pauseCharmCounter(void *task)
{
    CharmCounter *counter = (CharmCounter *)task;
    if (stageSignals & EndStage) {
        if (counter->registered)
            unregisterActor(counter);
        destroyTask((Task *)task);
    }
}

void updateCharmCounter(void *task)
{
    CharmCounter *counter = (CharmCounter *)task;
    if ((stageSignals & EndStage) || !counter->circle)
        counter->phase = 100;
    switch (counter->phase) {
    case 0:
        counter->timer = 20;
        ++counter->phase;
        break;
    case 1:
        --counter->timer;
        if (counter->timer < 0) {
            registerActor(counter);
            counter->registered = 1;
            counter->timer = 40;
            ++counter->phase;
        }
        break;
    case 2:
        --counter->timer;
        if (counter->timer < 0)
            counter->phase = 100;
        break;
    case 100:
        if (counter->registered)
            unregisterActor(counter);
        destroyTask((Task *)task);
    }
}

CharmCounter *createCharmCounter(Actor *actor)
{
    CharmCounter *counter = (CharmCounter *)createTask(updateCharmCounter, 9300, sizeof(CharmCounter), "BULLET");
    if (counter) {
        initBody(counter, &actor->stagePosition, &actor->lighting.rotation, 110, actor->type->height, 13001);
        counter->bodyType = 0;
        counter->shape = 2;
        counter->flags9a = 0;
        counter->damageFlags = 0x1000;
        counter->collisionFlags = 4;
        counter->damage = 20;
        assignActorSerial(counter);
        counter->owner = actor;
        counter->circle = createCharmCircle(actor);
        counter->unknownA8 = 0;
        counter->registered = 0;
        counter->timer = 0;
        counter->phase = 0;
        counter->alternate = pauseCharmCounter;
    }
    return counter;
}

void bs06Counter(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->flags |= 0x20;
        playActorAnimation(actor, 11, 4);
        playActorVoice(actor, 4);
        ++actor->phase;
    case 1:
        if (actor->lighting.frame > 25 && actor->lighting.frame < 100) {
            actor->stateFlags = 0x1000000;
            if (actor->source) {
                if (actor->contactType) {
                    playActorSound(0xd5c, actor);
                    createKWarp(&actor->lighting);
                    createCharmCounter(actor);
                    actor->phase = 3;
                }
                break;
            }
        } else
            actor->stateFlags = 0;
    case 2:
        if (actor->flags & AnimationEnded)
            resetActorAction(actor, 0, 0);
        break;
    case 3:
        actor->stateFlags |= 0x200;
        actor->flags |= ActorRemoved | ActorInEvent | 0x2000000;
        actor->combatFlags |= 64;
        actor->viewHeight = actor->stagePosition.y;
        actor->trapTime = 30;
        ++actor->phase;
    case 4:
        --actor->trapTime;
        if (actor->trapTime < 0) {
            playActorSound(0xd33, actor);
            playActorSound(0xd5d, actor);
            playActorAnimation(actor, 120, 0);
            actor->flags &= ~(ActorRemoved | ActorInEvent | 0x2000000);
            actor->combatFlags &= ~64;
            startActorDrop(actor);
            ++actor->phase;
        }
        break;
    case 5:
        if (stepActorDrop(actor, 0, 0.2f)) {
            finishActorDrop(actor);
            actor->flags &= ~0x2000000;
            releaseActorAnchors(actor);
            resetActorAction(actor, 8, 8);
        }
    }
}
