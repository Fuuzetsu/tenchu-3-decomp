#include "explosion.h"
#include "cut_quad.h"

#define EXPLOSION_QUAD() \
    ApiMatrix viewMatrix, world; \
    ApiVector4 origin(0, 0, 0, 1); \
    TexturedPoint points[4]

#define EXPLOSION_UV(left, right, top, bottom) \
    points[0].u = points[2].u = (left) / 256.0f; \
    points[1].u = points[3].u = (right) / 256.0f; \
    points[0].v = points[1].v = (top) / 256.0f; \
    points[2].v = points[3].v = (bottom) / 256.0f

#define EXPLOSION_TINT \
    ((unsigned(particle->alpha) << 24) | (particle->red << 16) | (particle->green << 8) | particle->blue)

#define EXPLOSION_COLOR(rgba) \
    points[0].color = points[1].color = points[2].color = points[3].color = \
        (rgba)

#define SUBMIT_EXPLOSION(screen, callback) \
    QUEUE_EFFECT_QUAD(screen, world, viewMatrix, origin, points, callback, 6, return)

// The ground layers use a horizontal diamond five units above the
// sample, with the viewport supplied by the caller's global selection.
#define GROUND_LAYER() \
    EXPLOSION_QUAD(); \
    effectView(effectViewIndex, &viewMatrix); \
    apiIdentity(&world); \
    world.rows[3].x = FLOAT_COMPONENT(particle->position.x); \
    world.rows[3].y = -(particle->position.y - 5); \
    world.rows[3].z = FLOAT_COMPONENT(particle->position.z)

#define GROUND_DIAMOND(positive, negative) \
    points[0].x = (positive); \
    points[1].x = 0; \
    points[2].x = 0; \
    points[3].x = (negative); \
    points[0].y = points[1].y = points[2].y = points[3].y = 0; \
    points[0].z = 0; \
    points[1].z = (positive); \
    points[2].z = (negative); \
    points[3].z = 0

void drawExplosionWave(void *task)
{
    ExplosionParticle *particle = (ExplosionParticle *)task;
    GROUND_LAYER();
    GROUND_DIAMOND(particle->size * 1.5f, -particle->size * 1.5f);
    EXPLOSION_UV(128, 160, 32, 64);
    EXPLOSION_COLOR((unsigned(particle->alpha) << 24) | 0xffffff);
    SUBMIT_EXPLOSION(effectViewIndex, drawTextureQuad<BlendOne>);
}

void renderExplosionReflection(ExplosionParticle *particle)
{
    GROUND_LAYER();
    GROUND_DIAMOND(particle->size * 1.5f, -particle->size * 1.5f);
    EXPLOSION_UV(128, 192, 64, 128);
    EXPLOSION_COLOR(EXPLOSION_TINT);
    SUBMIT_EXPLOSION(effectViewIndex, drawTextureQuad<BlendOne>);
}

void renderExplosionGroundSmoke(ExplosionParticle *particle)
{
    GROUND_LAYER();
    GROUND_DIAMOND(FLOAT_COMPONENT(particle->size), -particle->size);
    EXPLOSION_UV(224, 256, 64, 96);
    EXPLOSION_COLOR((unsigned(particle->alpha) << 24) | 0x303030);
    SUBMIT_EXPLOSION(effectViewIndex, subtractTextureQuad);
}

void renderExplosionEmber(ExplosionParticle *particle, int index)
{
    GROUND_LAYER();
    GROUND_DIAMOND(FLOAT_COMPONENT(particle->size), -particle->size);
    EXPLOSION_UV(192, 255, 192, 255);
    EXPLOSION_COLOR(EXPLOSION_TINT);
    SUBMIT_EXPLOSION(effectViewIndex, drawTextureQuad<BlendOne>);
}

#define BILLBOARD(center, positive, negative) \
    EXPLOSION_QUAD(); \
    effectView(screen, &viewMatrix); \
    apiInverse(&world, 0, &viewMatrix); \
    world.rows[3].w = 1; \
    world.rows[3].x = FLOAT_COMPONENT(particle->center.x); \
    world.rows[3].y = -particle->center.y; \
    world.rows[3].z = FLOAT_COMPONENT(particle->center.z); \
    points[0].x = (negative); \
    points[1].x = (positive); \
    points[2].x = (negative); \
    points[3].x = (positive); \
    points[0].y = (negative); \
    points[1].y = (negative); \
    points[2].y = (positive); \
    points[3].y = (positive)

void renderExplosionFlare(ExplosionParticle *particle, int screen)
{
    BILLBOARD(origin, particle->size * 1.5f, -particle->size * 1.5f);
    EXPLOSION_UV(128, 191, 64, 127);
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    EXPLOSION_COLOR(EXPLOSION_TINT);
    SUBMIT_EXPLOSION(screen, drawTextureQuad<BlendOne>);
}

void renderExplosionSmoke(ExplosionParticle *particle, int index, int screen)
{
    BILLBOARD(position, FLOAT_COMPONENT(particle->size), -particle->size);
    EXPLOSION_UV(particle->tile * 32 + 1, particle->tile * 32 + 31, 225, 255);
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    EXPLOSION_COLOR((unsigned(particle->alpha) << 24) | 0x080808);
    SUBMIT_EXPLOSION(screen, drawTextureQuad<InverseSourceAlpha>);
}

void renderExplosionSpark(ExplosionParticle *particle, int index, int screen)
{
    BILLBOARD(position, FLOAT_COMPONENT(particle->size), -particle->size);
    EXPLOSION_UV((particle->tile % 2) * 64 + 128, (particle->tile % 2) * 64 + 191,
                 (particle->tile / 2) * 64 + 128, (particle->tile / 2) * 64 + 191);
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    EXPLOSION_COLOR(EXPLOSION_TINT);
    SUBMIT_EXPLOSION(screen, drawTextureQuad<BlendOne>);
}
