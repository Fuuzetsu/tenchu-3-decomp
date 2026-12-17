#include "actor_terrain.h"
#include "attack_body.h"
#include "attack_target.h"
#include "body_list.h"
#include "bs13_actions.h"
#include "enchantment.h"
#include "enemy.h"
#include "screen.h"

void createHadouPulse(Actor *actor, float parameter)
{
    AttackPulse *body = 0;
    body = (AttackPulse *)createTask(updateHadouPulse, 9300, sizeof(AttackPulse), "HADOU");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&body->position, &actor->lighting, 6);
        initAttackBody(body, actor, 10, 30, 0, 0x800000, 3);
        if (isPlayerActor(actor))
            body->flags9a = 0;
        assignActorSerial(body);
        copyVector(&body->rotation, &actor->lighting.rotation);
        body->speed = gameFlags & Timing50Hz ? 38.4f : 32.0f;
        body->phase = 0;
        body->distance = 0;
        body->timer = 0;
        body->hit = 0;
        body->hadouParameter = parameter;
        body->enchantment = (Enchantment *)createEnchant(&body->position);
        registerActor(body);
    }
}

void updateHadouPulse(void *data)
{
    Vec4 shift;
    float ground;
    Vec4 delta;
    CollisionResult result;
    AttackPulse *body = (AttackPulse *)data;
    if ((stageSignals & EndStage) || body->phase >= 4) {
        unregisterActor(body);
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        if (body->owner->action != 57) {
            body->phase = 2;
            return;
        }
        if (++body->timer < (gameFlags & Timing50Hz ? 39 : 47))
            return;
        body->direction.x = -sine(body->owner->rotation.y);
        body->direction.z = -cosine(body->owner->rotation.y);
        body->direction.w = 0;
        body->direction.y = 0;
        setOrigin(&shift);
        shift.x = -sine(body->owner->rotation.y) * -40;
        shift.z = -cosine(body->owner->rotation.y) * -40;
        shift.y = 0;
        addDisplacement(&body->position, &body->position, &shift);
        ++body->phase;
    case 1:
        scaleXYZ(&delta, &body->direction, body->speed);
        if (++body->timer < (gameFlags & Timing50Hz ? 58 : 70))
            break;
        ++body->phase;
    case 2:
        unregisterActor(body);
    case 3:
        changeEnchant(body->enchantment, EnchantFading);
        ++body->phase;
        return;
    }
    if (body->hit) {
        copyVector(&result.point, &body->position);
    } else {
        if (traceBody(body, &delta, &result, 0xffffff, 0x800000)) {
            body->hit = 1;
            goto impact;
        }
        addPosition(&body->position, &delta);
        body->distance += body->speed;
        if (!aboveTerrain(body, &ground)) {
            copyVector(&result.point, &body->position);
            body->hit = 1;
            goto impact;
        }
        return;
    }
impact:
    result.point.w = 1;
    endEnchant(&result.point);
    playActorSound(0xc38, body);
    unregisterActor(body);
    body->phase = 3;
}

void bs19Hadou(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 0x2020;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.holdTime = 0;
        if (isPlayerActor(actor))
            aimPlayerAttack(actor);
        else
            actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 202, 5);
        actor->lighting.motionFlags |= 1;
        playActorVoice(actor, 16);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame > 5) {
            actor->flags &= ~ActorInEvent;
            ++actor->phase;
        }
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        createHadouPulse(actor, 30);
        playActorSound(0xf28, actor);
        ++actor->phase;
    case 3:
        if (++actor->attack.holdTime < (gameFlags & Timing50Hz ? 40 : 48))
            break;
        playActorAnimation(actor, 203, 0);
        actor->lighting.motionFlags &= ~1;
        ++actor->phase;
    case 4:
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            actor->flags &= ~32;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}
