#include "gun_effect.h"
#include "linkage.h"
#include "model_motion.h"
#include "screen.h"
#include "send_effect.h"

DATA_SECTION short stopGunTrails;

void createGunFire(ModelLighting *model, Vec4 *direction)
{
    int p;
    GunSmokeTrail *puffs;
    GunFireTrail *fireStreak;
    GunSmoke *smoke;
    Vec4 location;
    Matrix4 basis;
    Vec4 forward;
    GunSparks *spark;
    GunFlash *fire;
    stopGunTrails = 0;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 80;
        event.option = effectModelId(model);
        packEffectPosition(event.value, direction);
        recordEffect(&event, 0);
    }
    if (model->modelId == 22) {
        location.x = -44.5537f;
        location.y = -0.8063f;
        location.z = 16.9351f;
        location.w = 1;
    } else {
        location.x = -17.96358f;
        location.y = -6.95063f;
        location.z = -0.54375f;
        location.w = 1;
    }
    attachmentMatrix(&basis, model, 5, 0);
    applyMatrix(&location, &basis, &location);
    if (lengthXYZ(direction) < 0.00001f) {
        jointPosition(&forward, model, 5);
        subtractVector(&forward, &location, &forward);
    } else {
        copyVector(&forward, direction);
    }

    fire = (GunFlash *)createTask(updateGunFlash, 23000, sizeof(GunFlash), "GunFire");
    if (fire) {
        fire->alternate = drawGunFlash;
        fire->group = 17;
        copyVector(&fire->origin, &location);
        fire->origin.w = 1;
        fire->timer = 15;
        for (p = 0; p < 10; ++p) {
            copyVector(&fire->velocity[p], &forward);
            fire->phase[p] = 0;
        }
    }
    smoke = (GunSmoke *)createTask(updateGunSmoke, 23001, sizeof(GunSmoke), "GunSmk");
    if (smoke) {
        smoke->alternate = drawGunSmoke;
        smoke->group = 17;
        copyVector(&smoke->origin, &location);
        smoke->origin.w = 1;
        smoke->timer = 110;
        for (p = 0; p < 10; ++p)
            smoke->phase[p] = 0;
    }
    fireStreak = (GunFireTrail *)createTask(updateGunFireTrail, 23000, sizeof(GunFireTrail), "GunTF");
    if (fireStreak) {
        fireStreak->alternate = drawGunFireTrail;
        fireStreak->group = 17;
        copyVector(&fireStreak->origin, &location);
        fireStreak->origin.w = 1;
        fireStreak->timer = 15;
        for (p = 0; p < 5; ++p) {
            copyVector(&fireStreak->velocity[p], &forward);
            fireStreak->velocity[p].w = 0;
            fireStreak->phase[p] = 0;
        }
    }
    puffs = (GunSmokeTrail *)createTask(updateGunSmokeTrail, 23000, sizeof(GunSmokeTrail), "GunTS");
    if (puffs) {
        puffs->alternate = drawGunSmokeTrail;
        puffs->group = 17;
        copyVector(&puffs->origin, &location);
        puffs->origin.w = 1;
        puffs->timer = 66;
        for (p = 0; p < 20; ++p) {
            copyVector(&puffs->direction[p], &forward);
            puffs->direction[p].w = 0;
            puffs->phase[p] = 0;
        }
    }
    spark = (GunSparks *)createTask(updateGunSparks, 23000, sizeof(GunSparks), "GunSp");
    if (spark) {
        spark->alternate = drawGunSparks;
        spark->group = 17;
        copyVector(&spark->origin, &location);
        spark->origin.w = 1;
        spark->timer = 5;
        for (p = 0; p < 10; ++p) {
            copyVector(&spark->anchor[p], &spark->origin);
            copyVector(&spark->velocity[p], &forward);
            spark->velocity[p].w = 0;
        }
        spark->phase = 0;
    }
}

void endGunTrails()
{
    stopGunTrails = 1;
}

Task *createNakSpark(ModelLighting *model)
{
    NakSpark *current;
    RECORD_MODEL_EFFECT(81, model);
    current = (NakSpark *)createTask(updateNakSpark, 23000, sizeof(NakSpark), "NakSP");
    current->model = model;
    current->frame = 0;
    return current;
}

void updateNakSpark(void *data)
{
    NakSpark *current = (NakSpark *)data;
    Vec4 direction;
    if (gameFlags & Timing50Hz) {
        if ((stageSignals & EndStage) || current->frame > 115 || (current->model->renderFlags & 0x400)) {
            destroyTask((Task *)data);
            return;
        }
        switch (current->frame) {
        case 62:
        case 73:
        case 84:
        case 95:
        case 114:
            zeroVector(&direction);
            createGunFire(current->model, &direction);
        }
    } else {
        if ((stageSignals & EndStage) || current->frame > 137 || (current->model->renderFlags & 0x400)) {
            destroyTask((Task *)data);
            return;
        }
        switch (current->frame) {
        case 75:
        case 88:
        case 101:
        case 114:
        case 137:
            zeroVector(&direction);
            createGunFire(current->model, &direction);
        }
    }
    ++current->frame;
}

void createJointMcGunEffect(ModelLighting *model, int joint, const Vec4 *vector, int option)
{
    Vec4 origin, speed, advance;
    normalizedVector(&speed, vector);
    scaleXYZ(&speed, &speed, 10);
    scaleXYZ(&advance, &speed, 4);
    jointPosition(&origin, model, joint);
    addVector(&origin, &origin, &advance);
    createMcGunEffect(&origin, &speed, option);
}
