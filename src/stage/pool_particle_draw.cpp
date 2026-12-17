#include "effect_render.h"
#include "effect_vertices.h"
#include "waterfall.h"

void renderPoolSpray(PoolSpray *effect)
{
    enum { count = 15, meshFade = 2 };
#include "pool_particle_draw.inl"
}

void renderPoolMist(PoolMist *effect)
{
    enum { count = 10, meshFade = 4 };
#include "pool_particle_draw.inl"
}
