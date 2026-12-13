#include "cut_quad.h"
#include "stage26_river.h"
#include "water_billboard.h"

void renderFallSmoke(FallSmoke *effect, int screen)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    float size;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    for (i = 0; i < 32; ++i) {
        if (effect->life[i]) {
            FALL_BILLBOARD(effect);
            size = (240 - effect->life[i]) * (250.0f / 240) + 150;
            WATER_SQUARE(size);
            v[0].u = v[2].u = (effect->tile[i] * 32 + 0.5f) / 256;
            v[1].u = v[3].u = v[0].u + 31.0f / 256;
            v[0].color = v[1].color = v[2].color = v[3].color =
                (unsigned((unsigned char)truncateFloat(effect->life[i] * 0.2f)) << 24) | 0xffc88c;
            point = ApiVector4(0, 0, 0, 1);
            SUBMIT_CUT_QUAD(world, view, point, v, InverseSourceAlpha, 6);
        }
    }
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    for (i = 0; i < 48; ++i) {
        if (effect->foamLife[i]) {
            world.rows[3].x = FLOAT_COMPONENT(effect->foam[i].x);
            world.rows[3].y = -effect->foam[i].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->foam[i].z);
            size = FLOAT_COMPONENT(effect->size[i]);
            WATER_SQUARE(size);
            int age = 30 - effect->foamLife[i];
            if (age > 10)
                age = 10;
            v[0].color = v[1].color = v[2].color = v[3].color =
                (unsigned(age * 3) << 24) | 0x808080;
            point = ApiVector4(0, 0, 0, 1);
            SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
        }
    }
}

void renderRiverSplash(RiverSplash *effect, int screen)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    for (i = 0; i < 8; ++i) {
        if (effect->life[i]) {
            FALL_BILLBOARD(effect);
            float size = (20 - effect->life[i]) * 1.25f + 15;
            WATER_SQUARE(size);
            v[0].z = v[1].z = v[2].z = v[3].z = 0;
            v[0].color = v[1].color = v[2].color = v[3].color =
                (unsigned((unsigned char)(effect->life[i] * 3 * 1.5f)) << 24) | 0x645a7d;
            point = ApiVector4(0, 0, 0, 1);
            SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
        }
    }
    apiIdentity(&world);
    for (i = 0; i < 4; ++i) {
        // Retail checks the paired drop's life even for the surface rings.
        if (effect->life[i]) {
            float size = (20 - effect->ringLife[i]) * 1.25f + 50;
            world.rows[3].x = FLOAT_COMPONENT(effect->surface[i].x);
            world.rows[3].y = -effect->surface[i].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->surface[i].z);
            WATER_SURFACE(size);
            v[0].color = v[1].color = v[2].color = v[3].color =
                (unsigned(effect->ringLife[i] * 3) << 24) | 0x645a7d;
            point = ApiVector4(0, 0, 0, 1);
            SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
        }
    }
}
