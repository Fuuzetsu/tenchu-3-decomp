#include "result_task.h"
#include "reward_sprites.h"
#include "audio.h"
#include "character.h"
#include "packet_api.h"
#include "save.h"
#include "settings.h"

extern SpritePacket *spriteBuffer;

#define CARRIED_VALUE(i) \
    (itemLimits[display->screen->carried[i].item].price * display->screen->carried[i].count)

void showResultMoney(void *data)
{
    RewardDisplay *display = (RewardDisplay *)data;
    short amount;
    int row;
    SpritePacket *label;
    int costOfItems;
    short item;
    int j;

    switch (display->phase) {
    case 0:
        for (row = 0; row < 14; ++row) {
            label = &display->sprites[row];
            buildSprite(label, &moneyLabels[row == 5 && releaseLanguage == German ? 14 : row]);
            prepareSprite(label, 2);
        }
        display->step = 0;
        display->itemIndex = 0;
        display->delay = 30;
        display->carriedCount = 0;
        for (row = 0; row < 6; ++row) {
            if (!display->screen->carried[row].item)
                break;
            ++display->carriedCount;
        }
        display->total = 0;
        display->scorePay = display->screen->score < 0 ? 0 : display->screen->score * 2;
        display->itemPay = 0;
        display->pickedUp = missionStats[display->screen->player].collectedFunds;
        display->timePay = 0;
        if (display->screen->time < 30 * 3600)
            display->timePay = 30;
        if (display->screen->time < 29 * 3600)
            display->timePay = 80;
        if (display->screen->time < 26 * 3600)
            display->timePay = 120;
        if (display->screen->time < 23 * 3600)
            display->timePay = 160;
        if (display->screen->time < 21 * 3600)
            display->timePay = 220;
        playChannelEffect(52, 1, 0x3fff, 0x3fff);
        display->nextPhase = display->phase + 1;
        display->phase = 100;
        break;

    case 1:
        display->total += display->scorePay;
        ++display->step;
        display->delay = 30;
        display->nextPhase = display->phase + 1;
        display->phase = 100;
        break;
    case 2:
        ++display->step;
        if (display->carriedCount) {
            display->delay = 20;
            display->nextPhase = display->phase + 1;
        } else {
            display->delay = 30;
            display->nextPhase = display->phase + 2;
        }
        display->phase = 100;
        break;
    case 3:
        costOfItems = CARRIED_VALUE(display->itemIndex);
        display->itemPay += costOfItems;
        display->total += costOfItems;
        ++display->itemIndex;
        if (display->itemIndex < display->carriedCount) {
            display->delay = 10;
            display->nextPhase = display->phase;
        } else {
            display->delay = 30;
            display->nextPhase = display->phase + 1;
        }
        display->phase = 100;
        break;
    case 4:
        display->total += display->pickedUp;
        ++display->step;
        display->delay = 30;
        display->nextPhase = display->phase + 1;
        display->phase = 100;
        break;
    case 5:
        display->total += display->timePay;
        ++display->step;
        display->delay = 30;
        display->nextPhase = display->screen->masterItem ? display->phase + 1 : display->phase + 2;
        display->phase = 100;
        break;
    case 6:
        ++display->step;
        display->delay = 30;
        display->nextPhase = display->phase + 1;
        display->phase = 100;
        break;
    case 7:
        display->screen->ready = 1;
        display->phase = 10;
        break;
    case 100:
        if (--display->delay <= 0)
            display->phase = display->nextPhase;
        break;
    }

    if (display->phase != 10 && display->screen->skip) {
        display->phase = 7;
        display->step = display->screen->masterItem ? 5 : 4;
        display->itemIndex = display->carriedCount;
        display->itemPay = 0;
        for (row = 0; row < display->carriedCount; ++row)
            display->itemPay += CARRIED_VALUE(row);
        display->total = display->scorePay + display->itemPay + display->pickedUp + display->timePay;
    }

    if (*display->screen->choice) {
        display->total += progress.inventory[Tesshu].funds;
        if (display->total > 99999999)
            display->total = 99999999;
        progress.inventory[Tesshu].funds = display->total;
        destroyTask(display);
        return;
    }

    SELECT_REWARD_PAGES(display->screen, row);
    packetCursor = resetPacketBlend(packetCursor);
    for (row = 0; row <= display->step; ++row) {
        switch (row) {
        case 0:
            label = &display->sprites[0];
            SHOW_REWARD_TILE(label);
            break;
        case 1:
            label = &display->sprites[6];
            SHOW_REWARD_TILE(label);
            drawFunds(473, 98, 12, 24, display->total);
            break;
        case 2:
            label = &display->sprites[1];
            SHOW_REWARD_TILE(label);
            if (display->carriedCount) {
                label = spriteBuffer;
                label->rgba = 0x80808080;
                label->flags = EnableBlend;
                packetCursor = clearPacketTexture(packetCursor);
                setPacketTexture(0, 3);
                packetCursor = passPacket(packetCursor, (unsigned)(unsigned long)label);
                for (j = 0; j < display->itemIndex; ++j) {
                    item = display->screen->carried[j].item;
                    if (!item)
                        break;
                    PLACE_ITEM_ICON(label, j * 42 + 48, 156, item);
                    prepareSprite(label, 2);
                    packetCursor = submitSprite(packetCursor, label);

                    amount = display->screen->carried[j].count;
                    label->corners[0].y = ((172 >> 1) + 1936) << 4;
                    label->corners[1].y = label->corners[0].y + (16 << 3);
                    label->corners[0].z = 0xfffe00;
                    ITEM_COUNT_V(label);
                    prepareSprite(label, 2);
                    if (amount >= 10) {
                        label->corners[0].x = (j * 42 + 62 + 1728) << 4;
                        label->corners[1].x = label->corners[0].x + (16 << 4);
                        ITEM_COUNT_U(label, amount / 10);
                        packetCursor = submitSprite(packetCursor, label);
                    }
                    label->corners[0].x = (j * 42 + 78 + 1728) << 4;
                    label->corners[1].x = label->corners[0].x + (16 << 4);
                    ITEM_COUNT_U(label, amount % 10);
                    packetCursor = submitSprite(packetCursor, label);
                }
                finishPackets(packetCursor);
            } else {
                label = &display->sprites[8];
                SHOW_REWARD_TILE(label);
            }
            label = &display->sprites[7];
            SHOW_REWARD_TILE(label);
            drawFunds(473, 124, 12, 24, display->itemPay);
            break;
        case 3:
            label = &display->sprites[9];
            SHOW_REWARD_TILE(label);
            if (display->pickedUp) {
                drawFunds(473, 198, 12, 24, display->pickedUp);
            } else {
                label = &display->sprites[10];
                SHOW_REWARD_TILE(label);
            }
            break;
        case 4:
            label = &display->sprites[11];
            SHOW_REWARD_TILE(label);
            drawFunds(473, 224, 12, 24, display->timePay);
            break;
        case 5:
            for (j = 12; j <= 13; ++j) {
                label = &display->sprites[j];
                SHOW_REWARD_TILE(label);
            }
            label = &display->sprites[2];
            SHOW_REWARD_TILE(label);
            label = spriteBuffer;
            PLACE_ITEM_ICON(label, 84, 330, display->screen->masterItem);
            label->rgba = 0x80808080;
            label->flags = EnableBlend;
            prepareSprite(label, 2);
            packetCursor = clearPacketTexture(packetCursor);
            packetCursor = setPacketTexture(packetCursor, 3);
            packetCursor = submitSprite(packetCursor, label);
            for (j = 0; j < 2; ++j) {
                buildSprite(label, &masterItemLabels[display->screen->masterItem][j]);
                prepareSprite(label, 2);
                SHOW_REWARD_TILE(label);
            }
            break;
        }
    }

    if (display->screen->ready) {
        for (row = 3; row <= 5; ++row) {
            label = &display->sprites[row];
            SHOW_REWARD_TILE(label);
        }
    }
    packetCursor = packetState(packetCursor, 1);
}
