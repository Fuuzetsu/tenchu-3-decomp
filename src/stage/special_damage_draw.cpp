#include "cut_quad.h"
#include "special_damage.h"

#define DAMAGE_COLOR(alpha) \
    ((unsigned(alpha) << 24) | ((effect->color & 255) << 16) | \
        (effect->color & 0xff00) | ((effect->color & 0xff0000) >> 16))

void drawDamageArcs(SpecialDamage *effect, int screen)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 centroid, test;
    TexturedPoint face[4];
    int slot;
    effectView(screen, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 64.5f / 256;
    face[1].u = face[3].u = 95.5f / 256;
    face[0].v = face[1].v = 144.5f / 256;
    face[2].v = face[3].v = 159.5f / 256;
    for (slot = 0; slot < 3; ++slot) {
        if (!effect->phase[slot])
            continue;
        if (!effect->life[slot])
            continue;
        // The centroid includes the nine segment starts, leaving out the final endpoint.
        centroid = ApiVector4(0, 0, 0, 1);
        int j;
        for (j = 0; j < 9; ++j) {
            centroid.x += effect->point[slot][j].x;
            centroid.y += -effect->point[slot][j].y;
            centroid.z += effect->point[slot][j].z;
        }
        centroid /= 9;
        centroid.w = 1;
        world.rows[3].x = FLOAT_COMPONENT(centroid.x);
        world.rows[3].y = FLOAT_COMPONENT(centroid.y);
        world.rows[3].z = FLOAT_COMPONENT(centroid.z);
        for (j = 0; j < 9; ++j) {
            face[0].x = -centroid.x + effect->point[slot][j].x;
            face[1].x = -centroid.x + effect->point[slot][j].x;
            face[2].x = -centroid.x + effect->point[slot][j + 1].x;
            face[3].x = -centroid.x + effect->point[slot][j + 1].x;
            face[0].y = -centroid.y + -effect->point[slot][j].y - effect->width[slot][j];
            face[1].y = -centroid.y + -effect->point[slot][j].y + effect->width[slot][j];
            face[2].y = -centroid.y + -effect->point[slot][j + 1].y - effect->width[slot][j + 1];
            face[3].y = -centroid.y + -effect->point[slot][j + 1].y + effect->width[slot][j + 1];
            face[0].z = -centroid.z + effect->point[slot][j].z;
            face[1].z = -centroid.z + effect->point[slot][j].z;
            face[2].z = -centroid.z + effect->point[slot][j + 1].z;
            face[3].z = -centroid.z + effect->point[slot][j + 1].z;
            unsigned char fade[2];
            fade[0] = (unsigned char)((10 - j) * 20);
            fade[1] = (unsigned char)((10 - j - 1) * 20);
            face[0].color = face[1].color = DAMAGE_COLOR(fade[0]);
            face[2].color = face[3].color = DAMAGE_COLOR(fade[1]);
            test.x = (face[0].x + face[1].x + face[2].x + face[3].x) / 4;
            test.y = (face[0].y + face[1].y + face[2].y + face[3].y) / 4;
            test.z = (face[0].z + face[1].z + face[2].z + face[3].z) / 4;
            test.w = 1;
            QUEUE_EFFECT_QUAD(screen, world, viewMatrix, test, face, drawTextureQuad<BlendOne>, 6, continue);
        }
    }
}

void drawDamageLights(SpecialDamage *effect, int screen)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(screen, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].x = -(effect->scale * 10.0f + 20);
    face[1].x = effect->scale * 10.0f + 20;
    face[2].x = -(effect->scale * 10.0f + 20);
    face[3].x = effect->scale * 10.0f + 20;
    face[0].y = -(effect->scale * 10.0f + 20);
    face[1].y = -(effect->scale * 10.0f + 20);
    face[2].y = effect->scale * 10.0f + 20;
    face[3].y = effect->scale * 10.0f + 20;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].u = face[2].u = 224.5f / 256;
    face[1].u = face[3].u = 255.5f / 256;
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 96.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = DAMAGE_COLOR(effect->alpha & 255);
    for (slot = 0; slot < 3; ++slot) {
        if (!effect->phase[slot])
            continue;
        if (!effect->life[slot])
            continue;
        for (int j = 0; j < 10; ++j) {
            test = ApiVector4(0, 0, 0, 1);
            world.rows[3].x = FLOAT_COMPONENT(effect->point[slot][j].x);
            world.rows[3].y = -effect->point[slot][j].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->point[slot][j].z);
            QUEUE_EFFECT_QUAD(screen, world, viewMatrix, test, face, drawTextureQuad<BlendOne>, 6, continue);
        }
    }
}
