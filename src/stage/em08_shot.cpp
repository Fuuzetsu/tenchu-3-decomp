#include "actor_terrain.h"
#include "attack_body.h"
#include "body_list.h"
#include "em08_actions.h"
#include "gun_effect.h"
#include "projection.h"
#include "replay_effects.h"
#include "screen.h"
#include "vanish.h"
#include "view.h"

void updateEm08Shot(void *task)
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
    createGunHit(&collision.point);
    playActorSound(0xc36, current);
    unregisterActor(current);
    current->phase = 3;
}

void fireEm08Shot(Actor *actor, int joint)
{
    AttackPulse *current = 0;
    current = (AttackPulse *)createTask(updateEm08Shot, 9300, sizeof(AttackPulse), "FMGB");
    if (current) {
        initBody(current, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&current->position, &actor->lighting, joint);
        initAttackBody(current, actor, 10, 10, -10, 0x800000, 3);
        assignActorSerial(current);
        if (gameFlags & SplitScreen)
            current->flags9a = 0;
        if (actor->stateFlags & 0x200) {
            Vec4 aim;
            Matrix4 matrix;
            aim.x = 0;
            aim.y = 0;
            aim.z = -1;
            aim.w = 0;
            applyRotationX(&matrix, &identity, actor->lighting.rotation.x);
            applyRotationY(&matrix, &matrix, actor->lighting.rotation.y);
            setProjection(&matrix);
            applyProjection(&current->direction, &aim);
        } else {
            current->direction.x = -sine(actor->lighting.rotation.y);
            current->direction.z = -cosine(actor->lighting.rotation.y);
            current->direction.y = 0;
        }
        current->direction.w = 1;
        current->speed = gameFlags & Timing50Hz ? 36.0f : 30.0f;
        current->phase = 0;
        current->distance = 0;
        current->hit = 0;
        registerActor(current);
        playActorSound(0xc84, actor);
        createJointFlash(&actor->lighting, joint, &current->direction, (int)(long)&current->hit);
    }
}
