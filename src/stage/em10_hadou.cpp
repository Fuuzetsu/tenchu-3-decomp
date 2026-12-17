#include "view.h"
#include "actor_events.h"
#include "actor_terrain.h"
#include "attack_body.h"
#include "body_list.h"
#include "em10_actions.h"
#include "gun_effect.h"
#include "hadou.h"
#include "screen.h"

void createEm10Hadou(Actor *actor)
{
    AttackPulse *body = 0;
    Vec4 joint;
    jointPosition(&joint, &actor->enemyTarget->lighting, 9);
    body = (AttackPulse *)createTask(updateEm10Hadou, 9300, sizeof(AttackPulse), "HADOU");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&body->position, &actor->lighting, 6);
        initAttackBody(body, actor, 8, 20, 0, 0x800000, 3);
        assignActorSerial(body);
        copyVector(&body->rotation, &actor->lighting.rotation);
        body->speed = gameFlags & Timing50Hz ? 6.6f : 5.5f;
        body->phase = 0;
        body->distance = 0;
        body->timer = 0;
        body->hit = 0;
        body->hadou = (Hadou *)createHadou(&body->position);
        registerActor(body);
    }
}

void updateEm10Hadou(void *task)
{
    AttackPulse *current = (AttackPulse *)task;
    CollisionResult collision;
    Matrix4 basis;
    struct {
        Vec4 joint, offset;
        float ground;
        Vec4 delta;
        Actor *target;
        Vec4 turn;
    } aim;
    aim.delta.x = 0;
    aim.delta.y = 0;
    aim.delta.z = 0;
    aim.delta.w = 1;
    if ((stageSignals & EndStage) || current->phase >= 4) {
        unregisterActor(current);
        destroyTask((Task *)task);
        return;
    }
    switch (current->phase) {
    case 0:
        if (++current->timer < (gameFlags & Timing50Hz ? 25 : 30))
            break;
        ++current->phase;
    case 1:
        aim.target = current->owner->enemyTarget;
        jointPosition(&aim.joint, &aim.target->lighting, 9);
        subtractPosition(&aim.offset, &aim.joint, &current->position);
        aim.offset.w = FLOAT_COMPONENT(1.0f);
        aim.turn.y = headingXZ(aim.offset.x, aim.offset.z);
        rotateY(&basis, &identity, -aim.turn.y);
        applyMatrix(&aim.offset, &basis, &aim.offset);
        aim.turn.x = headingXZ(aim.offset.y, aim.offset.z);
        aim.turn.x = wrapAngle(aim.turn.x - current->rotation.x);
        aim.turn.y = wrapAngle(aim.turn.y - current->rotation.y);
        if (aim.turn.x > 0) {
            if (aim.turn.x > 0.08f)
                aim.turn.x = 0.08f;
        } else if (0.0f > aim.turn.x) {
            if (-0.08f > aim.turn.x)
                aim.turn.x = -0.08f;
        } else {
            aim.turn.x = 0;
        }
        current->rotation.x = wrapAngle(current->rotation.x + aim.turn.x);
        if (aim.turn.y > 0) {
            if (aim.turn.y > 0.05f)
                aim.turn.y = 0.05f;
        } else if (0.0f > aim.turn.y) {
            if (-0.05f > aim.turn.y)
                aim.turn.y = -0.05f;
        } else {
            aim.turn.y = 0;
        }
        current->rotation.y = wrapAngle(current->rotation.y - aim.turn.y);
        current->rotation.z = FLOAT_COMPONENT(0.0f);
        rotateX(&basis, &identity, current->rotation.x);
        rotateY(&basis, &basis, current->rotation.y);
        current->direction.x = current->direction.y = 0;
        current->direction.z = -current->speed;
        current->direction.w = 1;
        applyMatrix(&aim.delta, &basis, &current->direction);
        if (++current->timer < (gameFlags & Timing50Hz ? 200 : 240))
            break;
        ++current->phase;
    case 2:
        unregisterActor(current);
    case 3:
        // Expiry falls through with phase 2, so phase 3 releases it again.
        releaseHadou(current->hadou);
        ++current->phase;
        return;
    }
    if (current->hit) {
        copyVector(&collision.point, &current->position);
    } else {
        if (traceBody(current, &aim.delta, &collision, 0xffffff, 0x800000)) {
            current->hit = 1;
            goto impact;
        }
        addPosition(&current->position, &aim.delta);
        current->distance += current->speed;
        if (!aboveTerrain(current, &aim.ground)) {
            copyVector(&collision.point, &current->position);
            current->hit = 1;
            goto impact;
        }
        return;
    }
impact:
    collision.point.w = 1;
    createGunHit(&collision.point);
    playActorSound(0xc38, current);
    unregisterActor(current);
    current->phase = 3;
}
