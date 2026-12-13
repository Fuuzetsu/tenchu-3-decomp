#include "karyu.h"
#include "cloud_quad.h"
#include "effect_render.h"
#include "effect_vertices.h"

void renderKaryuFire(KaryuFire *cloud, int screen)
{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    int i, drawn;
    TexturedPoint fog[4];
#define FIRST 0
#define LIMIT 12
#define BLEND InverseSourceAlpha
#include "karyu_batch.inl"

#define FIRST 12
#define LIMIT 24
#define BLEND BlendOne
#include "karyu_batch.inl"
}

void renderKaryuSmoke(KaryuSmoke *cloud, int screen)
{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    int i, drawn;
    TexturedPoint fog[4];
#define FIRST 0
#define LIMIT 16
#define BLEND InverseSourceAlpha
#define KARYU_SMOKE
#include "karyu_batch.inl"
}
