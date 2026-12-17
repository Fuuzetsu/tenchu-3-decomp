#include "attack_body.h"
#include "body_list.h"
#include "bs00_actions.h"
#include "bs16_actions.h"
#include "replay_effects.h"
#include "screen.h"

void createCurvingRocks(Actor *actor, float heading)
{
    AttackPulse *body = 0;
    body = (AttackPulse *)createTask(updateCurvingRocks, 9300, sizeof(AttackPulse), "T1_ERT");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        body->owner = actor;
        body->category = 13000;
        body->bodyType = 0;
        body->flags9a = 1;
        body->collisionFlags = 4;
        body->direction.y = FLOAT_COMPONENT(heading);
        body->direction.z = 0;
        body->direction.x = 0;
        body->direction.w = 1;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        body->timer = 0;
        body->triggered = 0;
    }
}

#define CURVING_ROCKS
#include "rock_wave.inl"
#undef CURVING_ROCKS

void createQuakePulse(Actor *actor)
{
    AttackPulse *body = 0;
    Vec4 delta = {0, 0, 0, 1};
    body = (AttackPulse *)createTask(updateQuakePulse, 9300, sizeof(AttackPulse), "BS01E");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        delta.x = -sine(actor->lighting.rotation.y) * 1;
        delta.z = -cosine(actor->lighting.rotation.y) * 1;
        addVector(&body->position, &delta, &actor->position);
        initAttackBody(body, actor, 25, 200, -200, 0x800004, 2);
        assignActorSerial(body);
        body->direction.y = 0;
        body->direction.z = 0;
        body->direction.x = 0;
        body->direction.w = 1;
        body->speed = 0;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        registerActor(body);
    }
}

#define QUAKE_PULSE
#include "stationary_attack.inl"
#undef QUAKE_PULSE

void launchPoison(Actor *actor)
{
    AttackPulse *body = 0;
    body = (AttackPulse *)createTask(updatePoisonPulse, 9300, sizeof(AttackPulse), "BS02P");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&body->position, &actor->lighting, 10);
        initAttackBody(body, actor, 10, 10, 0, 0x800100, 3);
        assignActorSerial(body);
        body->direction.x = -sine(actor->lighting.rotation.y);
        body->direction.z = -cosine(actor->lighting.rotation.y);
        body->direction.y = 0;
        body->direction.w = 1;
        body->speed = gameFlags & Timing50Hz ? 12.0f : 10.0f;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        registerActor(body);
    }
}

void updatePoisonPulse(void *data)
{
    AttackPulse *body = (AttackPulse *)data;
    Vec4 move;
    if ((stageSignals & EndStage) || body->phase >= 4) {
        unregisterActor(body);
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        ++body->phase;
    case 1:
        scaleXYZ(&move, &body->direction, body->speed);
        if (body->distance >= 200)
            ++body->phase;
        break;
    case 2:
        unregisterActor(body);
    case 3:
        ++body->phase;
        return;
    }
    addPosition(&body->position, &move);
    body->distance += body->speed;
    body->radius += 4;
}
