#include "weapon_wave.h"
#include "actor_events.h"
#include "attack_body.h"
#include "body_list.h"
#include "enemy.h"
#include "screen.h"

void weaponWaveAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 0x20;
        actor->combatFlags |= 0x10000;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        playActorAnimation(actor, 121, 8);
        ++actor->phase;
    case 1:
        turnTowardTarget(actor);
        if (actor->lighting.frame == 37)
            setAttachmentVisibility(&actor->lighting, 1, 1);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 122, 0);
        playActorVoice(actor, 19);
        ++actor->phase;
    case 2:
        if (actor->lighting.frame == 39)
            setAttachmentVisibility(&actor->lighting, 0, 0);
        if (actor->lighting.frame == 7)
            launchWeaponWave(actor, 4);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~0x20;
        actor->combatFlags &= ~0x10000;
        finishActorAction(actor, 52);
    }
}

void launchWeaponWave(Actor *actor, int option)
{
    AttackPulse *pulse = 0;
    Vec4 velocity;
    pulse = (AttackPulse *)createTask(updateWeaponWave, 9300, sizeof(AttackPulse), "WAVE");
    if (pulse) {
        initBody(pulse, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        copyVector(&pulse->position, &actor->position);
        initAttackBody(pulse, actor, 10, 30, -200, 0x800000, 2);
        if (isPlayerActor(actor))
            pulse->flags9a = 0;
        assignActorSerial(pulse);
        pulse->direction.x = -sine(actor->lighting.rotation.y);
        pulse->direction.z = -cosine(actor->lighting.rotation.y);
        pulse->direction.y = 0;
        pulse->direction.w = 1;
        pulse->speed = gameFlags & Timing50Hz ? 36.0f : 30.0f;
        pulse->phase = 0;
        pulse->distance = 0;
        pulse->hit = 0;
        registerActor(pulse);
        scaleXYZ(&velocity, &pulse->direction, pulse->speed);
        pulse->ribbon = createWaveRibbon((EquipmentAttachment *)actor->attachment, &velocity);
    }
}

void updateWeaponWave(void *data)
{
    AttackPulse *body = (AttackPulse *)data;
    CollisionResult result;
    Vec4 velocity;
    if ((stageSignals & EndStage) || body->phase >= 4) {
        unregisterActor(body);
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        ++body->phase;
    case 1:
        scaleXYZ(&velocity, &body->direction, body->speed);
        if (body->distance < 800)
            break;
        ++body->phase;
    case 2:
        unregisterActor(body);
    case 3:
        body->ribbon->timer = 0;
        ++body->phase;
        return;
    }
    if (body->hit) {
        copyVector(&result.point, &body->position);
    } else {
        if (traceBody(body, &velocity, &result, 0xffffff, 0x800000))
            goto impact;
        addPosition(&body->position, &velocity);
        body->distance += body->speed;
        return;
    }
impact:
    result.point.w = 1;
    unregisterActor(body);
    body->phase = 3;
}
