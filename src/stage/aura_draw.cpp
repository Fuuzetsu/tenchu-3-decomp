#include "enemy_aura.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"

extern int effectViewIndex;

void drawAuraGlow(Aura *emitter, AuraLayer *effect, int joint)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderAuraGlow(emitter, effect, joint, screen);
}

void drawAuraMist(Aura *emitter, AuraLayer *effect, int joint)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderAuraMist(emitter, effect, joint, screen);
}

void renderAuraGlow(Aura *emitter, AuraLayer *effect, int joint, int screen)
#include "aura_layer_draw.inl"

#define AURA_MIST
void renderAuraMist(Aura *emitter, AuraLayer *effect, int joint, int screen)
#include "aura_layer_draw.inl"
#undef AURA_MIST

void drawAuraArcs(Aura *emitter, AuraArcs *arcs)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderAuraArcs(emitter, arcs);
        renderAuraNodes(emitter, arcs, screen);
    }
}

void drawAuraBurst(Aura *emitter, AuraBurst *burst)
{
    int numScreens = 1, screen;
    if (!burst->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderAuraBurst(emitter, burst);
    }
}

void renderAuraNodes(Aura *emitter, AuraArcs *arcs, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    int i, j;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 224.5f / 256;
    v[1].u = v[3].u = 255.5f / 256;
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color =
        0x08000000 | ((emitter->color & 0xff) << 16) | (emitter->color & 0xff00) |
        ((emitter->color & 0xff0000) >> 16);
    for (i = 0; i < 3; ++i) {
        if (!arcs->phase[i])
            continue;
        for (j = 0; j < 7; ++j) {
            point = ApiVector4(0, 0, 0, 1);
            world.rows[3].x = FLOAT_COMPONENT(arcs->points[i][j].x);
            world.rows[3].y = -arcs->points[i][j].y;
            world.rows[3].z = FLOAT_COMPONENT(arcs->points[i][j].z);
            v[0].x = -30;
            v[0].y = -30;
            v[1].x = 30;
            v[1].y = -30;
            v[2].x = -30;
            v[2].y = 30;
            v[3].x = 30;
            v[3].y = 30;
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            if (rejectEffect(screen, point))
                continue;
            beginEffect(screen);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            appendEffectFloat(point.z);
            appendEffectWord(0);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_QUAD(v, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
}
