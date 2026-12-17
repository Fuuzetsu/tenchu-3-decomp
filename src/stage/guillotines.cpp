#include "audio.h"
#include "body_list.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_scenery.h"

// XYZ is the raised position. The fourth component is the lower stop.
DATA_SECTION Vec4 bladeLimits[] = {
    {2600, -5645.5f, -1665, -4725},
    {2800, -5645.5f, -1935, -4725}
};

void drawGuillotine(void *task)
{
    StageMechanism *blade = (StageMechanism *)task;
    if (mission->player->position.y < -5500.0f)
        return;
    if (!areaIsActive(&blade->model.position, 0))
        return;
    advanceModelAnimation(&blade->model);
    updateModelBounds(&blade->model);
    drawModel(&blade->model, 2);
}

void updateGuillotine(void *task)
{
    StageMechanism *blade = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        unregisterActor(blade);
        blade->phase = 0;
        blade->update = releaseStageMechanism;
        blade->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (stageLayout == 1 && stageEventIndex < 2)
        return;
    switch (blade->phase) {
    case 0:
        if (blade->timer)
            --blade->timer;
        else {
            playPositionSound(0xcb8, &blade->model.position);
            blade->speed = 0;
            ++blade->phase;
        }
        break;
    case 1:
        blade->model.position.y += 3.0f + blade->speed;
        blade->speed += 1.5f;
        if (blade->model.position.y >= bladeLimits[blade->slot].w) {
            blade->timer = 60;
            blade->model.position.y = bladeLimits[blade->slot].w;
            ++blade->phase;
        }
        break;
    case 2:
        if (blade->timer)
            --blade->timer;
        else {
            assignActorSerial(blade);
            ++blade->phase;
        }
        break;
    case 3:
        blade->model.position.y -= 4.0f;
        if (blade->model.position.y <= bladeLimits[blade->slot].y) {
            blade->model.position.y = bladeLimits[blade->slot].y;
            blade->timer = 120;
            blade->phase = 0;
        }
    }

    // The cycle keeps running off this floor, but the hit segment stays put.
    if (playerActors[0]->areaLayer != 6)
        return;
    blade->segmentStart.x = blade->model.position.x - 200.0f;
    blade->segmentStart.y = blade->model.position.y + 300.0f;
    blade->segmentStart.z = blade->model.position.z + 20.0f;
    blade->segmentEnd.x = blade->model.position.x + 200.0f;
    blade->segmentEnd.y = blade->model.position.y + 100.0f;
    blade->segmentEnd.z = blade->model.position.z + 20.0f;
    if ((1 << stage7CurrentArea) & 0x50400) {
        advanceModelAnimation(&blade->model);
        updateModelBounds(&blade->model);
        drawModel(&blade->model, 0x802);
    }
    copyVector(&blade->position, &blade->model.position);
}

void createStage7Traps()
{
    StageMechanism *current;
    int i;
    for (i = 0; i < 2; ++i) {
        current = (StageMechanism *)createTask(updateGuillotine, 7000, sizeof(StageMechanism), "GIRO");
        if (current) {
            current->phase = 0;
            current->index = 0;
            current->timer = i * 120;
            current->slot = i;
            initLegacyItem(&current->model, (int *)(stageObjectData + 0xa150), 0, 418, 1);
            current->model.position.x = bladeLimits[current->slot].x;
            current->model.position.y = bladeLimits[current->slot].y;
            current->model.position.z = bladeLimits[current->slot].z;
            current->alternate = drawGuillotine;
            current->group = 16;
            initBody(current, &current->model.position, &current->model.rotation, 78.0f, -100.0f, 13003);
            current->damageFlags = 2;
            current->collisionFlags = 0;
            current->shape = 3;
            registerActor(current);
            current->segmentRadius = 200.0f;
            current->damage = 10.0f;
            assignActorSerial(current);
        }
    }
}

#define CHECK_GATE() \
    StageMechanism *gate = (StageMechanism *)task; \
    if (stageSignals & EndStage) { \
        gate->phase = 0; \
        gate->update = releaseStageMechanism; \
        gate->alternate = 0; \
        return; \
    } \
    if (!stageActive) \
        return

#define DRAW_GATE() \
    if (!areaIsActive(&gate->model.position, 0)) \
        return; \
    advanceModelAnimation(&gate->model); \
    updateModelBounds(&gate->model); \
    drawModel(&gate->model, 2)

void updateStage7Gate(void *task)
{
    CHECK_GATE();
    if (missionFlags & 2)
        gate->geometry->flags &= ~GroupDisabled;
    else if (!gate->slot)
        gate->geometry->flags &= ~GroupDisabled;
    else if ((gate->slot && stageEventIndex == 1 && !(missionFlags & 1)) || (missionFlags & 2))
        gate->geometry->flags &= ~GroupDisabled;
    else {
        gate->geometry->flags |= GroupDisabled;
        return;
    }
    DRAW_GATE();
}

void updateAyameGate(void *task)
{
    CHECK_GATE();
    if ((gate->slot && stageEventIndex == 1) || (missionFlags & 2))
        gate->geometry->flags &= ~GroupDisabled;
    else if ((!gate->slot && stageEventIndex == 3) || (missionFlags & 2))
        gate->geometry->flags &= ~GroupDisabled;
    else {
        gate->geometry->flags |= GroupDisabled;
        return;
    }
    DRAW_GATE();
}

#undef CHECK_GATE
#undef DRAW_GATE

void createStage7Gate(CollisionGroup *geometry)
{
    StageMechanism *current;
    if (stageLayout == 1) {
        current = (StageMechanism *)createTask(updateAyameGate, 7000, sizeof(StageMechanism), "MON");
        current->alternate = updateAyameGate;
        current->group = 16;
    } else {
        current = (StageMechanism *)createTask(updateStage7Gate, 7000, sizeof(StageMechanism), "MON");
        current->alternate = updateStage7Gate;
        current->group = 16;
    }
    current->phase = 0;
    current->index = 0;
    current->timer = 0;
    if (geometry->index == 26) {
        initLegacyItem(&current->model, (int *)(stageObjectData + 0x299d0), 0, 422, 1);
        current->model.position.x = 3025;
        current->model.position.y = -950;
        current->model.position.z = -4510;
        current->slot = 0;
    } else {
        initLegacyItem(&current->model, (int *)(stageObjectData + 0x28e30), 0, 423, 1);
        current->model.position.x = 2140;
        current->model.position.y = -6980;
        current->model.position.z = -900;
        current->slot = 1;
    }
    current->geometry = geometry;
}
