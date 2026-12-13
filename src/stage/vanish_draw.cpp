#include "cut_quad.h"
#include "screen.h"
#include "vanish.h"
#include "view.h"

void drawDeathSmoke(DeathAura *effect, JointCloud *layer, int index)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (effect->remaining[index])
            renderDeathSmoke(effect, layer, index, i);
    }
}

#define DEATH_AURA
void renderDeathSmoke(DeathAura *effect, JointCloud *layer, int index, int screen)
#include "vanish_particles.inl"

void drawDeathBeam(DeathAura *effect, DeathBeam *beam)
{
    int count = 1, i;
    if (!beam->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderDeathBeam(effect, beam, i);
}

void renderDeathBeam(DeathAura *effect, DeathBeam *beam, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    if (!beam->phase)
        return;
    if (!beam->timer)
        return;
    effectView(screen, &view);
    apiIdentity(&world);
    v[0].x = beam->top.x - beam->width;
    v[1].x = beam->top.x + beam->width;
    v[2].x = beam->bottom.x - beam->width;
    v[3].x = beam->bottom.x + beam->width;
    v[0].y = -beam->top.y;
    v[1].y = -beam->top.y;
    v[2].y = -beam->bottom.y;
    v[3].y = -beam->bottom.y;
    v[0].z = FLOAT_COMPONENT(beam->top.z);
    v[1].z = FLOAT_COMPONENT(beam->top.z);
    v[2].z = FLOAT_COMPONENT(beam->bottom.z);
    v[3].z = FLOAT_COMPONENT(beam->bottom.z);
    point = ApiVector4(0, 0, 0, 1);
    for (int i = 0; i < 4; ++i) {
        point.x += v[i].x;
        point.y += v[i].y;
        point.z += v[i].z;
    }
    point /= 4;
    point.w = 1;
    v[0].u = v[2].u = 160.5f / 256;
    v[1].u = v[3].u = 191.5f / 256;
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(beam->alpha) << 24) | 0x808080;
    QUEUE_EFFECT_QUAD(screen, world, view, point, v, drawTextureQuad<InverseSourceAlpha>, 8, return);
}

void drawVanishSmoke(Vanish *effect, JointCloud *layer, int index)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (effect->remaining[index])
            renderVanishSmoke(effect, layer, index, i);
    }
}

void renderVanishSmoke(Vanish *effect, JointCloud *layer, int index, int screen)
#include "vanish_particles.inl"

void drawVanishEmbers(Vanish *effect, VanishEmbers *layer, int index)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (effect->remaining[index])
            renderVanishEmbers(effect, layer, i);
    }
}

#define VANISH_EMBERS
void renderVanishEmbers(Vanish *effect, VanishEmbers *layer, int screen)
#include "vanish_particles.inl"
