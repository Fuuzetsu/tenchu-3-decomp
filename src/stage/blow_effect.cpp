#include "blow_effect.h"
#include "linkage.h"
#include "screen.h"
#include "send_effect.h"
#include "view.h"

DATA_SECTION Vec4 blowCorners[4] = {
    {-8, 40, 0, 1}, {8, 40, 0, 1}, {-8, 0, 0, 1}, {8, 0, 0, 1}
};
DATA_SECTION Vec4 blowSpeeds[4] = {
    {0, 3, 0, 1}, {0, 3, 0, 1}, {0, 6, 0, 1}, {0, 6, 0, 1}
};

Task *createBlowEffect(Vec4 *position, ModelLighting *model)
{
    BlowEffect *current;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 4;
        event.option = effectModelId(model);
        packEffectPosition(event.value, position);
        recordEffect(&event, 0);
    }
    current = (BlowEffect *)createTask(updateBlowEffect, 23000, sizeof(BlowEffect), "Blow");
    if (current) {
        current->alternate = drawBlowEffect;
        current->group = 17;
        copyVector(&current->origin, position);
        copyVector(&current->rotation, &model->rotation);
        current->timer = 60;
        current->chips.phase = 0;
        for (i = 0; i < 10; ++i)
            current->streaks.phase[i] = 0;
        current->sphere = createFixedSphere(&current->origin, 30, 0x20404040, 0);
        current->glowTime = 5;
    }
    return current;
}

void updateBlowEffect(void *data)
{
    BlowEffect *current = (BlowEffect *)data;
    if ((stageSignals & EndStage) || !current->timer) {
        if (current->sphere)
            current->sphere->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    if (current->timer)
        --current->timer;
    if (current->sphere) {
        current->sphere->alpha = (unsigned char)(current->glowTime * 2);
        current->sphere->radius += 20;
    }
    if (current->glowTime)
        --current->glowTime;
    else {
        if (current->sphere)
            current->sphere->stop = 1;
        current->sphere = 0;
    }
    updateBlowChips(current, &current->chips);
    updateBlowStreaks(current, &current->streaks);
    drawBlowEffect(data);
}

void drawBlowEffect(void *data)
{
    BlowEffect *current = (BlowEffect *)data;
    drawBlowChips(current, &current->chips);
    drawBlowStreaks(current, &current->streaks);
}

void updateBlowChips(BlowEffect *hit, BlowChips *chips)
{
    int i;
    switch (chips->phase) {
    case 0:
        for (i = 0; i < 20; ++i) {
            copyVector(&chips->position[i], &hit->origin);
            chips->velocity[i].x = (randomUnit() + -0.5f) * 30;
            chips->velocity[i].y = (randomUnit() + -0.5f) * 30;
            chips->velocity[i].z = (randomUnit() + -2.0f) * 10;
            chips->velocity[i].w = 0;
            copyVector(&chips->rotation[i], &hit->rotation);
            chips->spin[i].x = randomUnit() + -0.5f;
            chips->spin[i].y = randomUnit() + -0.5f;
            chips->spin[i].z = randomUnit() + -0.5f;
            chips->spin[i].w = 0;
            chips->alpha[i] = 0;
            chips->life[i] = randomBelow(10) + 40;
        }
        ++chips->phase;
        break;
    case 1:
        for (i = 0; i < 20; ++i) {
            scaleXYZ(&chips->velocity[i], &chips->velocity[i], 0.97f);
            chips->velocity[i].y += 0.4f;
            addDisplacement(&chips->position[i], &chips->position[i], &chips->velocity[i]);
            chips->rotation[i].x = wrapAngle(chips->rotation[i].x + chips->spin[i].x);
            chips->rotation[i].y = wrapAngle(chips->rotation[i].y + chips->spin[i].y);
            chips->rotation[i].z = wrapAngle(chips->rotation[i].z + chips->spin[i].z);
            chips->alpha[i] = (unsigned char)(chips->life[i] * 4);
            if (chips->life[i])
                --chips->life[i];
        }
    }
}

void updateBlowStreaks(BlowEffect *hit, BlowStreaks *streaks)
{
    int i, j;
    Matrix4 transform;
    for (i = 0; i < 10; ++i) {
        switch (streaks->phase[i]) {
        case 0:
            streaks->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            streaks->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            streaks->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            streaks->rotation[i].w = 1;
            for (j = 0; j < 4; ++j) {
                translateMatrix(&transform, &identity, &blowCorners[j]);
                rotateXYZ(&transform, &transform, &streaks->rotation[i]);
                translateMatrix(&transform, &transform, &hit->origin);
                applyMatrix(&streaks->points[i][j], &transform, &blowCorners[j]);
                translateMatrix(&transform, &identity, &blowSpeeds[j]);
                rotateXYZ(&transform, &transform, &streaks->rotation[i]);
                applyMatrix(&streaks->velocity[i][j], &transform, &blowSpeeds[j]);
            }
            streaks->tile[i] = randomBelow(2);
            streaks->alpha[i] = 0;
            streaks->timer[i] = randomBelow(10);
            ++streaks->phase[i];
            break;
        case 1:
            if (streaks->timer[i])
                --streaks->timer[i];
            else {
                streaks->timer[i] = 5;
                ++streaks->phase[i];
            }
            break;
        case 2:
            for (j = 0; j < 4; ++j)
                scaleXYZ(&streaks->velocity[i][j], &streaks->velocity[i][j], 0.95f);
            for (j = 0; j < 4; ++j)
                addVector(&streaks->points[i][j], &streaks->points[i][j], &streaks->velocity[i][j]);
            streaks->alpha[i] = (unsigned char)(streaks->timer[i] * 10);
            if (streaks->timer[i])
                --streaks->timer[i];
        }
    }
}
