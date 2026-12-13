#include "firefly_group.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "flying_effects.h"
#include "linkage.h"
#include "screen.h"
#include "stage.h"
#include "view.h"

DATA_SECTION unsigned short fireflyUV[8] = {3080, 8, 3576, 8, 3080, 504, 3576, 504};

#define SUBMIT_FIREFLY(screen) \
    beginEffect(screen); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
    appendEffectFloat(center.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

#define FIREFLY_UV(i) \
    v[i].u = fireflyUV[(i) * 2] / 4096.0f; \
    v[i].v = fireflyUV[(i) * 2 + 1] / 4096.0f

void drawFirefly(void *task)
{
    FlyingSprite *bug = (FlyingSprite *)task;
    int total = 1;
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int screen;
    if (!bug->phase)
        return;
    if (positionIsActive(bug->target)) {
        if (gameFlags & SplitScreen)
            total = 2;
        v[0].z = v[1].z = v[2].z = v[3].z = 0;
        for (screen = 0; screen < total; ++screen) {
            center = ApiVector4(0, 0, 0, 1);
            effectView(screen, &view);
            apiInverse(&world, 0, &view);
            world.rows[3].x = FLOAT_COMPONENT(bug->position.x);
            world.rows[3].y = -bug->position.y;
            world.rows[3].z = FLOAT_COMPONENT(bug->position.z);
            world.rows[3].w = 1;
            v[0].x = -10;
            v[0].y = -10;
            v[1].x = 10;
            v[1].y = -10;
            v[2].x = -10;
            v[2].y = 10;
            v[3].x = 10;
            v[3].y = 10;
            FIREFLY_UV(0);
            FIREFLY_UV(1);
            FIREFLY_UV(2);
            FIREFLY_UV(3);
            v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)(bug->frame * 40) << 24) | 0x324b9b;
            apiTransform4(&center, &center, &world);
            apiTransform4(&center, &center, &view);
            if (rejectEffect(screen, center))
                continue;
            SUBMIT_FIREFLY(screen);
        }
    }
}

#undef FIREFLY_UV

void renderFireflyGlow(FireflyGlow *glow, int screen)
{
    ApiMatrix world, view;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = FLOAT_COMPONENT(glow->center.x);
    world.rows[3].y = -glow->center.y;
    world.rows[3].z = FLOAT_COMPONENT(glow->center.z);
    world.rows[3].w = 1;
    v[0].x = -60;
    v[0].y = -60;
    v[1].x = 60;
    v[1].y = -60;
    v[2].x = -60;
    v[2].y = 60;
    v[3].x = 60;
    v[3].y = 60;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[1].u = 64.5f / 256.0f;
    v[2].u = v[3].u = 95.5f / 256.0f;
    v[0].v = v[2].v = 0.5f / 256.0f;
    v[1].v = v[3].v = 31.5f / 256.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x404a6070;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(screen, center))
        return;
    SUBMIT_FIREFLY(screen);
}


void drawFireflyGlow(void *task)
{
    FireflyGlow *glow = (FireflyGlow *)task;
    int total = 1;
    int screen;
    if (positionIsActive(&glow->center)) {
        if (gameFlags & SplitScreen)
            total = 2;
        for (screen = 0; screen < total; ++screen)
            renderFireflyGlow(glow, screen);
    }
}
void drawGroupFirefly(void *data)
{
    GroupFirefly *bug = (GroupFirefly *)data;
    FireflyGroup *cloud = bug->group;
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    if (!bug->phase)
        return;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    center = ApiVector4(0, 0, 0, 1);
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = FLOAT_COMPONENT(bug->position.x);
    world.rows[3].y = -bug->position.y;
    world.rows[3].z = FLOAT_COMPONENT(bug->position.z);
    world.rows[3].w = 1;
    v[0].x = -8;
    v[0].y = -8;
    v[1].x = 8;
    v[1].y = -8;
    v[2].x = -8;
    v[2].y = 8;
    v[3].x = 8;
    v[3].y = 8;
    v[0].u = v[2].u = 128.5f / 256;
    v[1].u = v[3].u = 255.5f / 256;
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 255.5f / 256;
    if (cloud->color < 0)
        v[0].color = ((unsigned)bug->brightness * 2 << 24) | 0x324b9b;
    else if (cloud->color > 0)
        v[0].color = ((unsigned)bug->brightness * 2 << 24) | 0x9b4b64;
    else
        v[0].color = ((unsigned)bug->brightness * 2 << 24) | 0x9b9b32;
    v[1].color = v[2].color = v[3].color = v[0].color;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(0, center))
        return;
    SUBMIT_FIREFLY(0);
}

#undef SUBMIT_FIREFLY
