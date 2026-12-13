#include "lava.h"
#include "linkage.h"
#include "stage.h"
#include "view.h"

DATA_SECTION Vec4 channelVents[16] = {
    {740, -654, -2951, 1},
    {1960, -353, -4411, 1},
    {1750, -952, -3040, 1},
    {2759, -653, -2650, 1},
    {2759, -653, -2085, 1},
    {2439, -653, -2216, 1},
    {2884, -653, -590, 1},
    {2752, -653, -910, 1},
    {2541, -653, -590, 1},
    {2393, -653, -784, 1},
    {1100, 0, -1500, 1},
    {1500, 0, -1500, 1},
    {1300, 0, -1800, 1},
    {1537, -653, -2360, 1},
    {1199, -653, -2360, 1},
    {1044, -653, -2352, 1}
};

DATA_SECTION Vec4 pipeVents[17] = {
    {710, -654, -2510, 1},
    {3170, -353, -3970, 1},
    {1952, -520, -3322, 1},
    {1536, -150, -4769, 1},
    {1431, -350, -3960, 1},
    {1420, -210, -3920, 1},
    {1131, -420, -3551, 1},
    {3324, -680, -600, 1},
    {2764, -680, -1936, 1},
    {2751, -770, -1948, 1},
    {2271, -700, -1867, 1},
    {2260, -650, -2332, 1},
    {2260, -650, -2278, 1},
    {1729, -714, -1921, 1},
    {1729, -691, -1875, 1},
    {1708, -650, -1723, 1},
    {1708, -650, -1514, 1}
};

DATA_SECTION Vec4 lavaVents[10] = {
    {3170, -353, -4260, 1},
    {3081, -353, -3941, 1},
    {2778, -353, -3941, 1},
    {2550, -353, -4200, 1},
    {1750, -950, -3746, 1},
    {1800, -353, -4700, 1},
    {2120, -650, -2180, 1},
    {1830, -650, -2290, 1},
    {2000, -650, -1720, 1},
    {1850, -650, -1930, 1}
};

#define VENT_TIMER(update, name) \
    VentTimer *current = (VentTimer *)createTask(update, 0, sizeof(VentTimer), name); \
    if (current) { \
        current->group = 17; \
        current->delay = 50; \
    } \
    return current

VentTimer *startChannelSteam()
{
    VENT_TIMER(updateChannelSteam, "MizoS");
}

void updateChannelSteam(void *data)
{
    VentTimer *current = (VentTimer *)data;
    int i;
    Vec4 velocity;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (current->delay)
        --current->delay;
    else {
        i = randomBelow(16);
        if (distanceSquared(&primaryCamera->eye, &channelVents[i]) < 4000000) {
            velocity.x = 0;
            velocity.y = (randomUnit() + -2.0f) * 1;
            velocity.z = 0;
            velocity.w = 0;
            createWideSteam(&channelVents[i], &velocity, (short)(randomBelow(60) + 140));
        }
        current->delay = (short)randomBelow(50);
    }
}

VentTimer *startPipeSteam()
{
    VENT_TIMER(updatePipeSteam, "PipeS");
}

void updatePipeSteam(void *data)
{
    VentTimer *current = (VentTimer *)data;
    int i;
    Vec4 velocity;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (current->delay)
        --current->delay;
    else {
        i = randomBelow(17);
        if (distanceSquared(&primaryCamera->eye, &pipeVents[i]) < 4000000) {
            velocity.x = 0;
            velocity.y = (randomUnit() + 1) * 3;
            velocity.z = 0;
            velocity.w = 0;
            createSteam(&pipeVents[i], &velocity, (short)(randomBelow(40) + 80));
        }
        current->delay = (short)randomBelow(50);
    }
}

VentTimer *startLavaVents()
{
    VENT_TIMER(updateLavaVents, "MLava");
}

void updateLavaVents(void *data)
{
    VentTimer *current = (VentTimer *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (current->delay)
        --current->delay;
    else {
        i = randomBelow(10);
        if (distanceSquared(&primaryCamera->eye, &lavaVents[i]) < 4000000)
            createLavaSpray(&lavaVents[i], (short)(randomBelow(40) + 60));
        current->delay = (short)randomBelow(50);
    }
}

void startLavaEffects()
{
    startChannelSteam();
    startPipeSteam();
    startLavaVents();
    startLavaSmoke();
}
