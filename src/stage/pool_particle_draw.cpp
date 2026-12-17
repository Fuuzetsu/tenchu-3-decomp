#include "effect_render.h"
#include "effect_vertices.h"
#include "waterfall.h"

void renderPoolSpray(PoolSpray *effect)
{
    enum { count = 15, destination = InverseSourceAlpha, texture = 6, meshFade = 2 };
#include "pool_particle_draw.inl"
}

void renderPoolMist(PoolMist *effect)
{
    enum { count = 10, destination = InverseSourceAlpha, texture = 6, meshFade = 4 };
#include "pool_particle_draw.inl"
}

void renderCascade(Cascade *effect)
{
    enum { count = 15, destination = BlendOne, texture = 4 };
#define CASCADE_SPRAY
#include "pool_particle_draw.inl"
#undef CASCADE_SPRAY
}
