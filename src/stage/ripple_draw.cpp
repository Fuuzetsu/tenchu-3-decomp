#include "effect_render.h"
#include "effect_vertices.h"
#include "stage.h"
#include "stage_ripple.h"

extern int effectViewIndex;

#define ADDITIVE (layer == 1)
void renderStageRipple(StageRipple *ring, int tile, unsigned char alpha, int layer)
#include "ripple_draw.inl"

#define WIDE_RING
#define ADDITIVE (layer == 0)
void renderWideRipple(StageRipple *ring, int layer)
#include "ripple_draw.inl"
