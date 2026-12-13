#include "sphere_glow.h"
#include "cut_quad.h"
#include "effect_corner.h"

void renderSphereGlow(SphereGlow *effect, int screen)
{
#include "sphere_draw.inl"
}

void renderSphereGlow(FixedSphere *effect, int screen)
{
#include "sphere_draw.inl"
}
