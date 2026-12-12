#include "effect_render.h"
#include "effect_vertices.h"
#include "flame_effects.h"
#include "view.h"

#define PARTICLES 8
#define ROW 96
#define COLOR 0x808080
#define ALT_COLOR 0x173dff
#define BLEND BlendOne
void renderCandleFire(CandleTask *task, FireParticles *effect, int viewIndex)
#include "flame_particles.inl"

#define PARTICLES 8
#define ROW 0
#define COLOR 0x101010
#define ALT_COLOR 0x3c4442
#define BLEND InverseSourceAlpha
void renderCandleSmoke(CandleTask *task, SmokeParticles *effect, int viewIndex)
#include "flame_particles.inl"

#define TORCH_FIRE
#define PARTICLES 8
#define ROW 96
#define COLOR 0xc0a080
#define BLEND BlendOne
void renderTorchFire(TorchTask *task, TorchParticles *effect, int viewIndex)
#include "flame_particles.inl"

#define PARTICLES 8
#define ROW 0
#define COLOR 0x363028
#define BLEND InverseSourceAlpha
void renderTorchSmoke(TorchTask *task, SmokeParticles *effect, int viewIndex)
#include "flame_particles.inl"

#define LANTERN
#define PARTICLES 16
#define ROW 0
#define BLEND InverseSourceAlpha
void renderLanternParticles(LanternTask *task, LanternParticles *effect, int viewIndex)
#include "flame_particles.inl"
