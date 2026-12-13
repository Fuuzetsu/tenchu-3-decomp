#include "result_task.h"
#include "audio.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "packet_api.h"
#include "stage.h"

extern SpritePacket *spriteBuffer;

// Duration, first and last label, first and last numeric field.
// Zero waits for confirmation. A negative duration ends the sequence.
short scoreSequence[16][5] = {
    {190, 0, -1, 0, -1},
    {17, 0, 1, 0, 0},
    {17, 0, 3, 0, 1},
    {17, 0, 4, 0, 2},
    {17, 0, 5, 0, 3},
    {17, 0, 6, 0, 4},
    {85, 0, 9, 0, 5},
    {0, 0, 11, 0, 5},
    {10, 2, 10, 1, 5},
    {10, 4, 10, 2, 5},
    {10, 5, 10, 3, 5},
    {10, 6, 10, 4, 5},
    {10, 7, 10, 5, 5},
    {10, 10, 10, 6, 5},
    {50, 11, 10, 6, 5},
    {-1, 0, -1, 0, -1},
};

#define TIME_SEPARATOR(u0, u1) \
    tile->corners[0].x = (left + 1728) << 4; \
    tile->corners[0].y = ((digitY >> 1) + 1936) << 4; \
    tile->corners[1].x = tile->corners[0].x + (13 << 4); \
    tile->corners[1].y = tile->corners[0].y + (24 << 3); \
    tile->uv[0].u = ((u0) << 4) + 8; \
    tile->uv[1].u = ((u1) << 4) + 8; \
    tile->uv[0].v = (60 << 4) + 8; \
    tile->uv[1].v = (83 << 4) + 8; \
    prepareSprite(tile, 2); \
    packetCursor = submitSprite(packetCursor, tile); \
    left += 8

void showResultScores(void *data)
{
    ResultTask *menu = (ResultTask *)data;
    MissionStats *stats = &missionStats[menu->player];
    unsigned pressed = pressedButtons[0];
    int left, digitY, k;
    SpritePacket *tile;
    short *frame;

    switch (menu->phase) {
    case 0:
        if (!playMusic(4))
            break;
        finishFade(FromBlack);
        ++menu->phase;
        gameFlags &= ~0x1800000;
    case 1:
        frame = scoreSequence[menu->step];
        if (*frame < 0) {
            menu->phase = 10;
            break;
        }
        menu->delay = *frame++;
        menu->firstLabel = *frame++;
        menu->lastLabel = *frame++;
        menu->firstNumber = *frame++;
        menu->lastNumber = *frame;
        if (menu->step > 0 && menu->step < 8) {
            if (menu->step == 7)
                playChannelEffect(39, 2, 0x3fff, 0x3fff);
            else
                playChannelEffect(52, 1, 0x3fff, 0x3fff);
        }
        if (!menu->delay) {
            menu->phase = 3;
            break;
        }
        menu->skip = 0;
        ++menu->phase;
    case 2:
        if (pressed & (ButtonA | ButtonB)) {
            if (menu->step < 7) {
                menu->step = 7;
                --menu->phase;
            } else {
                menu->firstNumber = 0;
                menu->firstLabel = 0;
                menu->lastNumber = -1;
                menu->lastLabel = -1;
                menu->phase = 10;
            }
            menu->skip = 1;
            break;
        }
        if (--menu->delay <= 0) {
            ++menu->step;
            --menu->phase;
        }
        break;
    case 3:
        if (pressed & confirmButton) {
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            ++menu->step;
            menu->phase = 1;
        }
        break;
    case 10:
        menu->skip = 0;
        menu->phase = 0;
        if (currentStage != 28)
            menu->update = showResultRewards;
        else
            menu->update = showStage28Verdict;
        break;
    }

    selectResultTexture(menu->slots[2], 1);
    selectResultTexture(menu->slots[3], 1);
    selectResultTexture(menu->slots[5], 1);
    packetCursor = resetPacketBlend(packetCursor);
    for (k = menu->firstLabel; k <= menu->lastLabel; ++k) {
        tile = &menu->labels[k];
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, tile->texture);
        packetCursor = submitSprite(packetCursor, tile);
    }
    tile = spriteBuffer;
    tile->corners[0].z = 0xfff100;
    tile->rgba = 0x80808080;
    tile->flags = EnableBlend;
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 50);
    packetCursor = passPacket(packetCursor, (unsigned)(unsigned long)tile);

    for (k = menu->firstNumber; k <= menu->lastNumber; ++k) {
        switch (k) {
        case 0:
            left = 116;
            digitY = 98;
            drawDigit(tile, left, digitY, 13, 24, menu->time / 36000);
            left += 13;
            drawDigit(tile, left, digitY, 13, 24, menu->time / 3600 % 10);
            left += 13;
            TIME_SEPARATOR(226, 238);
            drawDigit(tile, left, digitY, 13, 24, menu->time % 3600 / 600);
            left += 13;
            drawDigit(tile, left, digitY, 13, 24, menu->time % 3600 / 60 % 10);
            left += 13;
            TIME_SEPARATOR(242, 254);
            drawDigit(tile, left, digitY, 13, 24, menu->time % 60 / 6);
            break;
        case 1:
            drawScore(tile, 378, 146, 16, 32, stats->stealthKills);
            drawScore(tile, 466, 146, 16, 32, menu->stealthKillPoints);
            break;
        case 2:
            drawScore(tile, 378, 192, 16, 32, stats->regularKills);
            drawScore(tile, 466, 192, 16, 32, menu->killPoints);
            break;
        case 3:
            drawScore(tile, 378, 238, 16, 32, stats->timesSpotted);
            drawScore(tile, 466, 238, 16, 32, menu->stealthPoints);
            break;
        case 4:
            drawScore(tile, 378, 284, 16, 32, stats->innocentsKilled);
            drawScore(tile, 466, 284, 16, 32, menu->innocentPoints);
            break;
        case 5:
            drawScore(tile, 466, 322, 16, 32, menu->score);
        }
    }
    finishPackets(packetCursor);
    packetCursor = packetState(packetCursor, 1);
}
