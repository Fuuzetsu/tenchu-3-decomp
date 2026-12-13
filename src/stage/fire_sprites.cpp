#include "fire_effect.h"
#include "screen.h"
#include "stage.h"

#define FIRE_TASK FireSprites
#define UPDATE_SPRITES updateFireParticles
#define DRAW_SPRITES drawFireParticles
#define RENDER_SPRITES renderFireParticles
#define RESET_SPRITE resetFireSprite
#include "fire_sprites.inl"

#define SMOKE_SPRITES
#define FIRE_TASK FireSmoke
#define UPDATE_SPRITES updateFireSmoke
#define DRAW_SPRITES drawFireSmoke
#define RENDER_SPRITES renderFireSmoke
#define RESET_SPRITE resetFireSmoke
#include "fire_sprites.inl"
