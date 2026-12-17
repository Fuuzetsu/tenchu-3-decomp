#pragma once

#include "task.h"

struct ClearZone {
    float minX, maxX, minY, maxY, minZ, maxZ;
    short action;
};

struct ClearEvent : Task {
    void (*callback)(ClearEvent *);
    ClearZone *zone;
    struct Actor *actor;
    Actor *second, *third;
    unsigned char unknown34[8];
    int messageDone, timeLeft;
    short phase, firstCount, enabled, secondCount, flashTime, unknown4e;
};

extern ClearEvent *clearEvent;
extern int clearEventFinished;
void enableClearEvent();
void disableClearEvent();
void setClearEventFinished(int finished);
void updateClearEvent(void *task);
