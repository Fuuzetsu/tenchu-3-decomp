#pragma once

#include "mission_event.h"
#include "screen.h"
#include "stage.h"

// The river keeps moving under cutscenes. Only submission is suppressed.
#define RIVER_DRAW(type) \
    void draw##type(void *data) \
    { \
        type *current = (type *)data; \
        if (stageSignals & EndStage) { \
            destroyTask(current); \
            return; \
        } \
        if (missionFlags & SceneRunning) \
            return; \
        if (!(gameFlags & SplitScreen)) \
            render##type(current, 0); \
        else { \
            render##type(current, 1); \
            render##type(current, 2); \
        } \
    }
