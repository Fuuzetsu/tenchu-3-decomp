#pragma once

#include "stage.h"

enum ActorEventType {
    FrameSound = 1,
    FrameVoice = 5,
    FrameEffect = 6,
    FrameBlend0 = 9,
    FrameBlend1 = 10,
    FrameBreakApart = 21,
    FrameEnd = 0xffff
};

struct ActorFrameEvent {
    short frame;
    unsigned short type;
    unsigned value, param;
};
