#include "cut_lights.h"
#include "linkage.h"
#include "mission_event.h"

#define TRACK_LIGHT() \
    JointLight *light = (JointLight *)data; \
    if ((stageSignals & EndStage) || light->cut != eventCut || (light->model->renderFlags & 0x400)) { \
        light->glow->stop = 1; \
        destroyTask((Task *)data); \
        return; \
    } \
    jointPosition(&light->center, light->model, light->joint)

void updateJewel(void *data)
{
    TRACK_LIGHT();
    if (light->glow->radius < 20)
        light->glow->radius += 0.5f;
}

void updateBellFlash(void *data)
{
    JointLight *light = (JointLight *)data;
    if ((stageSignals & EndStage) || light->cut != eventCut || (light->model->renderFlags & 0x400)) {
        // Early cancellation leaves the child with a pointer into this task.
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&light->center, light->model, light->joint);
    if (light->glow->radius < 300)
        light->glow->radius += 20;
    else {
        light->glow->stop = 1;
        destroyTask((Task *)data);
    }
}

void updateGrowingBell(void *data)
{
    TRACK_LIGHT();
    if (light->glow->radius < 30)
        light->glow->radius += 0.5f;
}

void updateJointLight(void *data)
{
    TRACK_LIGHT();
}

#define MAKE_LIGHT(name, callback, taskName, radius, rgba) \
    JointLight *name(ModelLighting *model, short joint) \
    { \
        JointLight *light = (JointLight *)createTask(callback, 23000, sizeof(JointLight), taskName); \
        if (light) { \
            light->group = 17; \
            light->model = model; \
            light->joint = joint; \
            jointPosition(&light->center, light->model, light->joint); \
            light->cut = eventCut; \
            light->glow = createSphereGlow(&light->center, radius, rgba, 30); \
        } \
        return light; \
    }

MAKE_LIGHT(growJewel, updateJewel, "Jewel", 5, 0x20401030)
MAKE_LIGHT(lightJewel, updateJointLight, "Jewel", 20, 0x20401030)
MAKE_LIGHT(flashBell, updateBellFlash, "BellF", 5, 0x10504040)
MAKE_LIGHT(growBell, updateGrowingBell, "BellS", 5, 0x20504040)
MAKE_LIGHT(lightBell, updateJointLight, "BellL", 30, 0x20504040)

DATA_SECTION short healingJoints[8] = {8, 20, 12, 14, 16, 18, 23, 28};

void updateHealingLights(void *data)
{
    HealingLights *current = (HealingLights *)data;
    int i;
    if ((stageSignals & EndStage) || !current->time || (current->model->renderFlags & 0x400) ||
        !(missionFlags & SceneRunning)) {
        for (i = 0; i < 8; ++i)
            if (current->glow[i])
                current->glow[i]->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 8; ++i)
        jointPosition(&current->center[i], current->model, healingJoints[i]);
    switch (current->phase) {
    case 0:
        for (i = 0; i < 8; ++i)
            current->glow[i] = createSphereGlow(&current->center[i], 60, current->color, 0);
        current->alpha = 0;
        ++current->phase;
        break;
    case 1:
        if (current->alpha < 20 && !(current->time % 3))
            ++current->alpha;
        else if (current->time < 60)
            current->alpha = (unsigned char)(current->time / 3);
        for (i = 0; i < 8; ++i)
            current->glow[i]->alpha = current->alpha;
    }
    if (current->time)
        --current->time;
}

HealingLights *createHealingLights(ModelLighting *model, short duration)
{
    HealingLights *current = (HealingLights *)createTask(updateHealingLights, 23000,
                                                         sizeof(HealingLights), "HealL");
    int i;
    if (current) {
        current->group = 17;
        current->model = model;
        current->time = duration;
        current->color = 0x404840;
        current->phase = 0;
        for (i = 0; i < 8; ++i)
            current->glow[i] = 0;
    }
    return current;
}

HealingLights *createWarmHealingLights(ModelLighting *model, short duration)
{
    HealingLights *current = createHealingLights(model, duration);
    current->color = 0x201040;
    return current;
}
