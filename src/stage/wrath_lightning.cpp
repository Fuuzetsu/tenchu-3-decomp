#include "effect_render.h"
#include "effect_vertices.h"
#include "wrath.h"
#include "wrath_color.h"

#define BEGIN_LIGHTNING()                                           \
    beginEffect(screen);                                            \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));    \
    appendEffectFloat(0);                                           \
    appendEffectWord(6);                                           \
    appendEffectWord(WorldTextureFormat);                           \
    appendEffectWord(sizeof(TexturedPoint));                        \
    appendEffectMatrix(&world)

#define LIGHTNING_QUAD()                   \
    APPEND_WORLD_VERTEX(v[0]);             \
    APPEND_WORLD_VERTEX(v[1]);             \
    APPEND_WORLD_VERTEX(v[3]);             \
    APPEND_WORLD_VERTEX(v[2])

#define PATHS 10
#define SAMPLES 10
#define SIZE 20
void renderWrathArcs(Wrath *cast, WrathArcs *paths, int screen)
#include "wrath_strip.inl"

void renderWrathArcsGlow(Wrath *cast, WrathArcs *paths, int screen)
#include "wrath_halo.inl"
#undef PATHS
#undef SAMPLES
#undef SIZE

#define VERTICAL
#define PATHS 4
#define SAMPLES 12
#define SIZE 40
void renderWrathBolts(Wrath *cast, WrathBolts *paths, int screen)
#include "wrath_strip.inl"

void renderWrathBoltsGlow(Wrath *cast, WrathBolts *paths, int screen)
#include "wrath_halo.inl"
