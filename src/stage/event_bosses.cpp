#include "blood_effects.h"
#include "body_list.h"
#include "doors.h"
#include "enemy.h"
#include "linkage.h"
#include "model_draw.h"
#include "screen.h"
#include "stage_items.h"
#include "stage_scenery.h"
#include "stage_transition.h"

extern DoorZone doorZones2[13];

DATA_SECTION Vec4 bs05Start = {1525, -1500, -8930, -1.366243f};
DATA_SECTION StageBox bs10Room = {3100, 3450, 0, -610, -3450, -3880};
DATA_SECTION Vec4 bs10Start = {3277, -110, -3554, 3.128275f};
DATA_SECTION Vec4 bs10Fallen = {3263, -125, -3529, 1};
DATA_SECTION Vec4 bs10Pickup = {3314, -110, -3206, 1};

void updateStage0Boss(void *task)
{
    Actor *boss = (Actor *)task;
    if (stageSignals & EndStage) {
        boss->phase = 0;
        boss->update = releaseSceneryActor;
        boss->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (stageEventIndex == 2 && !boss->releasePhase) {
        unregisterActor(boss);
        ++boss->releasePhase;
    }
    if (stageEventIndex != 1)
        return;
    if (missionFlags & 1)
        return;
    if (loadedAreas[0] & 0x7f)
        return;
    switch (boss->phase) {
    case 0:
        if (stageEventIndex == 1 && !boss->phase) {
            initBody(boss, &boss->lighting.position, &boss->lighting.rotation, actorTypes[30]->radius,
                     actorTypes[30]->height, actorTypes[30]->category);
            boss->bodyType = 2;
            boss->shape = 0;
            registerActor(boss);
            ++boss->phase;
        }
        break;
    }
    if (!boss->phaseFrame) {
        if (boss->source) {
            if (boss->contactType) {
                boss->lighting.renderFlags |= 0x400;
                stageEventFlags |= 0x2000;
                unregisterActor(boss);
                ++boss->phaseFrame;
                ++boss->releasePhase;
            }
            boss->source = 0;
        }
        boss->targetDistance = distanceXZ(&boss->lighting.position, &mission->player->position);
        if (nearestEnemyDistance[0] > boss->targetDistance)
            nearestEnemyDistance[0] = boss->targetDistance;
    }
    if (!(gameFlags & GamePaused))
        advanceModelAnimation(&boss->lighting);
    drawActorModel(&boss->lighting, 2);
}

void createStage0Boss()
{
    Actor *boss = (Actor *)createTask(updateStage0Boss, 9400, sizeof(Actor), "BS05");
    if (boss) {
        loadActorModel(&boss->lighting, 20, 0);
        initModelAnimation(&boss->lighting, 20, 10);
        copyVector(&boss->lighting.position, &bs05Start);
        boss->lighting.position.w = 1;
        boss->lighting.rotation.y = bs05Start.w;
        boss->lighting.renderFlags |= 0x1000;
        boss->alternate = updateStage0Boss;
        boss->group = 16;
        boss->phase = 0;
        boss->phaseFrame = 0;
        boss->releasePhase = 0;
        boss->type = actorTypes[30];
    }
}

void updateStage2Boss(void *task)
{
    Actor *current = (Actor *)task;
    Vec4 location, dir;
    if (stageSignals & EndStage) {
        current->phase = 0;
        current->update = releaseSceneryActor;
        current->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    if (stageEventIndex > 2 || !stageEventIndex)
        return;
    if (stageEventIndex == 2) {
        if (!current->phaseFrame) {
            ++current->phaseFrame;
            copyVector(&current->lighting.position, &bs10Fallen);
            current->lighting.rotation.y = 0;
            initModelAnimation(&current->lighting, 84, 54);
            location.x = bs10Fallen.x;
            // Only the height uses the standing placement.
            location.y = bs10Start.y - 5;
            location.z = bs10Fallen.z;
            location.w = 1;
            dir.x = 0;
            dir.y = -1;
            dir.z = 0;
            dir.w = 0;
            addBloodMark(&location, &dir, 0, 3);
            spawnStagePickup(&bs10Pickup, ItemCodeBase + ItemId::DoorKey);
            if (!current->releasePhase) {
                unregisterActor(current);
                ++current->releasePhase;
            }
        }
    } else if (!current->releasePhase) {
        if (current->source) {
            // testPlayerBox returns its second argument when the player is inside.
            if (!testPlayerBox(&bs10Room, 0) || insideDoorZone(&mission->player->position, doorZones2)) {
                current->lighting.renderFlags |= 0x400;
                initModelAnimation(&current->lighting, 84, 57);
                stageEventFlags |= 0x400;
                unregisterActor(current);
                ++current->releasePhase;
            }
            current->source = 0;
        }
        current->targetDistance = distanceXZ(&current->lighting.position, &mission->player->position);
        if (nearestEnemyDistance[0] > current->targetDistance)
            nearestEnemyDistance[0] = current->targetDistance;
    }
    if (!areaIsActive(&current->lighting.position, 0))
        return;
    if (!(gameFlags & GamePaused))
        advanceModelAnimation(&current->lighting);
    drawActorModel(&current->lighting, 2);
}

void createStage2Boss()
{
    Actor *boss = (Actor *)createTask(updateStage2Boss, 9400, sizeof(Actor), "BS10");
    if (boss) {
        loadActorModel(&boss->lighting, 25, 0);
        initModelAnimation(&boss->lighting, 89, 2);
        copyVector(&boss->lighting.position, &bs10Start);
        boss->lighting.position.w = 1;
        boss->lighting.rotation.y = bs10Start.w;
        boss->phase = 0;
        boss->phaseFrame = 0;
        boss->releasePhase = 0;
        boss->alternate = updateStage2Boss;
        boss->group = 16;
        boss->type = actorTypes[36];
        initBody(boss, &boss->lighting.position, &boss->lighting.rotation,
                 actorTypes[36]->radius, actorTypes[36]->height, actorTypes[36]->category);
        boss->bodyType = 2;
        boss->shape = 0;
        registerActor(boss);
    }
}
