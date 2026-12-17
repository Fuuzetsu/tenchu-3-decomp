#include "attachment.h"
#include "guard_cancel.h"
#include "lighting.h"
#include "screen.h"
#include "send_effect.h"
#include "view.h"

#define WEAPON ((EquipmentAttachment *)attachment)
#define LAST_SAMPLE WEAPON->trail[(attachment->trailIndex - 1) & 7]

Task *createGuardCancel(ActorAttachment *attachment, ModelLighting *model, short joint, int option)
{
    GuardCancel *current;
    Vec4 offset;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 10;
        event.option = effectModelId(model);
        event.value[3] = joint;
        recordEffect(&event, 1);
    }
    current = (GuardCancel *)createTask(updateGuardCancel, 23010, sizeof(GuardCancel), "GCncl");
    if (current) {
        current->alternate = drawGuardCancel;
        current->group = 17;
        if (attachment) {
            subtractVector(&offset, &LAST_SAMPLE[1], &LAST_SAMPLE[0]);
            scaleXYZ(&offset, &offset, 0.6f);
            addVector(&current->center, &offset, &LAST_SAMPLE[0]);
        } else
            jointPosition(&current->center, model, joint);
        current->timer = 30;
        current->flash.phase = 0;
        current->sparks.phase = 0;
        current->waves.phase = 0;
    }
    drawScreenQuad(0xffffff, 0x40808080, 1, 1);
    return current;
}

void updateGuardCancel(void *data)
{
    GuardCancel *current = (GuardCancel *)data;
    Vec4 white;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    updateGuardFlash(current, &current->flash);
    updateGuardSparks(current, &current->sparks);
    updateGuardWaves(current, &current->waves);
    if (current->timer)
        --current->timer;
    if (current->timer > 25) {
        white.x = 1;
        white.y = 1;
        white.z = 1;
        white.w = 1;
        addDynamicLight(&current->center, &white, 100, 1, 0);
    }
}

void drawGuardCancel(void *data)
{
    GuardCancel *current = (GuardCancel *)data;
    drawGuardFlash(current, &current->flash);
    drawGuardSparks(current, &current->sparks);
    drawGuardWaves(current, &current->waves);
}

void updateGuardFlash(GuardCancel *effect, GuardFlash *flash)
{
    switch (flash->phase) {
    case 0:
        flash->angle = wrapAngle((randomUnit() + -0.5f) * 6.2831855f);
        flash->spin = -0.03f;
        flash->alpha = 30;
        ++flash->phase;
        break;
    case 1:
        flash->angle = wrapAngle(flash->angle + flash->spin);
        if (flash->alpha >= 1)
            flash->alpha -= 1;
    }
    drawGuardFlash(effect, flash);
}

void updateGuardSparks(GuardCancel *effect, GuardSparks *sparks)
{
    int i;
    Vec4 offset;
    switch (sparks->phase) {
    case 0:
        for (i = 0; i < 40; ++i) {
            sparks->velocity[i].x = (randomUnit() + -0.5f) * 10;
            sparks->velocity[i].y = (randomUnit() + -0.5f) * 10;
            sparks->velocity[i].z = (randomUnit() + -0.5f) * 10;
            sparks->velocity[i].w = 0;
            copyVector(&sparks->point[i][0], &effect->center);
            scaleXYZ(&offset, &sparks->velocity[i], 5);
            addVector(&sparks->point[i][0], &sparks->point[i][0], &offset);
            copyVector(&sparks->point[i][1], &sparks->point[i][0]);
            sparks->life[i] = randomBelow(20) + 10;
            sparks->alpha[i] = (unsigned char)(sparks->life[i] * 10);
        }
        ++sparks->phase;
        break;
    case 1:
        for (i = 0; i < 40; ++i) {
            scaleXYZ(&sparks->velocity[i], &sparks->velocity[i], 0.98f);
            copyVector(&sparks->point[i][1], &sparks->point[i][0]);
            scaleXYZ(&offset, &sparks->velocity[i], 3);
            subtractVector(&sparks->point[i][1], &sparks->point[i][1], &offset);
            addVector(&sparks->point[i][0], &sparks->point[i][0], &sparks->velocity[i]);
            if (sparks->alpha[i] >= 10)
                sparks->alpha[i] -= 10;
            if (sparks->life[i])
                --sparks->life[i];
        }
    }
    drawGuardSparks(effect, sparks);
}

void updateGuardWaves(GuardCancel *effect, GuardWaves *waves)
{
    int i, index;
    Matrix4 matrix;
    switch (waves->phase) {
    case 0:
        for (i = 0; i < 2; ++i) {
            waves->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            waves->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            waves->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            waves->rotation[i].w = 0;
            waves->radius[i] = randomUnit() * 10;
            for (index = 0; index < 4; ++index)
                copyVector(&waves->point[i][index], &effect->center);
        }
        waves->alpha = 120;
        ++waves->phase;
        break;
    case 1:
        for (i = 0; i < 2; ++i) {
            waves->radius[i] += 12;
            for (index = 0; index < 4; ++index)
                zeroVector(&waves->point[i][index]);
            waves->point[i][0].x -= waves->radius[i];
            waves->point[i][0].z -= waves->radius[i];
            waves->point[i][1].x += waves->radius[i];
            waves->point[i][1].z -= waves->radius[i];
            waves->point[i][2].x -= waves->radius[i];
            waves->point[i][2].z += waves->radius[i];
            waves->point[i][3].x += waves->radius[i];
            waves->point[i][3].z += waves->radius[i];
            for (index = 0; index < 4; ++index) {
                rotateXYZ(&matrix, &identity, &waves->rotation[i]);
                applyMatrix(&waves->point[i][index], &matrix, &waves->point[i][index]);
                addVector(&waves->point[i][index], &effect->center, &waves->point[i][index]);
            }
        }
        if (waves->alpha >= 8)
            waves->alpha -= 8;
        else
            waves->alpha = 0;
    }
    drawGuardWaves(effect, waves);
}
