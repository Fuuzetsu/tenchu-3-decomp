#include "area_loading.h"
#include "block_pool.h"
#include "linkage.h"
#include "mission_event.h"
#include "resource.h"
#include "stage.h"
#include "stage_props.h"

extern "C" int sprintf(char *out, const char *format, ...);

DATA_SECTION char scenePath[48] = {};
DATA_SECTION char captionPath[64] = {};
DATA_SECTION unsigned sceneBytes = 0;
DATA_SECTION signed char stageEventCount = 0;
DATA_SECTION unsigned char sceneFlags = 0;
DATA_SECTION StageCaptions *eventCaptionBlock = 0;
DATA_SECTION unsigned captionCount = 0;

#define TRIGGERS(rikimaru, ayame, tesshu) \
    if (stageLayout == 0) manager->trigger = rikimaru; \
    else if (stageLayout == 1) manager->trigger = ayame; \
    else manager->trigger = tesshu
#define PLAYER_TRIGGERS(stage) TRIGGERS(rikimaruEvent##stage, ayameEvent##stage, tesshuEvent##stage)
#define SCENE_SIZE(i) currentEvents->files[i]->bytes[eventVoice]
#define CAPTIONS eventCaptionBlock->layout[stageLayout]

void loadEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    int row;
    eventState = 1;
    if (stageSignals & EndStage)
        manager->cancel = 1;
    switch (manager->phase) {
    case 0:
        prepareResource(0);
        eventReady = 0;
        eventCut = 0;
        sprintf(scenePath, "%sC%02d\\PL%02d\\D%d\\C%d%s.K2V;1", "\\CSBIN\\", eventVoice,
                stageLayout, currentEvents->directory, eventVoice, currentEvents->files[stageEventIndex]->name);
        sceneBytes = SCENE_SIZE(stageEventIndex);
        if (!manager->loads) {
            // All events reuse one buffer sized for the longest scene.
            for (manager->index = 0; manager->index < currentEvents->count; ++manager->index) {
                if (eventCapacity < SCENE_SIZE(manager->index))
                    eventCapacity = SCENE_SIZE(manager->index);
            }
            resourcePool.allocate((void **)&eventScene, eventCapacity);
            switch (currentStage) {
            case 0: PLAYER_TRIGGERS(0); break;
            case 1: TRIGGERS(rikimaruEvent1, ayameEvent1, 0); break;
            case 2: PLAYER_TRIGGERS(2); break;
            case 3: PLAYER_TRIGGERS(3); break;
            case 4: PLAYER_TRIGGERS(4); break;
            case 5: PLAYER_TRIGGERS(5); break;
            case 6: PLAYER_TRIGGERS(6); break;
            case 7: TRIGGERS(rikimaruEvent7, ayameEvent7, 0); break;
            case 8: TRIGGERS(stage8Event, stage8Event, 0); break;
            case 9: TRIGGERS(rikimaruEvent9, ayameEvent9, 0); break;
            case 16:
                if (!stageLayout)
                    manager->trigger = rikimaruEvent16;
                else
                    manager->trigger = 0;
                break;
            case 17:
                if (!stageLayout)
                    manager->trigger = rikimaruEvent17;
                else
                    manager->trigger = 0;
                break;
            case 26:
                if (!stageLayout)
                    manager->trigger = rikimaruEvent26;
                else
                    manager->trigger = ayameEvent26;
                break;
            case 29: PLAYER_TRIGGERS(29); break;
            case 30: TRIGGERS(rikimaruEvent30, alternateEvent30, alternateEvent30); break;
            default:
                manager->trigger = 0;
            }
            stageEventCount = (signed char)currentEvents->count;
        }
        eventCapacity = SCENE_SIZE(stageEventIndex);
        ++manager->phase;
        break;
    case 1:
        if (areaLoadActive == 1)
            break;
        ++manager->phase;
    case 2:
        if (manager->loads) {
            ++manager->loads;
            manager->phase = 5;
            break;
        }
        ++manager->loads;
        switch (currentStage) {
        case 8: case 9:
            if (!eventRoute[stageLayout]) {
                if (currentStage == 8)
                    row = 9;
                else
                    row = 11;
            } else {
                if (currentStage == 8)
                    row = 8;
                else
                    row = 10;
            }
            break;
        default:
            if (currentStage == 17)
                row = 12;
            else if (currentStage == 26)
                row = 13;
            else if (currentStage == 16)
                row = 14;
            else if (currentStage == 28)
                row = 14;
            else if (currentStage == 29)
                row = 15;
            else if (currentStage == 30)
                row = 16;
            else
                row = currentStage;
        }
        eventCaptionBlock = &captionTables[eventText][row];
        if (!CAPTIONS.bytes) {
            manager->phase = 5;
            break;
        }
        sprintf(captionPath, "%sT%dP%dTD.TCD;1", "\\CSBIN\\", eventText, stageLayout);
        eventReady = 0;
        ++manager->phase;
        break;
    case 3:
        if (allocateResource(captionPath, (void **)&eventCaptions, CAPTIONS.offset, CAPTIONS.bytes,
                             &eventReady, 0) <= 0)
            return;
        ++manager->phase;
        break;
    case 4:
        if (!eventReady)
            return;
        captionCount = ((unsigned *)eventCaptions)[1];
        eventReady = 0;
        ++manager->phase;
    case 5:
        if (readResourceFile(scenePath, eventScene, sceneBytes, &eventReady) <= 0)
            return;
        ++manager->phase;
        break;
    case 6:
        if (!eventReady)
            return;
        sceneFlags = eventScene[0x1c];
        if (eventFlags & 2)
            gameFlags &= ~0x1800000;
        ++manager->phase;
    default:
        // A cancellation still waits for both reads to finish.
        if (manager->cancel) {
            if (eventCaptions)
                resourcePool.release((void **)&eventCaptions);
            eventCaptions = 0;
            resourcePool.release((void **)&eventScene);
            eventScene = 0;
            destroyTask((Task *)task);
        } else {
            manager->update = checkEvent;
        }
        ++manager->phase;
    }
    updateEventMusic();
}
