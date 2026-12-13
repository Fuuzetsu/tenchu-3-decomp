#include "result_task.h"
#include "fade.h"
#include "packet_api.h"
#include "projection.h"
#include "reward_sprites.h"

extern SpritePacket *spriteBuffer;

#define SKIP_BACKDROP() \
    if (backdrop->screen->skip) { \
        startFade(10, FromWhite); \
        backdrop->phase = 10; \
        break; \
    }

#define DRAW_LAYER() \
    selectResultTexture(backdrop->screen->textureWords[sprite->texture], 0); \
    packetCursor = resetPacketBlend(packetCursor); \
    SHOW_REWARD_TILE(sprite); \
    packetCursor = packetState(packetCursor, 0)

void showTesshuBackdrop(void *data)
{
    ResultBackdrop *backdrop = (ResultBackdrop *)data;
    int index;
    SpritePacket *sprite;
    int red;
    if (*backdrop->choice) {
        destroyTask(backdrop);
        return;
    }

    switch (backdrop->phase) {
    case 0:
        for (index = 0; index < 3; ++index)
            buildSprite(&backdrop->sprites[index], &tesshuBackdrop[index]);
        sprite = backdrop->sprites;
        sprite->uv[0].u = (268 << 4) + 8;
        sprite->uv[0].v = (135 << 4) + 8;
        sprite->uv[1].u = (308 << 4) + 8;
        sprite->uv[1].v = (162 << 4) + 8;
        backdrop->intensity = 0;
        backdrop->opacity = 0x800000;
        ++backdrop->phase;
    case 1:
        SKIP_BACKDROP();
        backdrop->intensity += 0x11111;
        if (backdrop->intensity >= 0x800000) {
            backdrop->intensity = 0x800000;
            backdrop->speed = 4.0f;
            ++backdrop->phase;
        }
        break;
    case 2:
        SKIP_BACKDROP();
        if (backdrop->sprites[1].corners[0].y > (1936 - 75) << 4)
            backdrop->speed -= 0.051f;
        for (index = 1; index <= 2; ++index) {
            sprite = &backdrop->sprites[index];
            sprite->corners[0].y += fixedCoordinate(backdrop->speed) >> 1;
            sprite->corners[1].y += fixedCoordinate(backdrop->speed) >> 1;
        }
        if (backdrop->sprites[1].corners[0].y >= 1936 << 4) {
            for (index = 1; index <= 2; ++index) {
                sprite = &backdrop->sprites[index];
                buildSprite(sprite, &tesshuBackdrop[index]);
                sprite->corners[0].y += 448 << 3;
                sprite->corners[1].y += 448 << 3;
            }
            backdrop->zoom = 1600;
            backdrop->speed = 0.5f;
            ++backdrop->phase;
        }
        break;
    case 3:
        SKIP_BACKDROP();
        backdrop->opacity -= 0x11111;
        if (backdrop->opacity <= 0)
            backdrop->opacity = 0;
        sprite = backdrop->sprites;
        buildSprite(sprite, tesshuBackdrop);
        sprite->uv[0].u += backdrop->zoom * 268 / 100;
        sprite->uv[0].v += backdrop->zoom * 135 / 100;
        sprite->uv[1].u += backdrop->zoom * -331 / 100;
        sprite->uv[1].v += backdrop->zoom * -285 / 100;
        if (backdrop->zoom < 80)
            backdrop->speed -= 0.0015f;
        backdrop->zoom -= fixedCoordinate(backdrop->speed);
        if (backdrop->zoom <= 0)
            backdrop->phase = 10;
        break;
    case 10:
        buildSprite(backdrop->sprites, tesshuBackdrop);
        backdrop->intensity = 0x800000;
        backdrop->opacity = 0;
        ++backdrop->phase;
        break;
    }

    sprite = spriteBuffer;
    *sprite = backdrop->sprites[0];
    prepareSprite(sprite, 2);
    red = backdrop->intensity & 0xff0000;
    sprite->rgba = 0x80000000 | red | (red >> 8) | (red >> 16);
    DRAW_LAYER();
    for (index = 1; index <= 2; ++index) {
        *sprite = backdrop->sprites[index];
        prepareSprite(sprite, 2);
        red = backdrop->intensity & 0xff0000;
        sprite->rgba = ((backdrop->opacity & 0xff0000) << 8) | red | (red >> 8) | (red >> 16);
        DRAW_LAYER();
    }
}
