#include "character_menu.h"
#include "draw_queue.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "linkage.h"

struct ShadowRegion {
    SpriteRegion tile;
    short unused[3];
};

DATA_SECTION ShadowRegion shadowRegions[2] = {
    {{0, 100, 128, 156, 232}},
    {{128, 100, 128, 156, 232}}
};
DATA_SECTION SpritePlacement leftShadow = {-32, -96, 384, 576, 1425};
DATA_SECTION SpritePlacement rightShadow = {288, -96, 384, 576, 1425};
DATA_SECTION ShadowSize shadowSizes[2] = {
    {116, 480, 384, 576, 0x34676b74, 1, 0},
    {480, 480, 384, 576, 0x34676b76, 1, 0}
};

SelectionShadow *startSelectionShadow(CharacterMenu *menu, int index)
{
    SelectionShadow *task = (SelectionShadow *)createTask(drawSelectionShadow, 2048,
                                                         sizeof(SelectionShadow), "kage");
    task->phase = 0;
    task->menu = menu;
    task->index = index;
    task->frame = 0;
    return task;
}

#define SHADOW_VERTEX(p)                        \
    appendEffectPosition((p).x, (p).y, (p).z);  \
    appendEffectFloat(1);                       \
    appendEffectWord((p).color);                \
    appendEffectUV((p).u, (p).v)

void drawSelectionShadow(void *data)
{
    SelectionShadow *current = (SelectionShadow *)data;
    CharacterMenu *menu = current->menu;
    if (menu->closing) {
        destroyTask(current);
        return;
    }
    int i;
    switch (current->phase) {
    case 0:
        for (i = 0; i < 2; ++i)
            initSelectionShadow(current, i);
        ++current->phase;
        break;
    }

    for (i = 0; i < 2; ++i) {
        ShadowSize *parameters = &current->sizes[i];
        SpritePacket *sprite = &current->sprites[i];
        int width, scaledHeight;
        if (current->frame & 1) {
            parameters->target = (randomUnit() - 0.5f) * 0.1f + 1;
            parameters->scale += (parameters->target - parameters->scale) / 2;
        } else {
            parameters->scale = parameters->target;
        }
        menu->lightScale = parameters->scale;
        width = (int)(parameters->width * parameters->scale);
        scaledHeight = (int)(parameters->height * parameters->scale);
        struct Bounds : SpritePlacement { short unused[3]; } bounds;
        bounds.x = parameters->center - width / 2;
        bounds.y = parameters->bottom - scaledHeight;
        bounds.width = width;
        bounds.height = scaledHeight;
        bounds.depth = 0xff5;
        SpriteRegion *source = &shadowRegions[i].tile;
        buildRegionSprite(sprite, source, &bounds);
        sprite->flags = EnableBlend;
        sprite->rgba = 0xd0766b67;
    }

    if (menu->visible & ShowShadow) {
        SpritePacket *selected;
        switch (menu->cursor) {
        default:
            selected = &current->sprites[0];
            break;
        case 2:
            selected = &current->sprites[1];
            break;
        case 1:
            selected = 0;
            break;
        }
        if (selected) {
            ApiMatrix world;
            struct { float v1, v0, u1, u0, bottom, top, right, left; } box;
            TexturedPoint corners[4];
            apiIdentity(&world);
            box.left = (selected->corners[0].x >> 4) - 1728.0f;
            box.right = (selected->corners[1].x >> 4) - 1728.0f;
            box.top = ((selected->corners[0].y >> 4) - 1936) * 2.0f;
            box.bottom = ((selected->corners[1].y >> 4) - 1936) * 2.0f;
            box.u0 = selected->uv[0].u / 4096.0f;
            box.u1 = selected->uv[1].u / 4096.0f;
            box.v0 = selected->uv[0].v / 4096.0f;
            box.v1 = selected->uv[1].v / 4096.0f;
            corners[0].x = corners[2].x = box.left;
            corners[1].x = corners[3].x = box.right;
            corners[0].y = corners[1].y = box.top;
            corners[2].y = corners[3].y = box.bottom;
            corners[0].z = corners[1].z = corners[2].z = corners[3].z = selected->corners[0].z / 65535.0f;
            corners[0].color = corners[1].color = corners[2].color = corners[3].color = selected->rgba;
            corners[0].u = corners[2].u = box.u0;
            corners[1].u = corners[3].u = box.u1;
            corners[0].v = corners[1].v = box.v0;
            corners[2].v = corners[3].v = box.v1;
            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS(subtractTextureQuad));
            appendEffectFloat(0);
            appendEffectWord(selected->texture);
            appendEffectWord(TextureFormat);
            appendEffectWord(sizeof(TextureVertex));
            appendEffectMatrix(&world);
            APPEND_QUAD(corners, SHADOW_VERTEX);
            endEffect();
        }
    }
    ++current->frame;
}

void initSelectionShadow(SelectionShadow *task, int side)
{
    ShadowSize *dest = &task->sizes[side];
    ShadowSize *initial = &shadowSizes[side];
    dest->center = initial->center;
    dest->bottom = initial->bottom;
    dest->width = initial->width;
    dest->height = initial->height;
    dest->tint = initial->tint;
    dest->scale = initial->scale;
    dest->target = initial->scale;
}
