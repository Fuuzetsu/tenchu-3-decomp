#include "effect_render.h"
#include "effect_vertices.h"
#include "stage_snow.h"

void renderSnowSpray(WaterSpray *spray)
#include "snow_draw.inl"

#define SNOW_DUST
void renderSnowDust(SnowDust *spray)
#include "snow_draw.inl"
