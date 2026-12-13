#include "portrait_flame.h"
#include "stage.h"
#include "wind.h"

#define HAZE 0
#define LAYER_PRIORITY 28000
#define LAYER_COLOR 0x193f75
#define START_LAYER startPortraitFlame
#define UPDATE_LAYER updatePortraitFlame
#define DRAW_LAYER drawPortraitFlame
#define DRAW_PARTICLE drawPortraitParticle
#include "portrait_motion.inl"
