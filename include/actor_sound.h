#pragma once

#include "audio.h"
#include "stage.h"

extern unsigned short reverbPlayers;
extern const AudioEnvironment dryRoom, pipeRoom, defaultRoom;
void updateReverb(unsigned short player, const Vec4 *position);
Actor *nearestListener(unsigned short *mask, const Vec4 *source);

struct SoundLocations {
    Vec4 listener, source;
    float heading;
};
float playLocatedSound(int sound, SoundLocations *locations, int *volumeL, int *volumeR);
