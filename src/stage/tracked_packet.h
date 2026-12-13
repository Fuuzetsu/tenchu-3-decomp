#pragma once

#include "send_effect.h"

#define RECORD_TRACKED_POINT(code, slot, position) \
    if ((slot) != 255) { \
        LongEffect event; \
        memset(&event, 0, sizeof(event)); \
        event.type = code; \
        event.option = slot; \
        packEffectPosition(event.value, position); \
        recordEffect(&event, 0); \
    }

#define START_TRACKING(code, emitter) \
    if (onlineSessionActive()) { \
        if (isSessionHost()) { \
            emitter->id = allocateEffectId(); \
            RECORD_TRACKED_POINT(code, emitter->id, position); \
        } else { \
            emitter->id = recordedEffectId; \
        } \
    }

#define END_TRACKING(code, emitter) \
    if (onlineSessionActive() && isSessionHost() && emitter->id != 255) { \
        LongEffect event; \
        freeEffectId(emitter->id); \
        memset(&event, 0, sizeof(event)); \
        event.type = code; \
        event.option = emitter->id; \
        recordEffect(&event, 0); \
    }
