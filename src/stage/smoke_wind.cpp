#include "model_rain.h"
#include "smoke.h"
#include "stage0_regions.h"
#include "stage_rain.h"
#include "thunder.h"

void startPlayerStorm(Actor *actor)
{
    SmokeWind *wind = createSmokeWind(3);
    createRain(12, &actor->lighting);
    startStageRain();
    createThunder(&actor->lighting);
}

void selectWindRegion(SmokeWind *wind)
{
    struct Limits { float minX, maxX, minZ, maxZ; };
    Limits bounds[7];
    bounds[0].minX = 500;
    bounds[0].maxX = 2500;
    bounds[0].minZ = -12000;
    bounds[0].maxZ = -10500;
    bounds[1].minX = 3500;
    bounds[1].maxX = 5000;
    bounds[1].minZ = -11000;
    bounds[1].maxZ = -9000;
    bounds[2].minX = 3500;
    bounds[2].maxX = 5000;
    bounds[2].minZ = -2000;
    bounds[2].maxZ = 0;
    bounds[3].minX = 3500;
    bounds[3].maxX = 4500;
    bounds[3].minZ = -5200;
    bounds[3].maxZ = -4200;
    bounds[4].minX = 4500;
    bounds[4].maxX = 5500;
    bounds[4].minZ = -5200;
    bounds[4].maxZ = -4200;
    bounds[5].minX = 2000;
    bounds[5].maxX = 3500;
    bounds[5].minZ = -6500;
    bounds[5].maxZ = -4500;
    bounds[6].minX = 1500;
    bounds[6].maxX = 3500;
    bounds[6].minZ = -10000;
    bounds[6].maxZ = -8000;
    Actor *hero = playerActors[0];
    for (int area = 0; area < 7; ++area) {
        if (hero->stagePosition.x > bounds[area].minX && hero->stagePosition.x < bounds[area].maxX &&
            hero->stagePosition.z > bounds[area].minZ && hero->stagePosition.z < bounds[area].maxZ) {
            wind->region = &stage0Regions.wind[area];
            wind->top = -200;
            wind->bottom = -650;
            return;
        }
    }
    wind->region = 0;
}

#define TURN_WIND(axis) \
    if (wind->target.axis > wind->velocity.axis) \
        wind->step.axis += 0.2f; \
    else \
        wind->step.axis -= 0.2f

void chooseWindTarget(SmokeWind *wind)
{
    wind->frames = randomBelow(100) + 100;
    wind->target.x = (randomUnit() - 0.5f) * 40;
    wind->target.y = randomUnit() * 0.2f;
    wind->target.z = (randomUnit() - 0.5f) * 40;
    wind->target.w = 0;
    TURN_WIND(x);
    TURN_WIND(y);
    TURN_WIND(z);
}

#define STEP_WIND(axis) \
    if (wind->step.axis > 0) { \
        if (wind->velocity.axis <= wind->target.axis) \
            wind->velocity.axis += wind->step.axis; \
    } else { \
        if (wind->velocity.axis >= wind->target.axis) \
            wind->velocity.axis += wind->step.axis; \
    }

void advanceSmokeWind(void *data)
{
    SmokeWind *wind = (SmokeWind *)data;
    if (wind->frames < 0 || wind->frames > 300)
        wind->frames = 0;
    if (wind->frames-- <= 0)
        chooseWindTarget(wind);
    STEP_WIND(x);
    STEP_WIND(y);
    STEP_WIND(z);
    wind->selectRegion(wind);
}

void updateSmokeWind(void *data)
{
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    advanceSmokeWind(data);
}

SmokeWind *createSmokeWind(unsigned flags)
{
    SmokeWind *wind = (SmokeWind *)createTask(updateSmokeWind, 24998, sizeof(SmokeWind), "WIND");
    if (wind) {
        wind->frames = 0;
        wind->unknown4c = 0;
        wind->unknown4e = 0;
        wind->target.x = 0;
        wind->target.y = 0;
        wind->target.z = 0;
        wind->target.w = 0;
        wind->velocity.x = 0;
        wind->velocity.y = 0;
        wind->velocity.z = 0;
        wind->velocity.w = 0;
        wind->step.x = 0;
        wind->step.y = 0;
        wind->step.z = 0;
        chooseWindTarget(wind);
        wind->region = 0;
        if (flags & 2)
            wind->selectRegion = selectWindRegion;
        else
            wind->selectRegion = ignoreWindRegion;
        wind->alternate = emptyTask;
    }
    return wind;
}
