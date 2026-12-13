#include "fire_effect.h"
#include "stage.h"

FireEffect *createFireEffect(const Vec4 *position)
{
    FireEffect *fire = (FireEffect *)createTask(updateFireEffect, 0, sizeof(FireEffect), "fireA");
    if (fire) {
        fire->position = position;
        fire->phase = 0;
        fire->stop = 0;
        fire->particles = 0;
        fire->smoke = 0;
    }
    return fire;
}

void updateFireEffect(void *data)
{
    FireEffect *fire = (FireEffect *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (fire->stop) {
        if (fire->particles)
            fire->particles->stop = 1;
        if (fire->smoke)
            fire->smoke->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    switch (fire->phase) {
    case 0:
        ++fire->phase;
        break;
    case 1:
        fire->particles = (FireSprites *)createTask(updateFireParticles, 0x59d8, sizeof(FireSprites), "FAfire");
        if (fire->particles) {
            fire->particles->alternate = drawFireParticles;
            fire->particles->position = fire->position;
            fire->particles->phase = 0;
            fire->particles->stop = 0;
        }
        fire->smoke = (FireSmoke *)createTask(updateFireSmoke, 0x59d8, sizeof(FireSmoke), "FAsmk");
        if (fire->smoke) {
            fire->smoke->alternate = drawFireSmoke;
            fire->smoke->position = fire->position;
            fire->smoke->phase = 0;
            fire->smoke->stop = 0;
        }
        fire->flash = (FireFlash *)createTask(updateFireFlash, 0x59d8, sizeof(FireFlash), "FAflash");
        if (fire->flash) {
            fire->flash->alternate = drawFireFlash;
            copyVector(&fire->flash->position, fire->position);
            fire->flash->alpha = 255;
            fire->flash->phase = 0;
        }
        fire->trail = (FireTrail *)createTask(updateFireTrail, 0x59d8, sizeof(FireTrail), "FAsm2");
        if (fire->trail) {
            fire->trail->alternate = drawFireTrail;
            for (int i = 0; i < 20; ++i)
                copyVector(&fire->trail->points[i], fire->position);
            fire->trail->phase = 0;
        }
        ++fire->phase;
        break;
    }
}

void stopFireEffect(FireEffect *effect)
{
    effect->stop = 1;
}
