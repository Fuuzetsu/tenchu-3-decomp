#include "cut_quad.h"
#include "ice_effect.h"
#include "screen.h"

#define UPDATE_PARTICLES updateIceMist
#define DRAW_PARTICLES drawIceMist
#define RENDER_PARTICLES renderIceMist
#define PARTICLES IceMist
#include "ice_particles.inl"

#define UPDATE_PARTICLES updateIceChips
#define DRAW_PARTICLES drawIceChips
#define RENDER_PARTICLES renderIceChips
#define PARTICLES IceChips
#define CHIPS
#include "ice_particles.inl"
