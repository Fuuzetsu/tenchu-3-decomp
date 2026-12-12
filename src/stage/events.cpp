#include "clear_event.h"
#include "fade.h"
#include "linkage.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "stage_props.h"

DATA_SECTION StageEvents *currentEvents = 0;
DATA_SECTION unsigned short previousEventMode = 0;

void startEvents()
{
    EventManager *manager;
    initEventMusic();
    switch (stageLayout) {
    case 0:
        if (!rikimaruEvents[currentStage].count)
            return;
        break;
    case 1:
        if (!ayameEvents[currentStage].count)
            return;
        break;
    case 2:
        if (!tesshuEvents[currentStage].count)
            return;
    }
    manager = (EventManager *)createTask(loadEvent, 60, sizeof(EventManager), "EMng");
    if (manager) {
        manager->phase = 0;
        manager->loads = 0;
        manager->cancel = 0;
        switch (stageLayout) {
        case 0:
            switch (currentStage) {
            case 8:
                if (eventRoute[0] == 1)
                    currentEvents = &rikimaruStage8A;
                else
                    currentEvents = &rikimaruStage8B;
                break;
            case 9:
                if (eventRoute[0] == 1)
                    currentEvents = &rikimaruStage9A;
                else
                    currentEvents = &rikimaruStage9B;
                break;
            default:
                currentEvents = &rikimaruEvents[currentStage];
            }
            break;
        case 1:
            switch (currentStage) {
            case 8:
                if (eventRoute[1] == 1)
                    currentEvents = &ayameStage8A;
                else
                    currentEvents = &ayameStage8B;
                break;
            case 9:
                if (eventRoute[1] == 1)
                    currentEvents = &ayameStage9A;
                else
                    currentEvents = &ayameStage9B;
                break;
            default:
                currentEvents = &ayameEvents[currentStage];
            }
            break;
        default:
            currentEvents = &tesshuEvents[currentStage];
        }
    }
}

void checkEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    signed char trigger;
    eventState = 2;
    if (releaseEvent(manager))
        return;
    updateEventMusic();
    if (eventRequests & 1) {
        if (eventEligibility(playerActors[0]) != 1)
            return;
        eventRequests = 0;
        manager->phase = 0;
        previousEventMode = changeGameMode(InCutscene);
        manager->update = beginEvent;
        return;
    }
    if (manager->trigger) {
        trigger = manager->trigger();
        if (trigger && canStartEvent()) {
            switch (trigger) {
            case 1:
                disableClearEvent();
                timerFlags |= 1;
                controlLocks |= 9;
                startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
                manager->phase = 0;
                manager->update = waitForEventFade;
                break;
            case 2:
                disableClearEvent();
                timerFlags |= 1;
                manager->phase = 0;
                previousEventMode = changeGameMode(InCutscene);
                manager->update = beginEvent;
            }
        }
    }
}

void waitForEventFade(void *task)
{
    EventManager *manager = (EventManager *)task;
    if (releaseEvent(manager))
        return;
    if (fadeComplete() == 1) {
        manager->phase = 0;
        previousEventMode = changeGameMode(InCutscene);
        manager->update = beginEvent;
    }
}

int canStartEvent()
{
    switch (eventEligibility(playerActors[0])) {
    case 4: case 5: case 6: case 7: case 8:
        eventRequests |= 1;
        return 0;
    case 2: {
        // The death check uses the default file list even on route B.
        StageEvents *events = 0;
        if (stageLayout == 0)
            events = &rikimaruEvents[currentStage];
        else if (stageLayout == 1)
            events = &ayameEvents[currentStage];
        else
            events = &tesshuEvents[currentStage];
        if (!events)
            return 0;
        if (events->files[stageEventIndex]->flags & 1)
            return 1;
        return 0;
    }
    }
    return 1;
}
