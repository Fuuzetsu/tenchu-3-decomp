#include "effect_render.h"
#include "effect_vertices.h"
#include "paired_effect.h"
#include "screen.h"

void drawDirectionalEffect(int id, float strength, Vec4 *position, int fromCamera);

#define DRAW_LAYER(depth, texture) \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawOverlayQuad)); \
    appendEffectFloat(depth); \
    appendEffectWord(texture); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

#define TURN_LAYER(yaw) \
    x = sine(yaw) * 128 / 256 * 280 - cosine(yaw) * 128 / 256 * 280; \
    z = cosine(yaw) * 128 / 256 * 280 + sine(yaw) * 128 / 256 * 280; \
    v[0].x = FLOAT_COMPONENT(x); \
    v[0].z = FLOAT_COMPONENT(z); \
    v[1].x = -z; \
    v[1].z = FLOAT_COMPONENT(x); \
    v[2].x = FLOAT_COMPONENT(z); \
    v[2].z = -x; \
    v[3].x = -x; \
    v[3].z = -z; \
    DRAW_LAYER(1, 8)

void drawKaguraWolfEffect(void *data)
{
    KaguraWolfEffect *mist = (KaguraWolfEffect *)data;
    if ((stageSignals & EndStage) || !stageActors.jointSceneActive) {
        destroyTask(mist);
        return;
    }
    if (mist->glowTime) {
        ApiMatrix world, camera;
        TexturedPoint v[4];
        effectView(0, &camera);
        apiIdentity(&world);
        world.rows[3].x = FLOAT_COMPONENT(mist->glow.x);
        world.rows[3].y = -mist->glow.y;
        world.rows[3].z = FLOAT_COMPONENT(mist->glow.z);
        v[0].x = v[2].x = -87.5f;
        v[1].x = v[3].x = 87.5f;
        v[0].z = v[1].z = -87.5f;
        v[2].z = v[3].z = 87.5f;
        v[0].y = v[1].y = v[2].y = v[3].y = 0;
        v[0].u = v[2].u = 225.5f / 256;
        v[1].u = v[3].u = 255.5f / 256;
        v[0].v = v[1].v = 65.5f / 256;
        v[2].v = v[3].v = 95.5f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            ((mist->color >> 2) & 0xff000000) | ((mist->color & 255) << 16) |
            (mist->color & 0xff00) | ((mist->color & 0xff0000) >> 16);
        DRAW_LAYER(0, 6);
        v[0].u = v[2].u = 192.5f / 256;
        v[1].u = v[3].u = 255.5f / 256;
        v[0].v = v[1].v = 128.5f / 256;
        v[2].v = v[3].v = 191.5f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = 0x20404080;
        float x, z;
        TURN_LAYER(mist->angle);
        TURN_LAYER(mist->secondAngle);
    }
    renderKaguraMist(mist);
    if (mist->glowTime)
        drawDirectionalEffect(9, mist->glowTime < 120 ? mist->glowTime * (1.0f / 120) : 1.0f, &mist->glow, 1);
}
