#include "portrait_flame.h"
#include "stage.h"
#include "wind.h"

#define HAZE 1
#define LAYER_PRIORITY 27000
#define LAYER_COLOR 0x80808080
#define START_LAYER startPortraitHaze
#define UPDATE_LAYER updatePortraitHaze
#define DRAW_LAYER drawPortraitHaze
#define DRAW_PARTICLE drawHazeParticle
#include "portrait_motion.inl"
