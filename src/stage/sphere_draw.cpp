#include "sphere_glow.h"
#include "cut_quad.h"
#include "effect_corner.h"

void renderSphereGlow(SphereGlow *effect, int screen)
{
    struct {
        float radius, bottom, right, top, left;
        unsigned color;
    } uv;
    TexturedPoint corners[4];
    uv.color = toARGB((unsigned(effect->alpha) << 24) | (effect->color & 0xffffff));
    uv.left = 224.5f / 256;
    uv.top = 64.5f / 256;
    uv.right = uv.left + 31.0f / 256;
    uv.bottom = uv.top + 31.0f / 256;
    uv.radius = FLOAT_COMPONENT(effect->radius);
    corners[0].set(-uv.radius, -uv.radius, 0, uv.color, uv.left, uv.top);
    corners[1].set(uv.radius, -uv.radius, 0, uv.color, uv.right, uv.top);
    corners[2].set(-uv.radius, uv.radius, 0, uv.color, uv.left, uv.bottom);
    corners[3].set(uv.radius, uv.radius, 0, uv.color, uv.right, uv.bottom);
    {
        ApiMatrix viewMatrix, world;
        effectView(screen, &viewMatrix);
        apiInverse(&world, 0, &viewMatrix);
        world.rows[3].w = 1;
        world.rows[3].x = FLOAT_COMPONENT(effect->center.x);
        world.rows[3].y = -effect->center.y;
        world.rows[3].z = FLOAT_COMPONENT(effect->center.z);

        // Keep the entire stack if any corner or the center of the base is visible.
        ApiVector4 test;
        int clipped[5];
        CHECK_EFFECT_CORNER(0, world, screen);
        CHECK_EFFECT_CORNER(1, world, screen);
        CHECK_EFFECT_CORNER(2, world, screen);
        CHECK_EFFECT_CORNER(3, world, screen);
        test.x = (corners[0].x + corners[1].x + corners[2].x + corners[3].x) / 4;
        test.y = (corners[0].y + corners[1].y + corners[2].y + corners[3].y) / 4;
        test.z = (corners[0].z + corners[1].z + corners[2].z + corners[3].z) / 4;
        test.w = 1;
        apiTransform4(&test, &test, &world);
        apiTransform4(&test, &test, &viewMatrix);
        clipped[4] = rejectEffect(screen, test);
        if (clipped[0] && clipped[1] && clipped[2] && clipped[3] && clipped[4])
            return;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(test.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
        endEffect();

        for (int i = 0; i < 3; ++i) {
            uv.radius = FLOAT_COMPONENT(effect->extent[i]);
            corners[0].set(-uv.radius, uv.radius, 0, uv.color, uv.left, uv.top);
            corners[1].set(uv.radius, uv.radius, 0, uv.color, uv.right, uv.top);
            corners[2].set(-uv.radius, -uv.radius, 0, uv.color, uv.left, uv.bottom);
            corners[3].set(uv.radius, -uv.radius, 0, uv.color, uv.right, uv.bottom);
            world.rows[3].x = FLOAT_COMPONENT(effect->slice[i].x);
            world.rows[3].y = -effect->slice[i].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->slice[i].z);
            ApiVector4 center(0, 0, 0, 1);
            QUEUE_EFFECT_QUAD(screen, world, viewMatrix, center, corners, drawTextureQuad<BlendOne>, 6, continue);
        }
    }
}
