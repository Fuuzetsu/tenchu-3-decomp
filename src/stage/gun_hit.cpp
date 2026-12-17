#include "gun_effect.h"
#include "lighting.h"
#include "screen.h"
#include "send_effect.h"

void createGunHit(Vec4 *position)
{
    int p;
    GunHitSparks *lines;
    GunHitSmoke *haze;
    GunHitFlash *burst;
    RECORD_POINT_EFFECT(82, position);
    haze = (GunHitSmoke *)createTask(updateGunHitSmoke, 23000, sizeof(GunHitSmoke), "GunHS");
    if (haze) {
        haze->alternate = drawGunHitSmoke;
        haze->group = 17;
        copyVector(&haze->origin, position);
        haze->timer = 45;
        for (p = 0; p < 5; ++p)
            haze->phase[p] = 0;
    }
    lines = (GunHitSparks *)createTask(updateGunHitSparks, 23000, sizeof(GunHitSparks), "GunHP");
    if (lines) {
        lines->alternate = drawGunHitSparks;
        lines->group = 17;
        copyVector(&lines->origin, position);
        lines->timer = 12;
        for (p = 0; p < 20; ++p)
            lines->phase[p] = 0;
    }
    burst = (GunHitFlash *)createTask(updateGunHitFlash, 23000, sizeof(GunHitFlash), "GunHt");
    if (burst) {
        burst->alternate = drawGunHitFlash;
        burst->group = 17;
        copyVector(&burst->origin, position);
        burst->timer = 30;
        for (p = 0; p < 10; ++p)
            burst->phase[p] = 0;
    }
}

void updateGunHitFlash(void *data)
{
    GunHitFlash *current = (GunHitFlash *)data;
    int i;
    Vec4 offset;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->origin);
            offset.x = (randomUnit() + -0.5f) * 6;
            offset.y = (randomUnit() + -0.5f) * 6;
            offset.z = (randomUnit() + -0.5f) * 6;
            offset.w = 0;
            addVector(&current->position[i], &current->position[i], &offset);
            current->velocity[i].x = (randomUnit() + -0.5f) * 0.5f;
            current->velocity[i].y = randomUnit() + -0.8f;
            current->velocity[i].z = (randomUnit() + -0.5f) * 0.5f;
            current->velocity[i].w = 0;
            current->life[i] = randomBelow(20);
            current->tile[i] = randomBelow(4);
            current->alpha[i] = (unsigned char)(current->life[i] * 10 + 40);
            current->radius[i] = randomUnit() * 10 + current->timer / 2.0f;
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y -= 0.1f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (current->life[i])
                --current->life[i];
            else if (current->timer > 20)
                current->phase[i] = 0;
            if (!(current->life[i] % 5))
                ++current->tile[i];
            if (current->tile[i] > 3)
                current->tile[i] = 0;
            if (current->alpha[i] >= 10)
                current->alpha[i] -= 10;
            if (current->radius[i] >= 2)
                current->radius[i] -= 1;
        }
    }
    drawGunHitFlash(data);
    if (current->timer)
        --current->timer;
}

void updateGunHitSmoke(void *data)
{
    GunHitSmoke *current = (GunHitSmoke *)data;
#define RISE_BIAS -0.9f
#define PUFF_LIFE 30
#define MIN_ALPHA 20
#define PUFF_RADIUS randomUnit() * 60
#include "impact_smoke.inl"
    drawGunHitSmoke(data);
    if (current->timer)
        --current->timer;
}

void updateGunHitSparks(void *data)
{
    GunHitSparks *current = (GunHitSparks *)data;
    Vec4 color;
#define LIGHT_FIRST_SPARK
#define SPARK_SPEED 8
#define SPARK_LIFE 10
#include "impact_sparks.inl"
    drawGunHitSparks(data);
    if (current->timer)
        --current->timer;
}
