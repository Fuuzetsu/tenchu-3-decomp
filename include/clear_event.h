#pragma once

#include "task.h"

struct ClearEvent : Task {
    void (*callback)(ClearEvent *);
    unsigned char unknown24[4];
    struct Actor *actor;
    unsigned char unknown2c[0x10];
    int messageDone, timeLeft;
    short phase, firstCount, enabled, secondCount, flashTime, unknown4e;
};

extern ClearEvent *clearEvent;
extern int clearEventFinished;
void enableClearEvent();
void disableClearEvent();
void setClearEventFinished(int finished);
void updateClearEvent(void *task);
