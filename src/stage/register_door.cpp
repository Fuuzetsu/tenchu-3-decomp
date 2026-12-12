#include "doors.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"

DoorManager *doorManager;

void createDoors()
{
    DoorManager *manager = (DoorManager *)createTask(updateDoors, 7000, sizeof(DoorManager), "Door");
    if (manager) {
        manager->phase = 0;
        manager->count = 0;
        doorManager = manager;
        manager->alternate = drawDoors;
        manager->group = 17;
        keyDoors = manager;
        if (gameFlags & Timing50Hz) {
            manager->blockDelay = 25.0f;
            manager->closeDelay = 25.0f;
        } else {
            manager->blockDelay = 30.0f;
            manager->closeDelay = 30.0f;
        }
        switch (currentStage) {
        case 18: manager->definitions = doors16; break;
        case 16: manager->definitions = doors16; break;
        case 0:  manager->definitions = doors0; break;
        case 2:  manager->definitions = doors2; break;
        case 3:  manager->definitions = doors3; break;
        case 17: manager->definitions = doors17; break;
        case 29: manager->definitions = doors29; break;
        case 30: manager->definitions = doors30; break;
        default: manager->definitions = 0;
        }
    }
}

#define ENTRY manager->doors[manager->count]
#define PLACEMENT table[geometry->index]

void registerDoor(CollisionGroup *geometry)
{
    DoorManager *manager;
    DoorDefinition *table;
    int file = 0;
    int right = 0;
    DoorLock *doorLock;
    manager = doorManager;
    switch (currentStage) {
    case 16:
    case 28:
        table = doors16;
        file = doorFiles16[geometry->index];
        break;
    case 0:
        table = doors0;
        file = doorFiles0[geometry->index];
        break;
    case 2:
        table = doors2;
        file = doorFiles2[geometry->index];
        break;
    case 3:
        table = doors3;
        file = doorFiles3[geometry->index];
        right = secondFiles3[geometry->index];
        break;
    case 17:
        table = doors17;
        file = doorFiles17[geometry->index];
        right = secondFiles17[geometry->index];
        break;
    case 29:
        table = doors29;
        file = doorFiles29[geometry->index];
        right = secondFiles29[geometry->index];
        break;
    case 30:
        table = doors30;
        file = doorFiles30[geometry->index];
        right = secondFiles30[geometry->index];
        break;
    default:
        table = 0;
    }
    if (!table)
        return;
    if (manager->count >= 48)
        return;
    ENTRY.geometry = geometry;
    ENTRY.unknown00 = 0;
    ENTRY.open = 0;
    ENTRY.previousOpen = 0;
    ENTRY.slideX = 0.0f;
    ENTRY.slideZ = 0.0f;
    ENTRY.type = geometry->type;
    ENTRY.definition = geometry->variant;
    if (PLACEMENT.layouts & (1 << stageLayout)) {
        ENTRY.locked = PLACEMENT.locked;
        ENTRY.resettable = 1;
    } else {
        ENTRY.locked = 0;
        ENTRY.resettable = 0;
    }
    ENTRY.blockDelay = 0;
    ENTRY.closeDelay = 0;
    initLegacyItem(&ENTRY.first, (const int *)(stageObjectData + PLACEMENT.offset), 0, file, 1);
    ENTRY.first.position.x = PLACEMENT.x;
    ENTRY.first.position.y = PLACEMENT.y;
    ENTRY.first.position.z = PLACEMENT.z;
    ENTRY.first.position.w = 1.0f;
    ENTRY.first.rotation.y = PLACEMENT.yaw;
    if (ENTRY.type < 6) {
        initLegacyItem(&ENTRY.second, (const int *)(stageObjectData + PLACEMENT.secondOffset), 0, right, 1);
        ENTRY.second.position.x = PLACEMENT.secondX;
        ENTRY.second.position.y = PLACEMENT.y;
        ENTRY.second.position.z = PLACEMENT.secondZ;
        ENTRY.second.position.w = 1.0f;
        ENTRY.second.rotation.y = PLACEMENT.yaw;
    }
    if (ENTRY.locked) {
        doorLock = (DoorLock *)createTask(updateDoorLock, 7000, sizeof(DoorLock), "Klock");
        doorLock->door = &ENTRY;
        if (currentStage == 3)
            initStage3Lock(doorLock);
        else if (currentStage == 2)
            initStage2Lock(doorLock);
        if (gameFlags & Timing50Hz)
            doorLock->delay = 75;
        else
            doorLock->delay = 90;
        doorLock->phase = 0;
        doorLock->played = 0.0f;
        doorLock->alternate = updateDoorLock;
        doorLock->group = 17;
    }
    ++manager->count;
}
