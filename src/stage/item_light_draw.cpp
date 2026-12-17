#include "cut_quad.h"
#include "item_light.h"
#include "screen.h"

extern int effectViewIndex;

void drawItemFlash(void *data)
{
    ItemFlash *current = (ItemFlash *)data;
    int count = 1, i;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderItemFlash(current, i);
}

void drawItemSmoke(void *data)
{
    ItemSmoke *current = (ItemSmoke *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderItemSmoke(current, i);
}

void drawItemSparks(void *data)
{
    ItemSparks *current = (ItemSparks *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderItemSparks(current);
    }
}

void drawItemFragments(void *data)
{
    ItemFragments *current = (ItemFragments *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderItemFragments(current);
    }
}

void renderItemFlash(ItemFlash *flash, int screen)
{
    ApiMatrix world, camera;
    ApiVector4 test(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(screen, &camera);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(flash->origin.x);
    world.rows[3].y = -flash->origin.y;
    world.rows[3].z = FLOAT_COMPONENT(flash->origin.z);
    v[0].x = -flash->radius;
    v[0].y = 0;
    v[0].z = 0;
    v[1].x = 0;
    v[1].y = FLOAT_COMPONENT(flash->radius);
    v[1].z = 0;
    v[2].x = 0;
    v[2].y = -flash->radius;
    v[2].z = 0;
    v[3].x = FLOAT_COMPONENT(flash->radius);
    v[3].y = 0;
    v[3].z = 0;
    v[0].u = v[2].u = 224.5f / 256;
    v[1].u = v[3].u = 255.5f / 256;
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color =
        (unsigned(flash->alpha) << 24) | 0x908070;
    // Only the camera enters the depth test. The packet still carries the translation.
    apiTransform4(&test, &test, &camera);
    if (rejectEffect(screen, test))
        return;
    beginEffect(screen);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    appendEffectFloat(test.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);
    endEffect();
}

void renderItemSmoke(ItemSmoke *cloud, int screen)
{
#define ITEM_SMOKE
#define SLOTS 5
#define TOP 32.5f
#define BLEND InverseSourceAlpha
#define TINT 0x606060
#include "impact_quad.inl"
}

void renderItemSparks(ItemSparks *current)
{
#define LAST_POINT 3
#include "item_lines.inl"
}

void renderItemFragments(ItemFragments *current)
{
#define FRAGMENTS
#define LAST_POINT 1
#include "item_lines.inl"
}
