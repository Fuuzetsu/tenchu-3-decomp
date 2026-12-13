#include "tracked_effects.h"
#include "cut_quad.h"
#include "screen.h"

void drawSmokeBall(void *task)
{
    SmokeBall *emitter = (SmokeBall *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderSmokeBall(emitter, screen);
}

void renderSmokeBall(SmokeBall *smoke, int screen)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].v = v[1].v = 224.0f / 256;
    v[2].v = v[3].v = 255.0f / 256;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    for (i = 0; i < 40; ++i) {
        // All forty particles move, but only the even slots submit quads.
        if (i % 2)
            continue;
        if (!smoke->phase[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(smoke->position[i].x);
        world.rows[3].y = -smoke->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(smoke->position[i].z);
        v[0].x = -smoke->size[i];
        v[1].x = FLOAT_COMPONENT(smoke->size[i]);
        v[2].x = -smoke->size[i];
        v[3].x = FLOAT_COMPONENT(smoke->size[i]);
        v[0].y = -smoke->size[i];
        v[1].y = -smoke->size[i];
        v[2].y = FLOAT_COMPONENT(smoke->size[i]);
        v[3].y = FLOAT_COMPONENT(smoke->size[i]);
        v[0].u = v[2].u = (smoke->tile[i] * 32 + 1) / 256.0f;
        v[1].u = v[3].u = (smoke->tile[i] * 32 + 31) / 256.0f;
        v[0].color = v[1].color = v[2].color = v[3].color =
            ((unsigned(smoke->alpha[i]) * 2) << 24) | 0x585246;
        QUEUE_EFFECT_QUAD(screen, world, view, point, v, drawTextureQuad<InverseSourceAlpha>, 6, continue);
    }
}

void renderSmokeShadow(SmokeShadow *shadow)
{
    ApiMatrix modelMatrix, camera;
    ApiVector4 origin(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(effectViewIndex, &camera);
    apiIdentity(&modelMatrix);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(shadow->position.x);
    modelMatrix.rows[3].y = -(shadow->position.y - 5);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(shadow->position.z);
    v[0].x = FLOAT_COMPONENT(shadow->size);
    v[1].x = 0;
    v[2].x = 0;
    v[3].x = -shadow->size;
    v[0].y = v[1].y = v[2].y = v[3].y = 0;
    v[0].z = 0;
    v[1].z = -shadow->size;
    v[2].z = FLOAT_COMPONENT(shadow->size);
    v[3].z = 0;
    v[0].u = v[2].u = 224.0f / 256;
    v[1].u = v[3].u = 1;
    v[0].v = v[1].v = 64.0f / 256;
    v[2].v = v[3].v = 96.0f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(shadow->alpha) << 24) | 0x303030;
    QUEUE_EFFECT_QUAD(effectViewIndex, modelMatrix, camera, origin, v, subtractTextureQuad, 6, return);
}
