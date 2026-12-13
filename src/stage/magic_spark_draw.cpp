#include "magic_spark.h"
#include "sphere_billboard.h"

extern int effectViewIndex;

void renderSparkSphere(MagicSpark *effect, SparkSphere *sphere, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint corners[4];
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].v = corners[1].v = 224.5f / 256;
    corners[2].v = corners[3].v = 255.5f / 256;
    corners[0].u = corners[2].u = 64.5f / 256;
    corners[1].u = corners[3].u = 95.5f / 256;
    GLOW_CENTER(effect->center);
    GLOW_SIZE(effect->radius);
    GLOW_COLOR((unsigned(sphere->alpha) << 24) | 0x2d0000);
    point = ApiVector4(0, 0, 0, 1);
    DRAW_GLOW(camera);
    for (int i = 0; i < 3; ++i) {
        GLOW_CENTER(sphere->center[i]);
        GLOW_SIZE(sphere->radius[i]);
        point = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(screen, world, camera, point, corners, drawTextureQuad<BlendOne>, 6, continue);
    }
}

void renderSparkCore(MagicSpark *effect, SparkSphere *sphere)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint corners[4];
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(effect->center.x);
    world.rows[3].y = -(effect->center.y - 2);
    world.rows[3].z = FLOAT_COMPONENT(effect->center.z);
    GLOW_SIZE(effect->radius);
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].v = corners[1].v = 0.875f;
    corners[2].v = corners[3].v = 1;
    corners[0].u = corners[2].u = 0.25f;
    corners[1].u = corners[3].u = 0.375f;
    GLOW_COLOR((unsigned(sphere->alpha) << 24) | 0x2d0000);
    point = ApiVector4(0, 0, 0, 1);
    QUEUE_EFFECT_QUAD(effectViewIndex, world, camera, point, corners, drawTextureQuad<BlendOne>, 6, return);
}

void renderSparkEmbers(MagicSpark *effect, SparkEmbers *embers, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint corners[4];
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].u = corners[2].u = 160.5f / 256;
    corners[1].u = corners[3].u = 191.5f / 256;
    corners[0].v = corners[1].v = 192.5f / 256;
    corners[2].v = corners[3].v = 223.5f / 256;
    for (int i = 0; i < 6; ++i) {
        if (!embers->timer[i])
            continue;
        GLOW_CENTER(embers->position[i]);
        GLOW_SIZE(embers->size[i]);
        GLOW_COLOR((unsigned(embers->alpha[i]) << 24) | 0x9b5a4b);
        point = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(screen, world, camera, point, corners, drawTextureQuad<BlendOne>, 2, continue);
    }
}
