#include "actor_terrain.h"
#include "attack_body.h"
#include "body_list.h"
#include "em25_actions.h"
#include "actor_events.h"
#include "gun_effect.h"
#include "screen.h"

void updateEm25Shot(void *task)
{
    AttackPulse *current = (AttackPulse *)task;
    CollisionResult collision;
    Vec4 delta;
    float ground;
    if ((stageSignals & EndStage) || current->phase >= 4) {
        unregisterActor(current);
        destroyTask((Task *)task);
        return;
    }
    switch (current->phase) {
    case 0:
        ++current->phase;
    case 1:
        scaleXYZ(&delta, &current->direction, current->speed);
        if (current->distance < 2000)
            break;
        ++current->phase;
    case 2:
        unregisterActor(current);
    case 3:
        ++current->phase;
        return;
    }
    if (current->hit) {
        copyVector(&collision.point, &current->position);
    } else if (traceBody(current, &delta, &collision, 0xffffff, 0x800010)) {
        // Use the impact point returned by traceBody.
    } else {
        addPosition(&current->position, &delta);
        current->distance += current->speed;
        if (!aboveTerrain(current, &ground)) {
            copyVector(&collision.point, &current->position);
        } else {
            return;
        }
    }
    collision.point.w = 1;
    createGunHit(&collision.point);
    playActorSound(0xc36, current);
    unregisterActor(current);
    current->phase = 3;
}

void fireEm25Shot(Actor *actor, int joint)
{
    AttackPulse *body = 0;
    Vec4 aim;
    body = (AttackPulse *)createTask(updateEm25Shot, 9300, sizeof(AttackPulse), "FMGB");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&body->position, &actor->lighting, joint);
        initAttackBody(body, actor, 10, 10, -10, 0x800000, 3);
        assignActorSerial(body);
        jointPosition(&aim, &actor->enemyTarget->lighting, 9);
        subtractPosition(&body->direction, &aim, &body->position);
        normalizeXYZ(&body->direction);
        body->direction.w = 1;
        body->speed = gameFlags & Timing50Hz ? 36.0f : 30.0f;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        registerActor(body);
        playActorSound(0xc34, actor);
    }
}
