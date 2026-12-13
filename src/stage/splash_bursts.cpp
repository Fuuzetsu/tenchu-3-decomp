#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"
#include "stage_splash.h"
#include "tracked_effects.h"
#include "water_billboard.h"

void initSplashBursts(void *data)
{
    Stage4Splash *current = (Stage4Splash *)data;
    int i;
    for (i = 0; i < 3; ++i)
        current->bursts[i].life = 0;
}

void updateSplashBursts(void *data)
{
    Stage4Splash *current = (Stage4Splash *)data;
    int burst, i, choice;
    for (burst = 0; burst < 3; ++burst) {
        if (!current->bursts[burst].life) {
            current->bursts[burst].life = 240;
            choice = randomBelow(12);
            for (i = 0; i < 8; ++i) {
                copyVector(&current->bursts[burst].position[i], &stage4BurstPositions[choice]);
                current->bursts[burst].level = current->bursts[burst].position[i].y;
                current->bursts[burst].velocity[i].x = randomBelow(6) + -3.0f;
                current->bursts[burst].velocity[i].z = randomBelow(6) + -3.0f;
                current->bursts[burst].velocity[i].y = -10.0f - randomBelow(20);
                current->bursts[burst].velocity[i].w = 1;
                current->bursts[burst].size[i] = randomBelow(6) * 10.0f + 20;
                current->bursts[burst].tile[i] = (unsigned char)randomBelow(4);
                current->bursts[burst].surfaceLife[i] = -1;
            }
        } else {
            for (i = 0; i < 8; ++i) {
                current->bursts[burst].velocity[i].y += 0.4f;
                addVector(&current->bursts[burst].position[i], &current->bursts[burst].position[i],
                          &current->bursts[burst].velocity[i]);
                current->bursts[burst].size[i] += 3;
                if (current->bursts[burst].position[i].y >= current->bursts[burst].level - current->bursts[burst].size[i]) {
                    if (current->bursts[burst].surfaceLife[i] < 0)
                        current->bursts[burst].surfaceLife[i] = 120;
                    else if (current->bursts[burst].surfaceLife[i] > 0)
                        --current->bursts[burst].surfaceLife[i];
                }
            }
        }
        --current->bursts[burst].life;
    }
}

void drawSplashBursts(void *data)
{
    if (!(gameFlags & SplitScreen)) {
        effectViewIndex = 0;
        renderSplashBursts(data);
    } else {
        effectViewIndex = 0;
        renderSplashBursts(data);
        effectViewIndex = 1;
        renderSplashBursts(data);
    }
}

#define SUBMIT_BURST() \
    beginEffect(effectViewIndex); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
    appendEffectFloat(point.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

void renderSplashBursts(void *data)
{
    Stage4Splash *current = (Stage4Splash *)data;
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 207.5f / 256;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 8; ++j) {
            point = ApiVector4(0, 0, 0, 1);
            world.rows[3].x = FLOAT_COMPONENT(current->bursts[i].position[j].x);
            world.rows[3].y = -current->bursts[i].position[j].y;
            world.rows[3].z = FLOAT_COMPONENT(current->bursts[i].position[j].z);
            v[0].u = v[2].u = (current->bursts[i].tile[j] * 48 + 64.5f) / 256;
            v[1].u = v[3].u = (current->bursts[i].tile[j] * 48 + 111.5f) / 256;
            WATER_SQUARE(current->bursts[i].size[j]);
            v[0].color = v[1].color = v[2].color = v[3].color = 0x80202020;
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            SUBMIT_BURST();
            if (current->bursts[i].surfaceLife[j] > 0) {
                v[0].x = -current->bursts[i].size[j];
                v[0].y = -current->bursts[i].level;
                v[0].z = -current->bursts[i].size[j];
                v[1].x = FLOAT_COMPONENT(current->bursts[i].size[j]);
                v[1].y = -current->bursts[i].level;
                v[1].z = -current->bursts[i].size[j];
                v[2].x = -current->bursts[i].size[j];
                v[2].y = -current->bursts[i].level;
                v[2].z = FLOAT_COMPONENT(current->bursts[i].size[j]);
                v[3].x = FLOAT_COMPONENT(current->bursts[i].size[j]);
                v[3].y = -current->bursts[i].level;
                v[3].z = FLOAT_COMPONENT(current->bursts[i].size[j]);
                v[0].color = v[1].color = v[2].color = v[3].color =
                    (unsigned(current->bursts[i].surfaceLife[j]) << 24) | 0x202020;
                SUBMIT_BURST();
            }
        }
    }
}
