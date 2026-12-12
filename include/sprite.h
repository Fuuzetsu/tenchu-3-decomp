#pragma once

#include "draw_packets.h"

struct SpriteLayout {
    int x, y, depth;
    short u, v, width, height;
    int texture;
    unsigned rgba, flags;
};

struct SpriteTile {
    short u, v, right, bottom;
    short x, y, texture;
    unsigned short depth;
};

struct SpriteRegion {
    short u, v, width, height, texture;
};

struct SpritePlacement {
    short x, y, width, height, depth;
};

void buildSpriteTiles(SpritePacket *out, const SpriteTile *tiles, int count);
void buildRegionSprite(SpritePacket *sprite, const SpriteRegion *region, const SpritePlacement *dest);
void buildSprite(SpritePacket *sprite, const SpriteLayout *layout);
