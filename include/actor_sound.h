#pragma once

#include "audio.h"
#include "stage.h"

extern unsigned short reverbPlayers;
extern const AudioEnvironment dryRoom, pipeRoom, defaultRoom;
void updateReverb(unsigned short player, const Vec4 *position);
Actor *nearestListener(unsigned short *mask, const Vec4 *source);
