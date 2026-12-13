#include "karyu.h"
#include "screen.h"
#include "wind.h"

#define PARTICLE_GROUP KaryuFire
#define UPDATE_GROUP updateKaryuFire
#define DRAW_GROUP drawKaryuFire
#define RENDER_GROUP renderKaryuFire
#define GROUP_SIZE 24
#include "karyu_motion.inl"

#define KARYU_SMOKE
#define PARTICLE_GROUP KaryuSmoke
#define UPDATE_GROUP updateKaryuSmoke
#define DRAW_GROUP drawKaryuSmoke
#define RENDER_GROUP renderKaryuSmoke
#define GROUP_SIZE 16
#include "karyu_motion.inl"
