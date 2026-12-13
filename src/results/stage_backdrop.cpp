#include "result_task.h"
#include "fade.h"
#include "packet_api.h"
#include "reward_sprites.h"

void showStageBackdrop(void *data)
{
    ResultBackdrop *backdrop = (ResultBackdrop *)data;
    int index;
    SpritePacket *sprite;
    int red;
    SpriteLayout *entry;
    if (*backdrop->choice) {
        destroyTask(backdrop);
        return;
    }

    switch (backdrop->phase) {
    case 0:
        backdrop->backgroundX = 640 << 4;
        backdrop->portraitX = 640 << 4;
        backdrop->intensity = 0;
        backdrop->portraitIntensity = 0;
        ++backdrop->phase;
    case 1:
        if (backdrop->screen->skip) {
            backdrop->portraitX = 0;
            backdrop->phase = 3;
            break;
        }
        backdrop->intensity += 0xc000;
        if (backdrop->intensity > 0x800000) {
            backdrop->intensity = 0x800000;
            backdrop->delay = 170;
            ++backdrop->phase;
        }
        break;
    case 2:
        if (backdrop->screen->skip) {
            backdrop->portraitX = 0;
            backdrop->phase = 3;
            break;
        }
        if (--backdrop->delay < 0)
            ++backdrop->phase;
        break;
    case 3:
        if (backdrop->screen->skip)
            backdrop->portraitX = 0;
        backdrop->portraitX -= 50 << 4;
        if (backdrop->portraitX < 0) {
            backdrop->backgroundX = 0;
            backdrop->portraitX = 0;
            backdrop->intensity = 0x800000;
            backdrop->portraitIntensity = 0x800000;
            startFade(20, FromWhite);
            ++backdrop->phase;
        }
        break;
    }
    backdrop->backgroundX -= 29;
    if (backdrop->backgroundX < 0)
        backdrop->backgroundX = 0;
    for (index = 6; index <= 18; ++index)
        selectResultTexture(backdrop->screen->slots[index], 0);

    packetCursor = resetPacketBlend(packetCursor);
    sprite = backdrop->sprites;
    entry = stageBackdrop;
    for (index = 0; index < 10; ++index) {
        buildSprite(sprite, entry);
        sprite->corners[0].x -= backdrop->backgroundX;
        sprite->corners[1].x -= backdrop->backgroundX;
        red = backdrop->intensity & 0xff0000;
        sprite->rgba = 0x80000000 | red | (red >> 8) | (red >> 16);
        prepareSprite(sprite, 2);
        SHOW_REWARD_TILE(sprite);
        ++sprite;
        ++entry;
    }
    for (index = 0; index < 6; ++index) {
        buildSprite(sprite, entry);
        sprite->corners[0].x += backdrop->portraitX;
        sprite->corners[1].x += backdrop->portraitX;
        red = backdrop->portraitIntensity & 0xff0000;
        sprite->rgba = 0x80000000 | red | (red >> 8) | (red >> 16);
        prepareSprite(sprite, 2);
        SHOW_REWARD_TILE(sprite);
        ++sprite;
        ++entry;
    }
    packetCursor = packetState(packetCursor, 0);
}
