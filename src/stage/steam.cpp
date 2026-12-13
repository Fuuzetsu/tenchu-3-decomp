#include "cut_quad.h"
#include "lava.h"
#include "screen.h"
#include "stage.h"
#include "wind.h"

Steam *createSteam(const Vec4 *center, const Vec4 *direction, short life)
{
    Steam *current = (Steam *)createTask(updateSteam, 23000, sizeof(Steam), "Steam");
    int i;
    if (current) {
        current->alternate = drawSteam;
        current->group = 17;
        copyVector(&current->center, center);
        copyVector(&current->direction, direction);
        current->life = life;
        for (i = 0; i < 40; ++i)
            current->phase[i] = 0;
        current->color = 0x131515;
    }
    return current;
}

Steam *createWideSteam(const Vec4 *center, const Vec4 *direction, short life)
{
    Steam *current = (Steam *)createTask(updateWideSteam, 23000, sizeof(Steam), "Stea2");
    int i;
    if (current) {
        current->alternate = drawSteam;
        current->group = 17;
        copyVector(&current->center, center);
        copyVector(&current->direction, direction);
        current->life = life;
        for (i = 0; i < 40; ++i)
            current->phase[i] = 0;
        current->color = 0x131515;
    }
    return current;
}

void updateSteam(void *data)
{
    enum { spread = 10, base = 10, variance = 10, growth = 2 };
#include "steam_motion.inl"
}

void updateWideSteam(void *data)
{
    enum { spread = 50, base = 30, variance = 20, growth = 1 };
#include "steam_motion.inl"
}

void drawSteam(void *data)
{
    Steam *current = (Steam *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderSteam(current, i);
}

void renderSteam(Steam *effect, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (int i = 0; i < 40; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
#include "steam_quad.inl"
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(effect->alpha[i]) << 24) | (effect->color & 0xffffff);
        point = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(screen, world, view, point, v, drawTextureQuad<BlendOne>, 6, continue);
    }
}
