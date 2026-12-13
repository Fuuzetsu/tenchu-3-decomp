#include "fire_burst.h"
#include "send_effect.h"

void createFireBurst(Vec4 *position)
{
    BurstFire *emitter, *plume;
    BurstSmoke *hazeTask;
    BurstSparks *sparks;
    int i;
    RECORD_POINT_EFFECT(29, position);
    emitter = (BurstFire *)createTask(updateBurstFire, 23000, sizeof(BurstFire), "aeFire");
    if (emitter) {
        emitter->alternate = drawBurstFire;
        copyVector(&emitter->center, position);
        emitter->center.w = 1;
        emitter->life = 60;
        for (i = 0; i < 20; ++i) {
            emitter->angle[i] = 0;
            emitter->phase[i] = 0;
        }
    }
    plume = (BurstFire *)createTask(updateBurstPlume, 23000, sizeof(BurstFire), "aeFir2");
    if (plume) {
        plume->alternate = drawBurstPlume;
        copyVector(&plume->center, position);
        plume->center.w = 1;
        plume->life = 80;
        for (i = 0; i < 20; ++i) {
            plume->angle[i] = 0;
            plume->phase[i] = 0;
        }
    }
    hazeTask = (BurstSmoke *)createTask(updateBurstSmoke, 23001, sizeof(BurstSmoke), "aeSmok");
    if (hazeTask) {
        hazeTask->alternate = drawBurstSmoke;
        copyVector(&hazeTask->center, position);
        hazeTask->center.w = 1;
        hazeTask->life = 160;
        for (i = 0; i < 30; ++i)
            hazeTask->phase[i] = 0;
    }
    sparks = (BurstSparks *)createTask(updateBurstSparks, 23000, sizeof(BurstSparks), "aeSpark");
    if (sparks) {
        sparks->alternate = drawBurstSparks;
        sparks->phase = 0;
        sparks->life = 240;
        for (i = 0; i < 30; ++i)
            copyVector(&sparks->segment[i].tail, position);
    }
}
