#include "fire_burst.h"
#include "screen.h"

#define UPDATE_FIRE updateBurstFire
#define DRAW_FIRE drawBurstFire
#define RENDER_FIRE renderBurstFire
#define START_FIRE 60
#define STOP_FIRE 25
#define TILE_PERIOD 5
#define FIRE_STEP 0.05f
#include "burst_fire.inl"

#define PLUME
#define UPDATE_FIRE updateBurstPlume
#define DRAW_FIRE drawBurstPlume
#define RENDER_FIRE renderBurstPlume
#define START_FIRE 70
#define STOP_FIRE 40
#define TILE_PERIOD 10
#define FIRE_STEP 0.07f
#include "burst_fire.inl"
