#pragma once

#include "task.h"

struct TimedFlash : Task {
    int phase;
    short hold, fade;
    unsigned alpha;
    int step;
};

void redrawTimedFlash(void *data);
void updateTimedFlash(void *data);
TimedFlash *startTimedFlash(short hold, short fade);
