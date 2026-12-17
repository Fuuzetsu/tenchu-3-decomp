#include "actor_terrain.h"
#include "attack_body.h"
#include "attack_target.h"
#include "body_list.h"
#include "em23_actions.h"
#include "actor_events.h"
#include "gun_effect.h"
#include "hadou.h"
#include "enemy.h"
#include "screen.h"

void createEm23Hadou(Actor *actor)
{
    AttackPulse *body = 0;
    body = (AttackPulse *)createTask(updateEm23Hadou, 9300, sizeof(AttackPulse), "HADOU");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&body->position, &actor->lighting, 6);
        initAttackBody(body, actor, 10, 20, 0, 0x800000, 3);
        if (isPlayerActor(actor))
            body->flags9a = 0;
        assignActorSerial(body);
        copyVector(&body->rotation, &actor->lighting.rotation);
        body->speed = gameFlags & Timing50Hz ? 38.4f : 32.0f;
        body->phase = 0;
        body->distance = 0;
        body->timer = 0;
        body->hit = 0;
        body->hadou = (Hadou *)createHadou(&body->position);
        registerActor(body);
    }
}

void updateEm23Hadou(void *data)
{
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
        ++body->phase;
    case 1:
        scaleXYZ(&delta, &body->direction, body->speed);
        if (++body->timer < (gameFlags & Timing50Hz ? 58 : 70))
            break;
        ++body->phase;
    case 2:
        unregisterActor(body);
    case 3:
        releaseHadou(body->hadou);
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
    createGunHit(&result.point);
    playActorSound(0xc38, body);
    unregisterActor(body);
    body->phase = 3;
}

void em23Hadou(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.holdTime = 0;
        aimPlayerAttack(actor);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 125, 5);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 123, 5);
        createEm23Hadou(actor);
        ++actor->phase;
    case 2:
        if (++actor->attack.holdTime < (gameFlags & Timing50Hz ? 20 : 24))
            break;
        playActorAnimation(actor, 124, 5);
        ++actor->phase;
    case 3:
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->flags &= ~32;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}
