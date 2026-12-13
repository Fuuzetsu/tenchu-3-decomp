#pragma once

#include "controller.h"
#include "recorded_frame.h"

extern "C" void *memset(void *dest, int value, unsigned size);

#define RECORD_MODEL_EFFECT(code, model)                 \
    if (onlineSessionActive() && isSessionHost()) {      \
        LongEffect event;                               \
        memset(&event, 0, sizeof(event));                \
        event.type = code;                              \
        event.option = effectModelId(model);             \
        recordEffect(&event, 0);                        \
    }

#define RECORD_POINT_EFFECT(code, position)              \
    if (onlineSessionActive() && isSessionHost()) {      \
        LongEffect event;                               \
        memset(&event, 0, sizeof(event));                \
        event.type = code;                              \
        packEffectPosition(event.value, position);       \
        recordEffect(&event, 0);                        \
    }
