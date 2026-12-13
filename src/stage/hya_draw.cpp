#include "hya_effects.h"
#include "cut_quad.h"

// The airborne layer faces the camera. Only particles that have
// started moving enter the queue.
void renderHyaBlood(HyaBlood *effect)
{
    ApiMatrix inverseView, camera;
    ApiVector4 origin;
    TexturedPoint points[4];
    int j;
    effectView(0, &camera);
    apiInverse(&inverseView, 0, &camera);
    inverseView.rows[3].w = 1;
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    points[0].v = points[1].v = 32.5f / 256;
    points[2].v = points[3].v = 63.5f / 256;
    for (j = 0; j < 30; ++j) {
        if (effect->phase[j] < 2)
            continue;
        inverseView.rows[3].x = FLOAT_COMPONENT(effect->position[j].x);
        inverseView.rows[3].y = -effect->position[j].y;
        inverseView.rows[3].z = FLOAT_COMPONENT(effect->position[j].z);
        points[0].x = points[2].x = -effect->size[j];
        points[1].x = points[3].x = FLOAT_COMPONENT(effect->size[j]);
        points[0].y = points[1].y = -effect->size[j];
        points[2].y = points[3].y = FLOAT_COMPONENT(effect->size[j]);
        points[0].u = points[2].u = (effect->tile[j] * 32 + 0.5f) / 256;
        points[1].u = points[3].u = points[0].u + 31.0f / 256;
        points[0].color = points[1].color = points[2].color = points[3].color = 0x80800000;
        origin = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(inverseView, camera, origin, points, InverseSourceAlpha, 2);
    }
}

// Each stationary drop forms a diamond in the horizontal plane.
void renderHyaDrops(HyaDrops *effect)
{
    ApiMatrix world, camera;
    ApiVector4 origin;
    TexturedPoint points[4];
    int j;
    effectView(0, &camera);
    apiIdentity(&world);
    points[0].z = points[1].x = points[2].x = points[3].z = 0;
    points[0].y = points[1].y = points[2].y = points[3].y = 0;
    points[0].v = points[1].v = 48.5f / 256;
    points[2].v = points[3].v = 63.5f / 256;
    for (j = 0; j < 10; ++j) {
        world.rows[3].x = FLOAT_COMPONENT(effect->position[j].x);
        world.rows[3].y = -effect->position[j].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[j].z);
        points[0].x = -effect->size[j];
        points[1].z = -effect->size[j];
        points[2].z = FLOAT_COMPONENT(effect->size[j]);
        points[3].x = FLOAT_COMPONENT(effect->size[j]);
        points[0].u = points[2].u = (effect->tile[j] * 16 + 128.5f) / 256;
        points[1].u = points[3].u = points[0].u + 15.0f / 256;
        points[0].color = points[1].color = points[2].color = points[3].color = 0x80800000;
        origin = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, camera, origin, points, InverseSourceAlpha, 2);
    }
}
