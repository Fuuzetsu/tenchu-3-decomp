#include "sprite.h"

void buildSpriteTiles(SpritePacket *out, const SpriteTile *tiles, int count)
{
    SpritePacket *sprite = out;
    int i;
    for (i = 0; i < count; ++i) {
        sprite->uv[0].u = (tiles[i].u << 4) + 8;
        sprite->uv[0].v = (tiles[i].v << 4) + 8;
        sprite->uv[1].u = (tiles[i].right << 4) + 8;
        sprite->uv[1].v = (tiles[i].bottom << 4) + 8;
        sprite->corners[0].x = (tiles[i].x + 1728) << 4;
        sprite->corners[0].y = (tiles[i].y / 2 + 1936) << 4;
        sprite->corners[1].x = sprite->corners[0].x + (sprite->uv[1].u - sprite->uv[0].u + 16);
        sprite->corners[1].y = sprite->corners[0].y + (sprite->uv[1].v - sprite->uv[0].v + 16) / 2;
        sprite->texture = tiles[i].texture;
        sprite->flags = 0;
        sprite->rgba = 0x80808080;
        sprite->corners[0].z = tiles[i].depth << 4;
        sprite->corners[1].z = sprite->corners[0].z;
        sprite->corners[0].w = 1.0f;
        sprite->corners[1].w = 1.0f;
        sprite->width = 0;
        sprite->height = 0;
        sprite->unknown3c = 0;
        prepareSprite(sprite, 2);
        ++sprite;
    }
}

void buildRegionSprite(SpritePacket *sprite, const SpriteRegion *region, const SpritePlacement *dest)
{
    sprite->uv[0].u = (region->u << 4) + 8;
    sprite->uv[0].v = (region->v << 4) + 8;
    sprite->uv[1].u = sprite->uv[0].u + ((region->width - 1) << 4);
    sprite->uv[1].v = sprite->uv[0].v + ((region->height - 1) << 4);
    sprite->corners[0].x = (dest->x + 1728) << 4;
    sprite->corners[0].y = (dest->y / 2 + 1936) << 4;
    sprite->corners[1].x = ((dest->x + dest->width + 1728 - 1) << 4) + 8;
    sprite->corners[1].y = (((dest->y + dest->height) / 2 + 1936) << 4) + 8;
    sprite->texture = region->texture;
    sprite->rgba = 0x80808080;
    sprite->flags = 0;
    sprite->corners[0].z = dest->depth << 4;
    sprite->corners[1].z = sprite->corners[0].z;
    sprite->corners[0].w = 1.0f;
    sprite->corners[1].w = 1.0f;
    prepareSprite(sprite, 2);
}

void buildSprite(SpritePacket *sprite, const SpriteLayout *layout)
{
    sprite->corners[0].x = (layout->x + 1728) << 4;
    sprite->corners[0].y = ((layout->y >> 1) + 1936) << 4;
    sprite->corners[1].x = sprite->corners[0].x + (layout->width << 4);
    sprite->corners[1].y = sprite->corners[0].y + ((layout->height >> 1) << 4);
    sprite->corners[0].z = layout->depth;
    sprite->uv[0].u = layout->u << 4;
    sprite->uv[0].v = layout->v << 4;
    sprite->uv[1].u = (layout->u + layout->width) << 4;
    sprite->uv[1].v = (layout->v + layout->height) << 4;
    sprite->rgba = layout->rgba;
    sprite->flags = layout->flags;
    sprite->texture = layout->texture;
    sprite->width = layout->width << 4;
    sprite->height = (layout->height >> 1) << 4;
}
