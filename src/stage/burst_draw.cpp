#include "fire_burst.h"
#include "cloud_quad.h"
#include "effect_render.h"
#include "effect_vertices.h"

#define FIRST_FIRE
#define PARTICLES 10
#define ROW 96
#define COLOR 0x605050
void renderBurstFire(BurstFire *cloud, int screen)
#include "burst_draw.inl"
#undef FIRST_FIRE

#define PARTICLES 10
#define ROW 64
#define COLOR 0x686868
void renderBurstPlume(BurstFire *cloud, int screen)
#include "burst_draw.inl"

#define SMOKE_DIAMOND
#define PARTICLES 15
#define ROW 32
#define COLOR 0x0a0a0a
void renderBurstSmoke(BurstSmoke *cloud, int screen)
#include "burst_draw.inl"
#undef SMOKE_DIAMOND
