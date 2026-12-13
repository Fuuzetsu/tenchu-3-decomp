#include "life_effects.h"
#include "effect_render.h"
#include "effect_vertices.h"

#define SUBMIT_LIFE_QUAD(world, view, point, v, blend) \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    if (rejectEffect(0, point)) \
        continue; \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<blend>)); \
    appendEffectFloat(point.z); \
    appendEffectWord(6); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

#define ATLAS_TOP 160.5f
#define PARTICLES 40
#define DESTINATION BlendOne
void renderLifeParticles(LifeEffect *effect, LifeParticles *layer)
#include "life_draw.inl"

#define LIFE_SMOKE
#define ATLAS_TOP 32.5f
#define PARTICLES 20
#define DESTINATION InverseSourceAlpha
void renderLifeSmoke(LifeEffect *effect, LifeSmoke *layer)
#include "life_draw.inl"
#undef LIFE_SMOKE

void renderMysticParticles(LifeEffect *effect, LifeParticles *layer)
{
    ApiMatrix inverseView, camera;
    ApiVector4 origin;
    TexturedPoint points[4];
    int j;
    effectView(0, &camera);
    apiInverse(&inverseView, 0, &camera);
    inverseView.rows[3].w = 1;
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    points[0].v = points[1].v = 160.5f / 256;
    points[2].v = points[3].v = 191.5f / 256;
    for (j = 0; j < 40; ++j) {
        float rx, ry;
        if (!layer->phase[j])
            continue;
        if (!layer->timer[j])
            continue;
        inverseView.rows[3].x = FLOAT_COMPONENT(layer->position[j].x);
        inverseView.rows[3].y = -layer->position[j].y;
        inverseView.rows[3].z = FLOAT_COMPONENT(layer->position[j].z);
        rx = cosine(layer->angle[j]) * layer->size[j];
        ry = sine(layer->angle[j]) * layer->size[j];
        points[0].x = -rx;
        points[0].y = -ry;
        points[1].x = ry;
        points[1].y = -rx;
        points[2].x = -ry;
        points[2].y = rx;
        points[3].x = rx;
        points[3].y = ry;
        points[0].u = points[2].u = (layer->tile[j] * 32 + 0.5f) / 256;
        points[1].u = points[3].u = points[0].u + 31.0f / 256;
        if (j % 3)
            points[0].color = (unsigned(layer->alpha[j]) << 24) | 0x306040;
        else
            points[0].color = (unsigned(layer->alpha[j]) << 24) | 0x305030;
        points[1].color = points[2].color = points[3].color = points[0].color;
        origin = ApiVector4(0, 0, 0, 1);
        SUBMIT_LIFE_QUAD(inverseView, camera, origin, points, BlendOne);
    }
}
