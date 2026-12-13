#include "cut_quad.h"
#include "kekkai_quad.h"
#include "lighting.h"
#include "linkage.h"
#include "stage9_boss.h"

DATA_SECTION LightPreset stage9RedLight = {1500, -1035, -940, 500, 1.999f, 0, 0, 1, 0, 0};
DATA_SECTION LightPreset stage9DimLight = {1500, -1035, -940, 500, 0.5f, 0, 0, 1, 0, 0};

void drawStage9Rings(Stage9BossEffect *effect)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    float extent, x, z;
    TexturedPoint corners[4];
    int i, clipped[5];
    effectView(0, &viewMatrix);
    apiIdentity(&world);
    if (randomBelow(6))
        loadLight(4, &stage9RedLight);
    else
        loadLight(4, &stage9DimLight);
    world.rows[3].x = FLOAT_COMPONENT(effect->center.x);
    world.rows[3].y = -effect->center.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->center.z);
    extent = 500;
    corners[0].x = corners[2].x = -extent;
    corners[1].x = corners[3].x = FLOAT_COMPONENT(extent);
    corners[0].y = corners[1].y = corners[2].y = corners[3].y = 0;
    corners[0].z = corners[1].z = FLOAT_COMPONENT(extent);
    corners[2].z = corners[3].z = -extent;
    SET_UV(225.5f, 65.5f, 255.5f, 95.5f);
    TINT((effect->color & 0xff000000) | ((effect->color & 0xff0000) >> 16) |
         (effect->color & 0xff00) | ((effect->color & 0xff) << 16));
    DRAW_BASE_TILE(6);

    SET_UV(128.5f, 0.5f, 255.5f, 127.5f);
    TINT(0x64400000);
    ROTATED_BASE(effect->innerAngle, extent / 128 * 128, 4);
    ROTATED_BASE(effect->outerAngle, extent / 128 * 56, 4);
}

void drawStage9Mist(Stage9BossEffect *effect)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(0, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = 192.5f / 256;
    face[2].v = face[3].v = 223.5f / 256;
    // The update walks all twenty slots, but only the first ten can draw.
    for (int i = 0; i < 10; ++i) {
        if (effect->active[i]) {
            world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
            world.rows[3].y = -effect->position[i].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
            face[0].u = face[2].u = (effect->tile[i] * 32 + 0.5f) / 256;
            face[1].u = face[3].u = face[0].u + 31.0f / 256;
            face[0].x = -300;
            face[0].y = -300;
            face[1].x = 300;
            face[1].y = -300;
            face[2].x = -300;
            face[2].y = 300;
            face[3].x = 300;
            face[3].y = 300;
            face[0].color = face[1].color = face[2].color = face[3].color = 0x10202020;
            test = ApiVector4(0, 0, 0, 1);
            SUBMIT_CUT_QUAD(world, viewMatrix, test, face, BlendOne, 6);
        }
    }
}
