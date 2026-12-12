#pragma once

#include "game_math.h"
#include "screen.h"

// Camera tables store times in ticks at 60 Hz, including phase endpoints.
// The original conversion truncates the single-precision product.
#define CAMERA_FRAMES(frames) ((gameFlags & Timing50Hz) ? truncateFloat((frames) * (5.0f / 6.0f)) : (frames))
