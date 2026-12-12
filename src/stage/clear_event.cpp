#include "clear_event.h"
#include "linkage.h"
#include "screen.h"
#include "stage.h"

DATA_SECTION ClearEvent *clearEvent = 0;
DATA_SECTION int clearEventFinished = 0;

void enableClearEvent()
{
    if (!clearEvent)
        return;
    clearEvent->enabled = 1;
}

void disableClearEvent()
{
    if (!clearEvent)
        return;
    clearEvent->enabled = 0;
}

void setClearEventFinished(int finished)
{
    clearEventFinished = finished;
}

void updateClearEvent(void *task)
{
    ClearEvent *event = (ClearEvent *)task;
    if (clearEventFinished) {
        if (gameFlags & SplitScreen)
            controlLocks &= ~7;
        destroyTask(event);
        clearEvent = 0;
    } else if (event->callback) {
        event->callback(event);
    }
}
