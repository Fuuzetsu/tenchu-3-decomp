#include "actor_events.h"
#include "area_lights.h"
#include "area_loading.h"
#include "body_list.h"
#include "enemy.h"
#include "fade.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"
#include "stage_scenery.h"

DATA_SECTION PropPlacement stage4Wall[] = {
    {147056, {12303, -4223.889f, -5934, 1}}
};

DATA_SECTION PropPlacement stage4Switches[] = {
    {135728, {5789, -5478, -10769, 1}}
};

struct SwitchArea {
    unsigned short slot, area;
};
DATA_SECTION SwitchArea stage4SwitchAreas[] = {{1, AreaReady | 2}};

void updateStage4Wall(void *task)
{
    StageMechanism *wall = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        destroyTask(wall);
        return;
    }
    if (missionFlags & 2)
        wall->geometry->flags &= ~GroupDisabled;
    else
        wall->geometry->flags |= GroupDisabled;
}

void updateStage4Switch(void *task)
{
    StageMechanism *light = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        light->phase = 0;
        light->update = releaseStageMechanism;
        light->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (loadedAreas[stage4SwitchAreas[light->slot].slot] != stage4SwitchAreas[light->slot].area)
        return;
    switch (light->phase) {
    case 0:
        if (light->source) {
            if (light->contactType) {
                unregisterSecondaryBody(light);
                light->geometry->flags |= GroupDisabled;
                playActorSound(35, light);
                ++light->phase;
                stage4Groups[light->slot].mask = 1 << light->slot;
                activeEnemyVolumes |= (1 << light->slot) | (0x10000 << light->slot);
                lightVolumes[light->slot].mask |= 0x80000000;
                startFade(15, FromHalfBlack);
            }
            light->source = 0;
        }
        break;
    case 1:
        // The low bit is a pulse. The upper half stays latched.
        activeEnemyVolumes &= ~(1 << light->slot);
    }
}

void updateStage4Breakable(void *task)
{
    StageMechanism *wall = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        wall->phase = 0;
        wall->update = releaseStageMechanism;
        wall->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (!(activeAreaMask & 0x1000))
        return;
    switch (wall->phase) {
    case 0:
        if (wall->source) {
            if (stageLayout == 1 && wall->contactType && (wall->source->damageFlags & 0xf0000) == 0xb0000) {
                wall->geometry->flags |= GroupDisabled;
                startFade((gameFlags & Timing50Hz) ? 50 : 60, FromWhite);
                ++wall->phase;
            }
            wall->source = 0;
        }
        advanceModelAnimation(&wall->model);
        updateModelBounds(&wall->model);
        drawModel(&wall->model, 2);
    }
}

// Folded together with the other empty prop initializers.
int prepareStage4Wall(CollisionGroup *) { return 0; }

// Both hit cylinders start at max.y and leave ten units clear at the top.
#define REGISTER_WALL() \
    span.x = geometry->max.x - geometry->min.x; \
    span.y = geometry->max.y - geometry->min.y; \
    span.z = geometry->max.z - geometry->min.z; \
    span.w = 1; \
    scaleXYZ(&body, &span, 0.5f); \
    r = body.x; \
    body.x += geometry->min.x; \
    body.y = geometry->max.y; \
    body.z += geometry->min.z; \
    initBody(mechanism, &body, &angles, r, -(span.y - 10.0f), 20000); \
    registerSecondaryBody(mechanism)

int handleProp4(CollisionGroup *geometry, unsigned char variant)
{
    // Retail passes scratch rotation to initBody. Neither cylinder uses it.
    Vec4 angles, body, span;
    float r;
    StageMechanism *mechanism;
    switch (variant) {
    case 0:
        if (!stageLayout)
            prepareStage4Wall(geometry);
        else
            geometry->flags |= GroupDisabled;
        break;
    case 4:
        mechanism = (StageMechanism *)createTask(updateStage4Wall, 7000, sizeof(StageMechanism), "EvWall");
        mechanism->geometry = geometry;
        mechanism->group = 16;
        break;
    case 5:
        mechanism = (StageMechanism *)createTask(updateStage4Switch, 7000, sizeof(StageMechanism), "DkLt");
        mechanism->geometry = geometry;
        mechanism->phase = 0;
        mechanism->slot = geometry->type;
        initLegacyItem(&mechanism->model, (int *)(stageObjectData + stage4Switches[geometry->type].offset),
                       0, 323, 1);
        copyVector(&mechanism->model.position, &stage4Switches[geometry->type].position);
        mechanism->alternate = updateStage4Switch;
        mechanism->group = 16;
        REGISTER_WALL();
        return 1;
    case 6:
        if (stageLayout == 2)
            geometry->flags |= GroupDisabled;
        else {
            mechanism = (StageMechanism *)createTask(updateStage4Breakable, 7000, sizeof(StageMechanism), "BWALL");
            mechanism->geometry = geometry;
            mechanism->phase = 0;
            mechanism->slot = geometry->type;
            initLegacyItem(&mechanism->model, (int *)(stageObjectData + stage4Wall[0].offset), 0, 324, 1);
            copyVector(&mechanism->model.position, &stage4Wall[0].position);
            mechanism->alternate = updateStage4Breakable;
            mechanism->group = 16;
            REGISTER_WALL();
        }
        return 1;
    default:
        return 0;
    }
    return 1;
}

#undef REGISTER_WALL
