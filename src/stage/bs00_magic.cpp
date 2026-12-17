#include "actor_events.h"
#include "actor_terrain.h"
#include "attack_body.h"
#include "body_list.h"
#include "bs00_actions.h"
#include "camera_control.h"
#include "ice_effect.h"
#include "magic_spark.h"
#include "screen.h"

// The earth spell moves an unregistered emitter. Each rock gets its
// own collision body, while the other spells register immediately.
void castBs00Spell(Actor *actor, int type, float heading)
{
    AttackPulse *body = 0;
    switch (type) {
    case IceShot:
        body = (AttackPulse *)createTask(updateIceShot, 9300, sizeof(AttackPulse), "T_ICE");
        break;
    case ThunderStrike:
        body = (AttackPulse *)createTask(updateThunderStrike, 9300, sizeof(AttackPulse), "T_TND1");
        break;
    case RockWave:
        body = (AttackPulse *)createTask(updateRockWave, 9300, sizeof(AttackPulse), "T_ERT");
    }
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        body->owner = actor;
        body->category = 13000;
        body->bodyType = 0;
        body->flags9a = 1;
        body->collisionFlags = 5;
        switch (type) {
        case IceShot:
            jointPosition(&body->position, &actor->lighting, 1);
            body->shape = 3;
            body->damageFlags = 0x800000;
            body->damage = 30;
            body->radius = 10;
            body->height = 0;
            assignActorSerial(body);
            registerActor(body);
            body->ice = createIceEffect(&body->position, &body->direction);
            break;
        case ThunderStrike:
            copyVector(&body->position, &actor->position);
            body->shape = 2;
            body->damageFlags = 0x800090;
            body->damage = 15;
            body->radius = 100;
            body->height = -200;
            assignActorSerial(body);
            registerActor(body);
        }
        body->direction.x = -sine(heading);
        body->direction.z = -cosine(heading);
        body->direction.y = 0;
        body->direction.w = 1;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        body->timer = 0;
        body->ringIndex = 0;
    }
}

void updateThunderStrike(void *data)
{
    AttackPulse *body = (AttackPulse *)data;
    CollisionResult result;
    if ((stageSignals & EndStage) || body->phase >= 4) {
        unregisterActor(body);
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        body->timer = 0;
        ++body->phase;
    case 1:
        if (++body->timer < (gameFlags & Timing50Hz ? 8 : 10))
            break;
        ++body->phase;
    case 2:
        unregisterActor(body);
    case 3:
        ++body->phase;
        return;
    }
    if (body->hit) {
        copyVector(&result.point, &body->position);
    } else {
        return;
    }
    result.point.w = 1;
    unregisterActor(body);
    body->phase = 3;
}

void updateIceShot(void *data)
{
    AttackPulse *missile = (AttackPulse *)data;
    CollisionResult hit;
    Vec4 delta = {0, 0, 0, 1};
    float ground;
    if ((stageSignals & EndStage) || missile->phase >= 4) {
        shatterIce(missile->ice);
        unregisterActor(missile);
        destroyTask((Task *)data);
        return;
    }
    switch (missile->phase) {
    case 0:
        playActorSound(0xd84, missile);
        missile->timer = 0;
        missile->speed = gameFlags & Timing50Hz ? 18.0f : 15.0f;
        ++missile->phase;
    case 1:
        scaleXYZ(&delta, &missile->direction, missile->speed);
        if (missile->distance < 2000)
            break;
        ++missile->phase;
    case 2:
        unregisterActor(missile);
    case 3:
        ++missile->phase;
        return;
    }
    if (missile->hit) {
        copyVector(&hit.point, &missile->position);
    } else {
        if (traceBody(missile, &delta, &hit, 0xffffff, 0x800000)) {
            missile->hit = 1;
            goto impact;
        }
        addPosition(&missile->position, &delta);
        missile->distance += missile->speed;
        if (!aboveTerrain(missile, &ground)) {
            copyVector(&hit.point, &missile->position);
            missile->hit = 1;
            goto impact;
        }
        return;
    }
impact:
    hit.point.w = 1;
    shatterIce(missile->ice);
    unregisterActor(missile);
    missile->phase = 3;
}

void updateRockWave(void *data)
{
    AttackPulse *body = (AttackPulse *)data;
    AttackPulse *child = 0;
    Vec4 velocity;
    if ((stageSignals & EndStage) || body->phase >= 2) {
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        body->timer = 0;
        body->speed = gameFlags & Timing50Hz ? 12.0f : 10.0f;
        ++body->phase;
    case 1:
        scaleXYZ(&velocity, &body->direction, body->speed);
        if (!(++body->timer % 12)) {
            child = (AttackPulse *)createTask(updateRockStrike, 9300, sizeof(AttackPulse), "T_ERB");
            initBody(child, &body->position, &body->rotation, body->radius, body->height, body->category);
            initAttackBody(child, body->owner, 20, 50, -200, 0x800082, 2);
            assignActorSerial(child);
            registerActor(child);
            child->phase = 0;
            child->distance = 0;
            child->hit = 0;
            child->timer = 0;
            child->triggered = 0;
            createRock(&body->position);
        }
        if (body->distance < 2000)
            break;
        ++body->phase;
    case 2:
        return;
    }
    addPosition(&body->position, &velocity);
    body->distance += body->speed;
}

void updateRockStrike(void *data)
{
    AttackPulse *body = (AttackPulse *)data;
    CollisionResult result;
    if ((stageSignals & EndStage) || body->phase >= 4) {
        unregisterActor(body);
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        playActorSound(0xd85, body);
        shakeCamera(-1, 1, 0, &body->position);
        body->timer = 0;
        ++body->phase;
    case 1:
        body->height += 6;
        if (++body->timer < (gameFlags & Timing50Hz ? 26 : 32))
            break;
        ++body->phase;
    case 2:
        unregisterActor(body);
    case 3:
        ++body->phase;
        return;
    }
    if (body->hit) {
        copyVector(&result.point, &body->position);
    } else {
        return;
    }
    result.point.w = 1;
    unregisterActor(body);
    body->phase = 3;
}

void createThunderRing(Actor *actor)
{
    AttackPulse *body = 0;
    body = (AttackPulse *)createTask(updateThunderRing, 9300, sizeof(AttackPulse), "BS02P");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        initAttackBody(body, actor, 15, 100, -200, 0, 3);
        assignActorSerial(body);
        setOrigin(&body->direction);
        body->speed = 0;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        body->ringIndex = 0;
    }
}

#define RING_POINT()                                                              \
    setOrigin(&target);                                                           \
    target.x = -sine(body->ringIndex * 45.0f * 0.017453292f) * 500;              \
    target.z = -cosine(body->ringIndex * 45.0f * 0.017453292f) * 500;            \
    addDisplacement(&target, &target, &body->position)

void updateThunderRing(void *data)
{
    AttackPulse *body = (AttackPulse *)data;
    AttackPulse *strike = 0;
    Vec4 target = {0, 0, 0, 1};
    if ((stageSignals & EndStage) || body->phase > 3) {
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        body->timer = 0;
        ++body->phase;
    case 1:
        RING_POINT();
        createMagicCircle(&target);
        ++body->phase;
    case 2:
        if (++body->timer < (gameFlags & Timing50Hz ? 6 : 8))
            break;
        ++body->ringIndex;
        if (body->ringIndex < 8) {
            body->timer = 0;
            --body->phase;
            break;
        }
        body->timer = 0;
        body->ringIndex = 0;
        ++body->phase;
        break;
    case 3:
        if (!(++body->timer % (gameFlags & Timing50Hz ? 6 : 8))) {
            RING_POINT();
            strike = (AttackPulse *)createTask(updateThunderStrike, 9300, sizeof(AttackPulse), "T_TND2");
            if (strike) {
                initBody(strike, &target, &body->rotation, body->radius, body->height, body->category);
                initAttackBody(strike, body->owner, 15, 100, -200, 0x800090, 2);
                assignActorSerial(strike);
                registerActor(strike);
                strike->phase = 0;
                strike->distance = 0;
                strike->hit = 0;
                strike->timer = 0;
                strike->triggered = 0;
                createCutSpark(&target);
            }
            ++body->ringIndex;
        }
        if (body->ringIndex < 8)
            break;
        ++body->phase;
    }
}
