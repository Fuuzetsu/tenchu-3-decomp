#include "game_state.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_scenery.h"

void releaseEventDoor(void *task)
{
    EventDoor *door = (EventDoor *)task;
    switch (door->phase) {
    case 0:
        releaseLegacyModel(&door->front);
        releaseLegacyModel(&door->back);
        ++door->phase;
        break;
    default:
        destroyTask(door);
    }
}

void updateEventDoor(void *task)
{
    EventDoor *door = (EventDoor *)task;
    if (stageSignals & EndStage) {
        door->update = releaseEventDoor;
        door->alternate = 0;
        door->phase = 0;
        return;
    }
    switch (door->phase) {
    case 0:
        initLegacyItem(&door->front, (const int *)(stageObjectData + 0x5bd80), 0, 312, 1);
        door->front.position.x = 14841.0f;
        door->front.position.y = -621.0f;
        door->front.position.z = -2448.0f;
        initLegacyItem(&door->back, (const int *)(stageObjectData + 0x55e90), 0, 311, 1);
        door->back.position.x = 14841.0f;
        door->back.position.y = -621.0f;
        door->back.position.z = -2549.0f;
        ++door->phase;
        break;
    case 1:
        if (!stageActive)
            return;
        if ((missionFlags & 1) && stageEventIndex)
            return;
        advanceModelAnimation(&door->front);
        updateModelBounds(&door->front);
        drawModel(&door->front, 2);
        advanceModelAnimation(&door->back);
        updateModelBounds(&door->back);
        drawModel(&door->back, 2);
    }
}
