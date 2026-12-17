#include "actor_terrain.h"
#include "attack_body.h"
#include "body_list.h"
#include "bs04_actions.h"
#include "gun_effect.h"
#include "replay_effects.h"
#include "screen.h"

void updateBs04Shot(void *task)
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
        playActorSound(0xc84, current);
        ++current->phase;
    case 1:
        scaleXYZ(&delta, &current->direction, current->speed);
        if (current->distance < 2400)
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
        current->hit = 1;
    } else {
        addPosition(&current->position, &delta);
        current->distance += current->speed;
        if (!aboveTerrain(current, &ground)) {
            copyVector(&collision.point, &current->position);
            current->hit = 1;
        } else {
            return;
        }
    }
    collision.point.w = 1;
    createGunHit(&collision.point);
    playActorSound(0xc38, current);
    unregisterActor(current);
    current->phase = 3;
}

void fireBs04Shot(Actor *actor, int joint)
{
    AttackPulse *current = 0;
    Vec4 target;
    current = (AttackPulse *)createTask(updateBs04Shot, 9300, sizeof(AttackPulse), "FMGB");
    if (current) {
        initBody(current, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&current->position, &actor->lighting, joint);
        initAttackBody(current, actor, 10, 10, 0, 0x800000, 3);
        assignActorSerial(current);
        if (!isPlayerActor(actor)) {
            jointPosition(&target, &actor->enemyTarget->lighting, 9);
            subtractPosition(&current->direction, &target, &current->position);
        } else {
            current->direction.x = -sine(actor->lighting.rotation.y);
            current->direction.y = 0;
            current->direction.z = -cosine(actor->lighting.rotation.y);
        }
        normalizeXYZ(&current->direction);
        current->direction.w = 1;
        current->speed = gameFlags & Timing50Hz ? 36.0f : 30.0f;
        current->phase = 0;
        current->distance = 0;
        current->hit = 0;
        registerActor(current);
        // The fourth argument is the hit flag's address. The effect
        // accepts the 32-bit value but never reads it.
        createJointMcGunEffect(&actor->lighting, joint, &current->direction,
                               (int)(long)&current->hit);
    }
}
