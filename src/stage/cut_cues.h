#pragma once

#include "cut_actions.h"
#include "mission_event.h"
#include "stage_props.h"

// Each callback acts on the previous sample. Resample even when
// playback is inactive, provided the stage hasn't ended.
#define AT_FRAME(sequence, shot, tick) \
    (cue->event == (sequence) && cue->cut == (shot) && cue->frame == (tick))

#define SAVE_CUT(effect) \
    effect->event = stageEventIndex; \
    effect->cut = eventCut; \
    effect->frame = eventFrame

#define CUT_VECTOR(v, x0, y0, z0, w0) \
    (v).x = (x0); \
    (v).y = (y0); \
    (v).z = (z0); \
    (v).w = (w0)

#define CUT_POINT(x0, y0, z0) CUT_VECTOR(origin, x0, y0, z0, 1)

// Only the last of these effects is kept for subsequent mode changes.
#define LIFE_POINT(x0, y0, z0) \
    CUT_POINT(x0, y0, z0); \
    lastLifeEffect = createLifeEffect(&origin)

#define START_LIFE(x0, y0, z0) \
    LIFE_POINT(x0, y0, z0); \
    setLifeMode(lastLifeEffect, 1)

#define STOP_LIFE() \
    setLifeMode(lastLifeEffect, 2); \
    lastLifeEffect = 0
