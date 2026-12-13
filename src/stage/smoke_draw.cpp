#include "smoke.h"
#include "sphere_billboard.h"

#define TEST_SMOKE_CORNER(n) \
    point.x = FLOAT_COMPONENT(corners[n].x); \
    point.y = FLOAT_COMPONENT(corners[n].y); \
    point.z = FLOAT_COMPONENT(corners[n].z); \
    point.w = 1; \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &camera); \
    outside[n] = rejectEffect(0, point)

void drawSmoke(SmokeParticle *particle)
{
    ApiMatrix world, camera;
    ApiVector4 point;
    TexturedPoint corners[4];
    int outside[4];
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    GLOW_CENTER(particle->position);
    corners[0].x = corners[2].x = -32 * particle->size;
    corners[1].x = corners[3].x = 32 * particle->size;
    corners[0].y = corners[1].y = -32 * particle->size;
    corners[2].y = corners[3].y = 32 * particle->size;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].u = corners[2].u = 7.0f / 256;
    corners[1].u = corners[3].u = 56.0f / 256;
    corners[0].v = corners[1].v = 199.0f / 256;
    corners[2].v = corners[3].v = 247.0f / 256;
    GLOW_COLOR(0x18606060);
    TEST_SMOKE_CORNER(0);
    TEST_SMOKE_CORNER(1);
    TEST_SMOKE_CORNER(2);
    TEST_SMOKE_CORNER(3);
    if (outside[0] && outside[1] && outside[2] && outside[3])
        return;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    appendEffectFloat(point.z);
    appendEffectWord(44);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
    endEffect();
}
