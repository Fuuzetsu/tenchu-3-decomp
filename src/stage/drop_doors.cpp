#include "audio.h"
#include "body_list.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"
#include "stage_scenery.h"
#include "stage_transition.h"

DATA_SECTION int dropDoorFiles[] = {231, 232};
DATA_SECTION DoorTravel dropDoors[] = {
    {{3650.339f, -259.5515f, -2896.148f, 1}, {3650.339f, -545.5515f, -2896.148f, 1},
        0, 0, 275296, 45},
    {{1603.969f, -255.4417f, -1261.054f, 1}, {1603.969f, -543.4417f, -1261.054f, 1},
        0, 0, 281888, 46}
};
DATA_SECTION GatePosition stage29DoorPositions[] = {
    {1478, -1530, -5676}, {1478, -1530, -5812}
};

void updateDropDoor(void *task)
{
    StageMechanism *door = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        door->phase = 0;
        door->update = releaseStageMechanism;
        door->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    switch (door->phase) {
    case 0:
        if (!areaIsActive(&door->model.position, 0))
            return;
        if (currentArea != door->area)
            break;
        if (actorBusy(playerActors[0]))
            break;
        if (actorFacing(playerActors[0]) != door->facing)
            break;
        if (!beginAreaTransition((gameFlags & Timing50Hz) ? 25 : 30, door->index, 0))
            break;
        door->geometry->flags |= GroupDisabled;
        playPositionSound(0xbfb, &door->model.position);
        door->speed = 0;
        ++door->phase;
        break;
    case 1:
        door->model.position.y -= 2.0f + door->speed;
        if (door->model.position.y <= door->travel->open.y) {
            door->model.position.y = door->travel->open.y;
            ++door->phase;
        } else
            door->speed += 1.5f;
        break;
    case 2:
        if (currentArea == door->area)
            break;
        door->geometry->flags &= ~GroupDisabled;
        door->model.position.y = door->travel->closed.y;
        door->phase = 0;
    }
    advanceModelAnimation(&door->model);
    updateModelBounds(&door->model);
    drawModel(&door->model, 2);
}

void drawDropDoor(void *task)
{
    StageMechanism *door = (StageMechanism *)task;
    if (!stageActive)
        return;
    if (!areaIsActive(&door->model.position, 0))
        return;
    advanceModelAnimation(&door->model);
    updateModelBounds(&door->model);
    drawModel(&door->model, 2);
}

int handleProp2(CollisionGroup *geometry, unsigned char variant)
{
    StageMechanism *current;
    switch (variant) {
    case 0:
    case 1:
        current = (StageMechanism *)createTask(updateDropDoor, 7000, sizeof(StageMechanism), "EvDr");
        current->alternate = drawDropDoor;
        current->group = 16;
        current->travel = &dropDoors[variant];
        current->geometry = geometry;
        current->area = current->travel->area;
        current->facing = 3;
        current->phase = 0;
        current->index = variant + 1;
        initLegacyItem(&current->model, (int *)(stageObjectData + current->travel->offset), 0, dropDoorFiles[variant], 1);
        copyVector(&current->model.position, &current->travel->closed);
        break;
    default:
        geometry->flags |= GroupDisabled;
    }
    return 1;
}

void updateStage29Door(void *task)
{
    StageMechanism *door = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        door->phase = 0;
        door->update = releaseStageMechanism;
        door->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    switch (door->phase) {
    case 0:
        advanceModelAnimation(&door->model);
        updateModelBounds(&door->model);
        drawModel(&door->model, 2);
        if ((!stageLayout && currentArea == 47) ||
            (stageLayout == 1 && currentArea == 47) ||
            (stageLayout == 2 && (missionFlags & 1)))
            ++door->phase;
        break;
    case 1:
        unregisterSecondaryBody(door);
        door->geometry->flags |= GroupDisabled;
        ++door->phase;
    }
}

void createStage29Prop(CollisionGroup *geometry)
{
    StageMechanism *left, *right;
    left = (StageMechanism *)createTask(updateStage29Door, 7000, sizeof(StageMechanism), "MDOOR");
    if (left) {
        left->phase = 0;
        left->index = 0;
        left->timer = 0;
        left->slot = geometry->index;
        initLegacyItem(&left->model, 0, 0, 466, 1);
        left->model.position.x = FLOAT_COMPONENT(stage29DoorPositions[0].x);
        left->model.position.y = FLOAT_COMPONENT(stage29DoorPositions[0].y);
        left->model.position.z = FLOAT_COMPONENT(stage29DoorPositions[0].z);
        left->model.rotation.y = 0;
        left->geometry = geometry;
        left->alternate = updateStage29Door;
        left->group = 16;
    }
    right = (StageMechanism *)createTask(updateStage29Door, 7000, sizeof(StageMechanism), "MDOOR");
    if (right) {
        right->phase = 0;
        right->index = 0;
        right->timer = 0;
        right->slot = geometry->index;
        initLegacyItem(&right->model, 0, 0, 466, 1);
        right->model.position.x = FLOAT_COMPONENT(stage29DoorPositions[1].x);
        right->model.position.y = FLOAT_COMPONENT(stage29DoorPositions[1].y);
        right->model.position.z = FLOAT_COMPONENT(stage29DoorPositions[1].z);
        right->model.rotation.y = 0;
        right->geometry = geometry;
        right->alternate = updateStage29Door;
        right->group = 16;
    }
}
