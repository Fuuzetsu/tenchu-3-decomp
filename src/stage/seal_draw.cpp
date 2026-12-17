#include "billboard.h"
#include "cut_quad.h"
#include "seals.h"
#include "view.h"

void drawSealSmoke(Seals *seals, SealSmoke *smoke, int site)
{
    if (distanceSquared(&sealSites[site], &primaryCamera->target) > 9000000)
        return;
    renderSealSmoke(seals, smoke);
}

void renderSealSmoke(Seals *, SealSmoke *smoke)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (int i = 0; i < 6; ++i) {
        if (!smoke->phase[i])
            continue;
        if (!smoke->life[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(smoke->position[i].x);
        world.rows[3].y = -smoke->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(smoke->position[i].z);
        BILLBOARD_SQUARE(smoke->radius[i]);
        v[0].u = v[2].u = (smoke->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(smoke->alpha[i]) << 24) | 0x780f00;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 6);
    }
}

void drawSealLights(Seals *seals, SealLights *lights, int site)
{
    if (distanceSquared(&sealSites[site], &primaryCamera->target) > 9000000)
        return;
    renderSealLights(seals, lights);
}

void renderSealLights(Seals *, SealLights *lights)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    if (!lights->phase)
        return;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 31.5f / 256;
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 159.5f / 256;
    for (int i = 0; i < 6; ++i) {
        world.rows[3].x = FLOAT_COMPONENT(lights->position[i].x);
        world.rows[3].y = -lights->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(lights->position[i].z);
        BILLBOARD_SQUARE(lights->radius[i]);
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(lights->frame[i] + 64) << 24) | 0x780f00;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 6);
    }
}
