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
    Actor *second, *third, *fourth, *fifth;
    int messageDone;
    union { int timeLeft, waveIndex; };
    short phase;
    union { short firstCount, spawnStep; };
    short enabled;
    union { short secondCount, activeEnemies; };
    union { short flashTime, lastSpawn; };
    union { short lastTotal, lastPenaltyCount; };
};

extern ClearEvent *clearEvent;
extern int clearEventFinished;
void enableClearEvent();
void disableClearEvent();
void setClearEventFinished(int finished);
void updateClearEvent(void *task);
ClearEvent *createClearEvent();
