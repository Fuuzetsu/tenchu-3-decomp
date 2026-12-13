#include "gun_effect.h"
#include "packet_api.h"
#include "screen.h"

extern int effectViewIndex;

void updateGunFlash(void *data)
{
    GunFlash *current = (GunFlash *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        if (current->timer > 15)
            break;
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->origin);
            delta.x = randomUnit() + -0.5f;
            delta.y = randomUnit() + -0.7f;
            delta.z = randomUnit() + -0.5f;
            delta.w = 0;
            normalizedVector(&current->velocity[i], &current->velocity[i]);
            scaleXYZ(&current->velocity[i], &current->velocity[i], 3);
            addVector(&current->velocity[i], &current->velocity[i], &delta);
            current->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            current->spin[i] = (randomUnit() + -0.5f) * 0.05f;
#include "gun_flash_start.inl"
            break;
        case 1:
            current->velocity[i].y -= 0.05f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->angle[i] = wrapAngle(current->angle[i] + current->spin[i]);
            if (current->life[i])
                --current->life[i];
            current->radius[i] += 2;
#include "gun_flash_fade.inl"
        }
    }
    drawGunFlash(data);
    if (current->timer)
        --current->timer;
}

void updateGunSmoke(void *data)
{
    GunSmoke *current = (GunSmoke *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        if (current->timer > 100)
            break;
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->origin);
            delta.x = (randomUnit() + -0.5f) * 50;
            delta.y = (randomUnit() + -0.5f) * 50;
            delta.z = (randomUnit() + -0.5f) * 50;
            delta.w = 0;
            addVector(&current->position[i], &current->position[i], &delta);
            current->velocity[i].x = randomUnit() + -0.5f;
            current->velocity[i].y = randomUnit() + -0.7f;
            current->velocity[i].z = randomUnit() + -0.5f;
            current->velocity[i].w = 0;
            current->velocity[i].y *= 0.5f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->life[i] = (short)randomBelow(60);
            current->radius[i] = randomUnit() * 5 + 10;
            current->tile[i] = (short)randomBelow(4);
            current->alpha[i] = (unsigned char)current->life[i];
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y -= 0.07f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
#include "gun_smoke_fade.inl"
            if (current->alpha[i] > 0 && (current->timer > 60 || current->timer < 60))
                --current->alpha[i];
            if (!current->life[i] && current->timer > 60)
                current->phase[i] = 0;
        }
    }
    drawGunSmoke(data);
    if (current->timer)
        --current->timer;
}

void updateGunFireTrail(void *data)
{
    GunFireTrail *current = (GunFireTrail *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 5; ++i) {
        if (current->timer > 15)
            break;
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->origin);
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = (randomUnit() + -0.5f) * 20;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 0;
            addVector(&current->position[i], &current->position[i], &delta);
            normalizedVector(&current->velocity[i], &current->velocity[i]);
            scaleXYZ(&current->velocity[i], &current->velocity[i], 5);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
#include "gun_flash_start.inl"
            break;
        case 1:
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (current->life[i])
                --current->life[i];
            current->radius[i] -= 2;
#include "gun_flash_fade.inl"
        }
    }
    drawGunFireTrail(data);
    if (current->timer)
        --current->timer;
    if (stopGunTrails && current->timer > 10)
        current->timer = 10;
}

void updateGunSmokeTrail(void *data)
{
    GunSmokeTrail *current = (GunSmokeTrail *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 20; ++i) {
        if (current->timer > 60)
            break;
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->origin);
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = (randomUnit() + -0.5f) * 20;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 0;
            addVector(&current->position[i], &current->position[i], &delta);
            normalizedVector(&current->direction[i], &current->direction[i]);
            addVector(&current->position[i], &current->position[i], &current->direction[i]);
            current->velocity[i].x = randomUnit() + -0.5f;
            current->velocity[i].y = randomUnit() + -0.7f;
            current->velocity[i].z = randomUnit() + -0.5f;
            current->velocity[i].w = 0;
            addVector(&current->velocity[i], &current->velocity[i], &current->direction[i]);
            current->life[i] = (short)randomBelow(40);
            current->radius[i] = randomUnit() * 3 + 5;
            current->tile[i] = (short)randomBelow(4);
            current->alpha[i] = (unsigned char)current->life[i];
            ++current->phase[i];
            break;
        case 1:
            // The shared origin advances once per live particle.
            addVector(&current->origin, &current->origin, &current->direction[i]);
            current->velocity[i].y -= 0.07f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
#include "gun_smoke_fade.inl"
            // Overlapping thresholds make every positive alpha decay.
            if (current->alpha[i] > 0 && (current->timer > 25 || current->timer < 40))
                --current->alpha[i];
            if (!current->life[i] && current->timer > 25)
                current->phase[i] = 0;
        }
    }
    drawGunSmokeTrail(data);
    if (current->timer)
        --current->timer;
    if (stopGunTrails && current->timer > 25)
        current->timer = 25;
}

void updateGunSparks(void *data)
{
    GunSparks *current = (GunSparks *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        for (i = 0; i < 10; ++i) {
            normalizedVector(&current->velocity[i], &current->velocity[i]);
            scaleXYZ(&current->velocity[i], &current->velocity[i], 5);
            delta.x = (randomUnit() + -0.5f) * 4;
            delta.y = (randomUnit() + -0.5f) * 4;
            delta.z = (randomUnit() + -0.5f) * 4;
            delta.w = 0;
            addVector(&current->anchor[i], &current->anchor[i], &delta);
            copyVector(&current->position[i], &current->anchor[i]);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
        }
        ++current->phase;
        break;
    case 1:
        for (i = 0; i < 10; ++i)
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
    }
    drawGunSparks(data);
    if (current->timer)
        --current->timer;
}
