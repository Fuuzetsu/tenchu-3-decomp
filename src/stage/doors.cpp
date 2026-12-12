#include "audio.h"
#include "doors.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"

DATA_SECTION int (*drawStageModel)(ModelLighting *model, int mode) = 0;
extern unsigned short stageEventFlags;

#define DOOR manager->doors[manager->index]
#define SETTINGS manager->definitions[DOOR.definition]
#define FOR_EACH_DOOR for (manager->index = 0; manager->index < manager->count; ++manager->index)
#define DRAW_PANEL(panel)                  \
    advanceModelAnimation(&(panel));       \
    updateModelBounds(&(panel));           \
    drawStageModel(&(panel), 0)

void resetDoors(DoorManager *manager)
{
    FOR_EACH_DOOR {
        DOOR.open = 0;
        if (SETTINGS.flags & 2) {
            DOOR.geometry->flags &= ~GroupDisabled;
            DOOR.first.position.x = SETTINGS.x;
            DOOR.first.position.z = SETTINGS.z;
            DRAW_PANEL(DOOR.first);
            if (DOOR.type < 6) {
                DOOR.second.position.x = SETTINGS.secondX;
                DOOR.second.position.z = SETTINGS.secondZ;
                DRAW_PANEL(DOOR.second);
            }
        }
    }
}

void animateDoor(Door *door)
{
    DRAW_PANEL(door->first);
    if (door->type < 6) {
        DRAW_PANEL(door->second);
    }
}

void processDoors(DoorManager *manager)
{
    Vec4 position;
    FOR_EACH_DOOR {
        if (missionFlags & 2) {
            DOOR.first.position.x = SETTINGS.x;
            DOOR.first.position.z = SETTINGS.z;
            DOOR.open = 0;
            if (SETTINGS.flags & 1) {
                DOOR.geometry->flags &= ~GroupDisabled;
                if (areaIsActive(&DOOR.first.position, 0)) {
                    DRAW_PANEL(DOOR.first);
                    if (DOOR.type < 6) {
                        DOOR.second.position.x = SETTINGS.secondX;
                        DOOR.second.position.z = SETTINGS.secondZ;
                        DRAW_PANEL(DOOR.second);
                    }
                }
            } else {
                DOOR.geometry->flags |= GroupDisabled;
                DOOR.open = 0;
            }
            continue;
        }
        if (DOOR.locked || (SETTINGS.flags & 4)) {
            animateDoor(&DOOR);
            continue;
        }
        if ((SETTINGS.layouts & 0x10) && (SETTINGS.layouts & ~0x10) &&
            (SETTINGS.layouts & (1 << stageLayout)) && !(stageEventFlags & SETTINGS.requiredFlags)) {
            animateDoor(&DOOR);
            continue;
        }
        if (DOOR.type >= 2 && DOOR.type <= 5)
            slideStackedDoor(manager);
        else
            slideDoor(manager);
        if (SETTINGS.sound && DOOR.open != DOOR.previousOpen) {
            position.x = DOOR.geometry->origin.x;
            position.y = DOOR.geometry->origin.y;
            position.z = DOOR.geometry->origin.z;
            position.w = 1.0f;
            playPositionSound(SETTINGS.sound, &position);
            DOOR.previousOpen = DOOR.open;
        }
    }
}

void drawDoors(void *task)
{
    DoorManager *manager = (DoorManager *)task;
    if (missionFlags & 1)
        return;
    FOR_EACH_DOOR {
        if (!areaIsActive(&DOOR.first.position, 0))
            continue;
        drawStageModel(&DOOR.first, 0);
        if (DOOR.type < 6)
            drawStageModel(&DOOR.second, 0);
    }
}

void releaseDoors(void *task)
{
    DoorManager *manager = (DoorManager *)task;
    switch (manager->phase) {
    case 0:
        FOR_EACH_DOOR {
            releaseLegacyModel(&DOOR.first);
            if (DOOR.type < 6)
                releaseLegacyModel(&DOOR.second);
        }
        ++manager->phase;
        break;
    default:
        destroyTask(manager);
    }
}

void updateDoors(void *task)
{
    DoorManager *manager = (DoorManager *)task;
    switch (manager->phase) {
    case 0:
        if (!stageActive)
            return;
        ++manager->phase;
        // Fall through on the first active frame.
    default:
        if (stageSignals & 1) {
            manager->phase = 0;
            manager->update = releaseDoors;
            manager->alternate = 0;
            return;
        }
        if (missionFlags & 1)
            resetDoors(manager);
        else
            processDoors(manager);
    }
}
