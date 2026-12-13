#include "cut_quad.h"
#include "fire_effect.h"

void renderFireParticles(FireSprites *fire, int screen)
#include "fire_sprite_draw.inl"

#define SMOKE_SPRITES
void renderFireSmoke(FireSmoke *fire, int screen)
#include "fire_sprite_draw.inl"
