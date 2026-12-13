#include "game_state.h"
#include "snowfall.h"
#include "sphere_billboard.h"

void drawSnowflakes(Snowfall *snow, Snowflakes *layer)
{
    renderSnowflakes(snow, layer);
}

void renderSnowflakes(Snowfall *snow, Snowflakes *layer)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint corners[4];
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].v = corners[1].v = 64.5f / 256;
    corners[2].v = corners[3].v = 71.5f / 256;
    for (int i = 0; i < 120; ++i) {
        if (!layer->phase[i])
            continue;
        if (snowRegion(&layer->position[i]))
            continue;
        point = ApiVector4(0, 0, 0, 1);
        GLOW_CENTER(layer->position[i]);
        GLOW_SIZE(layer->size[i]);
        corners[0].u = corners[2].u = (layer->tile[i] / 2 * 8 + 128.5f) / 256;
        corners[1].u = corners[3].u = corners[0].u + 7.0f / 256;
        GLOW_COLOR((unsigned(layer->alpha[i] * 3) << 24) | 0x808080);
        SUBMIT_CUT_QUAD(world, camera, point, corners, BlendOne, 4);
    }
}

void drawSnowMist(Snowfall *snow, SnowMist *layer)
{
    renderSnowMist(snow, layer);
}

void renderSnowMist(Snowfall *snow, SnowMist *layer)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint corners[4];
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].u = corners[2].u = 0.5f / 256;
    corners[1].u = corners[3].u = 63.5f / 256;
    corners[0].v = corners[1].v = 192.5f / 256;
    corners[2].v = corners[3].v = 255.5f / 256;
    for (int i = 0; i < 20; ++i) {
        if (!layer->phase[i])
            continue;
        if (snowRegion(&layer->position[i]))
            continue;
        point = ApiVector4(0, 0, 0, 1);
        GLOW_CENTER(layer->position[i]);
        corners[0].x = -layer->size[i];
        corners[0].y = 0;
        corners[1].x = 0;
        corners[1].y = -layer->size[i];
        corners[2].x = 0;
        corners[2].y = FLOAT_COMPONENT(layer->size[i]);
        corners[3].x = FLOAT_COMPONENT(layer->size[i]);
        corners[3].y = 0;
        GLOW_COLOR((unsigned(layer->alpha[i] * 2) << 24) | 0x808080);
        SUBMIT_CUT_QUAD(world, camera, point, corners, BlendOne, 4);
    }
}

void drawSnowPoints(Snowfall *snow, SnowPoints *layer)
{
    renderSnowPoints(snow, layer);
}

void renderSnowPoints(Snowfall *snow, SnowPoints *layer)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    int k, pointCount;
    effectView(0, &camera);
    apiIdentity(&world);
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<PointList, BlendOne>)));
    appendEffectFloat(0);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    for (k = 0, pointCount = 0; k < 70; ++k) {
        ScreenPoint speck;
        if (!layer->phase[k])
            continue;
        if (snowRegion(&layer->position[k]))
            continue;
        speck.x = FLOAT_COMPONENT(layer->position[k].x);
        speck.y = -layer->position[k].y;
        speck.z = FLOAT_COMPONENT(layer->position[k].z);
        speck.color = (unsigned(layer->alpha[k] * 2) << 24) | 0x808080;
        point.x = FLOAT_COMPONENT(speck.x);
        point.y = FLOAT_COMPONENT(speck.y);
        point.z = FLOAT_COMPONENT(speck.z);
        point.w = 1;
        apiTransform4(&point, &point, &camera);
        if (rejectEffect(0, point))
            continue;
        APPEND_SOLID_VERTEX(speck);
        ++pointCount;
    }
    appendEffectWord(pointCount);
    endEffect();
}

void renderHazeParticles(StageHaze *effect, HazeParticles *layer)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint corners[4];
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].v = corners[1].v = 0.5f / 256;
    corners[2].v = corners[3].v = 31.5f / 256;
    if (missionFlags & 2)
        return;
    for (int i = 0; i < 32; ++i) {
        if (!layer->phase[i])
            continue;
        if (!layer->alpha[i])
            continue;
        if (!layer->timer[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        GLOW_CENTER(layer->position[i]);
        GLOW_SIZE(layer->size[i]);
        corners[0].u = corners[2].u = (layer->tile[i] * 32.0f + 0.5f) / 256;
        corners[1].u = corners[3].u = corners[0].u + 31.0f / 256;
        GLOW_COLOR((unsigned(layer->alpha[i]) << 24) | 0x5a5a6e);
        SUBMIT_CUT_QUAD(world, camera, point, corners, InverseSourceAlpha, 6);
    }
}
