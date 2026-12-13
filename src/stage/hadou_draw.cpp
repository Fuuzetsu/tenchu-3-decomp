#include "hadou.h"
#include "sphere_billboard.h"

#define SUBMIT_SHELL() \
    beginEffect(screen); \
    if (outer) \
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
    else \
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>)); \
    appendEffectFloat(point.z); \
    appendEffectWord(6); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(corners, APPEND_WORLD_VERTEX); \
    endEffect()

void renderHadouShell(Hadou *effect, HadouShell *shell, int screen, int outer)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint corners[4];
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    point = ApiVector4(0, 0, 0, 1);
    GLOW_CENTER(effect->center);
    GLOW_SIZE(shell->radius);
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].u = corners[2].u = 0.5f / 256;
    corners[1].u = corners[3].u = 31.5f / 256;
    corners[0].v = corners[1].v = 128.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    if (outer)
        corners[0].color = (unsigned(shell->alpha) << 24) | 0x6e80b2;
    else
        corners[0].color = unsigned(shell->alpha) << 24;
    corners[1].color = corners[2].color = corners[3].color = corners[0].color;
    apiTransform4(&point, &point, &world);
    apiTransform4(&point, &point, &view);
    if (!rejectEffect(screen, point)) {
        SUBMIT_SHELL();
    }
    for (int i = 0; i < 3; ++i) {
        point = ApiVector4(0, 0, 0, 1);
        GLOW_CENTER(shell->center[i]);
        GLOW_SIZE(shell->size[i]);
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(screen, point))
            continue;
        SUBMIT_SHELL();
    }
}
