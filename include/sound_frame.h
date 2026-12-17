#pragma once

#include "enemy_playback.h"

enum { SoundsPerFrame = 8 };

#pragma pack(push, 1)
struct SoundFrame {
    signed char count;
    unsigned short id[SoundsPerFrame];
    short x[SoundsPerFrame], y[SoundsPerFrame], z[SoundsPerFrame];
};
#pragma pack(pop)

extern SoundFrame soundFrames[PlaybackFrames];
void playRecordedSounds();
