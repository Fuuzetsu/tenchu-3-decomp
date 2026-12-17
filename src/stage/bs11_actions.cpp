#include "actor_events.h"
#include "attack_body.h"
#include "bo_blood.h"
#include "body_list.h"
#include "bs11_actions.h"
#include "enemy.h"
#include "model_motion.h"
#include "screen.h"

#define BS11_BEGIN(clip)                          \
    actor->stateFlags = 0x100;                   \
    actor->combatFlags |= InhibitPatrolAction;   \
    actor->flags |= 32;                          \
    setActorAnchors(actor, 0);                   \
    playActorAnimation(actor, clip, 6)

#define BS11_FINISH()                             \
    if (!(actor->flags & AnimationEnded))        \
        break;                                   \
    releaseActorAnchors(actor);                  \
    finishActorAction(actor, 69);                \
    actor->combatFlags &= ~InhibitPatrolAction;  \
    actor->flags &= ~32

// The middle clip has no frame events. The opening and final
// clips start processing events on the same tick as the switch.
#define BS11_COMBO(name, first, list)                           \
    void name(Actor *actor)                                     \
    {                                                           \
        switch (actor->phase) {                                 \
        case 0:                                                 \
            BS11_BEGIN(first);                                  \
            ++actor->phase;                                     \
        case 1:                                                 \
            playFrameEvents(actor, actor->type->eventLists[list]); \
            if (!(actor->flags & AnimationEnded))                \
                break;                                          \
            playActorAnimation(actor, first + 1, 8);            \
            ++actor->phase;                                     \
        case 2:                                                 \
            if (!(actor->flags & AnimationEnded))                \
                break;                                          \
            playActorAnimation(actor, first + 2, 8);            \
            ++actor->phase;                                     \
        case 3:                                                 \
            playFrameEvents(actor, actor->type->eventLists[list + 1]); \
            BS11_FINISH();                                      \
        }                                                       \
    }

BS11_COMBO(bs11Combo, 116, 8)
BS11_COMBO(bs11DirectionalAttack, 119, 10)

void bs11Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BS11_BEGIN(123);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[12]);
        BS11_FINISH();
    }
}

void bs11BloodAttack(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BS11_BEGIN(122);
        playActorSound(0xd0b, actor);
        actor->blockedFrames = 0;
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationBlending) && actor->lighting.frame % 16 == 0) {
            createBoBlood(&actor->lighting);
            playActorSound(1, actor);
        }
        if (actor->lighting.frame > 20 && actor->lighting.frame % 8 == 0)
            createBloodPulse(actor);
        turnTowardTarget(actor);
        BS11_FINISH();
    }
}

void createBloodPulse(Actor *actor)
{
    AttackPulse *body = 0;
    Vec4 delta = {0, 0, 300, 1};
    Matrix4 matrix;
    body = (AttackPulse *)createTask(updateBloodPulse, 9300, sizeof(AttackPulse), "BLBT");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&body->position, &actor->lighting, 1);
        attachmentMatrix(&matrix, &actor->lighting, 9, 1);
        matrix.rows[3].x = matrix.rows[3].y = matrix.rows[3].z = 0;
        matrix.rows[3].w = 1;
        applyRotationY(&matrix, &matrix, -1.5707964f);
        applyMatrix(&delta, &matrix, &delta);
        addDisplacement(&body->position, &body->position, &delta);
        initAttackBody(body, actor, 5, 100, -10, 0x800000, 3);
        assignActorSerial(body);
        body->speed = 0;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        body->timer = 0;
        registerActor(body);
    }
}

void updateBloodPulse(void *data)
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
        ++body->phase;
    case 1:
        if (body->timer++ < (gameFlags & Timing50Hz ? 8 : 10))
            break;
        ++body->phase;
    case 2:
        unregisterActor(body);
    case 3:
        ++body->phase;
        return;
    }
    if (!body->hit)
        return;
    copyVector(&result.point, &body->position);
    result.point.w = 1;
    unregisterActor(body);
    body->phase = 3;
}
