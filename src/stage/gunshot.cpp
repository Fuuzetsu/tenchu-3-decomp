#include "actor_events.h"
#include "actor_terrain.h"
#include "body_list.h"
#include "controller.h"
#include "damage_contact.h"
#include "enemy.h"
#include "gun_effect.h"
#include "gunshot.h"
#include "replay_effects.h"
#include "screen.h"

void releaseGunShot(void *task)
{
    GunShot *current = (GunShot *)task;
    switch (current->phase) {
    case 0:
        unregisterActor(current);
        ++current->phase;
        break;
    case 1:
        destroyTask((Task *)task);
    }
}

void updateGunShot(void *task)
{
    GunShot *current = (GunShot *)task;
    CollisionResult collision;
    Vec4 delta;
    float ground;
    if ((stageSignals & EndStage) || current->phase >= 4) {
        current->update = releaseGunShot;
        current->phase = 0;
        return;
    }
    switch (current->phase) {
    case 0:
        ++current->phase;
    case 1:
        scaleXYZ(&delta, &current->direction, current->speed);
        if (current->distance >= 2000)
            ++current->phase;
        break;
    case 2:
        scaleXYZ(&delta, &current->direction, current->speed);
        delta.y = FLOAT_COMPONENT(current->speed);
        break;
    case 3:
        ++current->phase;
    case 4:
        return;
    }
    if (traceBody(current, &delta, &collision, 0xffffff, 0x800000))
        goto impact;
    addPosition(&current->position, &delta);
    current->distance += current->speed;
    if (!aboveTerrain(current, &ground))
        subtractVector(&collision.point, &current->position, &delta);
    else
        return;
impact:
    collision.point.w = 1;
    endGunTrails();
    createGunHit(&collision.point);
    playActorSound(0xc36, current);
    current->shape = 0;
    current->phase = 3;
}

void createGunShot(Actor *actor, Vec4 *origin, Vec4 *direction, float speed)
{
    // The retail request ends at the direction vector. The rest of the
    // pulse fits in the same 256-byte block returned by the resource pool.
    GunShot *current = (GunShot *)createTask(updateGunShot, 23000, sizeof(CollisionBody) + sizeof(Vec4), "ge_hit");
    if (current) {
        initBody(current, origin, &actor->rotation, 10, -10, 13000);
        current->owner = actor;
        copyVector(&current->position, origin);
        copyVector(&current->direction, direction);
        current->speed = speed;
        current->distance = 0;
        current->category = 13000;
        current->bodyType = 0;
        current->shape = 2;
        current->damageFlags = 0x80001;
        current->collisionFlags |= 5;
        current->impactTime = 80;
        current->damage = 10;
        current->radius = 10;
        current->height = -10;
        assignActorSerial(current);
        registerActor(current);
        current->phase = 0;
    }
}

void startJointDischarge(Actor *actor, float scale)
{
    Actor *aimTarget;
    int part;
    Vec4 joint, axis, muzzle;
    jointPosition(&muzzle, &actor->lighting, 12);
    if (!isPlayerActor(actor) && actor->enemyTarget) {
        aimTarget = actor->enemyTarget;
        part = randomBelow(29) + 1;
        jointPosition(&joint, &aimTarget->lighting, part);
        subtractInPlace(&joint, &muzzle);
        normalizeIntoXYZ(&axis, &joint);
    } else {
        axis.x = -sine(actor->lighting.rotation.y);
        axis.z = -cosine(actor->lighting.rotation.y);
        axis.y = axis.w = 0;
    }
    createGunShot(actor, &muzzle, &axis, (gameFlags & Timing50Hz) ? scale * 6.0f / 5.0f : scale);
    createGunFire(&actor->lighting, &axis);
}

void shootHeldActor(Actor *actor)
{
    Vec4 direction = {0, -1, 0, 0};
    float force;
    Actor *enemy;
    actor->damage = 5;
    actor->damageFlags = 0x80001;
    enemy = actor->shotSubject;
    force = protectedDamage(enemy, actor);
    enemy->impact.reaction = 0;
    damageActor(enemy, force, actor);
    createCutEffect(enemy, &enemy->lighting, 1, &direction, 0);
    jointPosition(&direction, &enemy->lighting, 1);
    createGunHit(&direction);
    if (!isPlayerActor(enemy))
        displayActorHealth(enemy, actor, 1, actorEffect(actor) ? 1 : 0);
    else if (onlineSessionActive() && isPlayerActor(actor))
        displayActorHealth(enemy, actor, 1, actorEffect(actor) ? 1 : 0);
}

void fireBlank(Actor *actor)
{
    Vec4 direction;
    zeroVector(&direction);
    createGunFire(&actor->lighting, &direction);
}
