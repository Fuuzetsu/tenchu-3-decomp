#include "actor_terrain.h"
#include "attack_body.h"
#include "body_list.h"
#include "em11_actions.h"
#include "actor_events.h"
#include "replay_effects.h"
#include "screen.h"

void updateEm11Shot(void *task)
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
        if (current->distance < 800)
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
    } else if (traceBody(current, &delta, &collision, 0xffffff, 0x800000)) {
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
    createItemLight(&collision.point);
    playActorSound(0xc36, current);
    unregisterActor(current);
    current->phase = 3;
}

void fireEm11Shot(Actor *actor, int joint)
{
    AttackPulse *body = 0;
    Vec4 aim;
    jointPosition(&aim, &actor->enemyTarget->lighting, 9);
    body = (AttackPulse *)createTask(updateEm11Shot, 9300, sizeof(AttackPulse), "SYAKU");
    if (body) {
        initBody(body, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&body->position, &actor->lighting, joint);
        initAttackBody(body, actor, 10, 10, 0, 0x800100, 3);
        assignActorSerial(body);
        // Only the elevation follows the target. X and Z use the shooter's heading.
        subtractPosition(&body->direction, &aim, &body->position);
        normalizeXYZ(&body->direction);
        body->direction.x = -sine(actor->lighting.rotation.y);
        body->direction.z = -cosine(actor->lighting.rotation.y);
        body->direction.w = 1;
        body->speed = gameFlags & Timing50Hz ? 36.0f : 30.0f;
        body->phase = 0;
        body->distance = 0;
        body->hit = 0;
        registerActor(body);
    }
}
