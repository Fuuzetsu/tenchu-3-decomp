#include "result_task.h"
#include "reward_sprites.h"
#include "audio.h"
#include "packet_api.h"
#include "settings.h"

#define PREPARE_ITEM() \
    tile->rgba = 0x80808080; \
    tile->flags = EnableBlend; \
    tile->texture = 3; \
    prepareSprite(tile, 2)

#define APPEND_COUNT(xPos, digit) \
    tile = &line->sprites[line->spriteCount++]; \
    tile->corners[0].x = (line->itemIndex * 42 + (xPos) + 1728) << 4; \
    tile->corners[0].y = (((line->step * 64 + 72) >> 1) + 1936) << 4; \
    tile->corners[1].x = tile->corners[0].x + (16 << 4); \
    tile->corners[1].y = tile->corners[0].y + (16 << 3); \
    tile->corners[0].z = 0xfffe00; \
    ITEM_COUNT_U(tile, digit); \
    ITEM_COUNT_V(tile); \
    PREPARE_ITEM()

void showRewardLine(void *data)
{
    RewardDisplay *line = (RewardDisplay *)data;
    int k;
    SpritePacket *tile;
    Reward *item;
    switch (line->phase) {
    case 0:
        line->spriteCount = 0;
        tile = &line->sprites[line->spriteCount++];
        buildSprite(tile, &rewardLabels[line->step == 7 && releaseLanguage == German ? 12 : line->step]);
        prepareSprite(tile, 2);
        playChannelEffect(52, 1, 0x3fff, 0x3fff);
        line->delay = rewardCues[line->step].duration;
        ++line->phase;
    case 1:
        if (--line->delay <= 0 || line->screen->skip) {
            switch (rewardCues[line->step].line) {
            case RewardHeader:
                line->screen->ready = 1;
                line->phase = 5;
                break;
            case RefillItems:
                line->items = line->screen->supplies;
                line->label = 8;
                ++line->phase;
                break;
            case NewItems:
                line->items = line->screen->extras;
                line->label = 9;
                ++line->phase;
                break;
            case BonusItems:
                line->items = line->screen->bonuses;
                line->label = 10;
                ++line->phase;
                break;
            case MasterItem:
                line->phase = 10;
            }
        }
        break;
    case 2:
        tile = &line->sprites[line->spriteCount++];
        buildSprite(tile, &rewardLabels[line->label]);
        prepareSprite(tile, 2);
        line->itemIndex = 0;
        ++line->phase;
    case 3:
        for (;;) {
            item = &line->items[line->itemIndex];
            if (line->itemIndex >= 13 || !item->item) {
                line->delay = 30;
                line->phase = 5;
                break;
            }
            tile = &line->sprites[line->spriteCount++];
            PLACE_ITEM_ICON(tile, line->itemIndex * 42 + 48, line->step * 64 + 56, item->item);
            PREPARE_ITEM();
            if (item->count >= 10) {
                APPEND_COUNT(62, item->count / 10);
            }
            APPEND_COUNT(78, item->count % 10);
            ++line->itemIndex;
            if (!line->screen->skip) {
                playChannelEffect(21, 1, 0x3fff, 0x3fff);
                line->delay = 5;
                ++line->phase;
                break;
            }
        }
        if (line->phase == 5)
            break;
    case 4:
        if (--line->delay <= 0)
            --line->phase;
        break;
    case 5:
        if (--line->delay <= 0) {
            line->screen->ready = 1;
            ++line->phase;
        }
        break;
    case 10:
        tile = &line->sprites[line->spriteCount++];
        buildSprite(tile, &rewardLabels[11]);
        prepareSprite(tile, 2);
        tile = &line->sprites[line->spriteCount++];
        PLACE_ITEM_ICON(tile, 84, 330, line->screen->masterItem);
        PREPARE_ITEM();
        for (k = 0; k < 2; ++k) {
            tile = &line->sprites[line->spriteCount++];
            buildSprite(tile, &masterItemLabels[line->screen->masterItem][k]);
            prepareSprite(tile, 2);
        }
        playChannelEffect(21, 1, 0x3fff, 0x3fff);
        line->delay = 30;
        line->phase = 5;
    }

    if (*line->screen->choice) {
        destroyTask(line);
        return;
    }
    SELECT_REWARD_PAGES(line->screen, k);
    packetCursor = resetPacketBlend(packetCursor);
    for (k = 0; k < line->spriteCount; ++k) {
        tile = &line->sprites[k];
        SHOW_REWARD_TILE(tile);
    }
    packetCursor = packetState(packetCursor, 1);
}
