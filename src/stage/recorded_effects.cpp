#include "math_api.h"
#include "recorded_frame.h"

#define BRIEF frame->brief[frame->shortStart + i]

void playRecordedEffects()
{
    RecordedFrame *frame = &effectFrames[effectReadFrame];
    ApiMatrix world;
    ApiQuaternion rotation;
    int i;
    for (i = 0; i < frame->longCount; ++i)
        playRecordedEffect(&frame->full[frame->longStart + i]);
    for (i = 0; i < frame->shortCount; ++i) {
        LongEffect decoded;
        decoded.option = BRIEF.option;
        decoded.type = BRIEF.type;
        decoded.value[0] = BRIEF.value[0];
        decoded.value[1] = BRIEF.value[1];
        decoded.value[2] = BRIEF.value[2];
        playRecordedEffect(&decoded);
    }
    tickRecordedTimers();
}

#undef BRIEF
