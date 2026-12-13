#include "audio.h"
#include "options.h"
#include "packet_api.h"
#include "results.h"
#include "save.h"

extern SpritePacket *spriteBuffer;

// A negative first layout rank terminates the list of available missions.
#define COUNT_RECORDS() \
    for (current->recordCount = 0; current->recordCount < 13; ++current->recordCount) { \
        if (progress.missions[current->row][current->recordCount].rank[0] < 0) \
            break; \
    }

#define DRAW_RECORD_SPRITE() \
    prepareSprite(part, 2); \
    packetCursor = setPacketTexture(packetCursor, part->texture); \
    packetCursor = submitSprite(packetCursor, part)

#define TIME_SEPARATOR(texel) \
    part->corners[0].x = (xPos + current->slide + 1728) << 4; \
    part->corners[0].y = ((y >> 1) + 1936) << 4; \
    part->corners[1].x = part->corners[0].x + (16 << 4); \
    part->corners[1].y = part->corners[0].y + (16 << 3); \
    part->uv[0].u = ((texel) << 4) + 8; \
    part->uv[1].u = (((texel) + 15) << 4) + 8; \
    part->uv[0].v = (196 << 4) + 8; \
    part->uv[1].v = (211 << 4) + 8; \
    prepareSprite(part, 2); \
    packetCursor = submitSprite(packetCursor, part); \
    xPos += 3

void runMissionRanks(void *data)
{
    OptionsTask *current = (OptionsTask *)data;
    int row, unit, xPos, y, nextDigit, recordValue;
    signed char started, limit;
    SpritePacket *part;
    SpriteLayout *source;
    switch (current->phase) {
    case 0:
        COUNT_RECORDS()
        current->slide = 0;
        current->frames = 0;
        current->scrollDelay = 0;
        ++current->phase;
        // Fall through.
    case 1:
        current->alpha = 128;
        if (++current->frames > current->recordCount + 3) {
            current->frames = -1;
            ++current->phase;
        }
        break;
    case 2:
        if ((sharedButtons | sharedStickButtons) & Left) {
            current->column = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
            ++current->phase;
        } else if ((sharedButtons | sharedStickButtons) & Right) {
            current->column = 1;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
            ++current->phase;
        }
        if ((sharedButtons | sharedStickButtons) & Up) {
            if (current->scrollDelay)
                --current->scrollDelay;
            if (current->scrollDelay <= 1) {
                if (current->scrollDelay)
                    current->scrollDelay = 10;
                else
                    current->scrollDelay = 30;
                if (current->scroll) {
                    --current->scroll;
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
                } else {
                    playChannelEffect(20, 1, 0x3fff, 0x3fff);
                }
            }
        } else if ((sharedButtons | sharedStickButtons) & Down) {
            if (current->scrollDelay)
                --current->scrollDelay;
            if (current->scrollDelay <= 1) {
                if (current->scrollDelay)
                    current->scrollDelay = 10;
                else
                    current->scrollDelay = 30;
                if (current->scroll + 8 < current->recordCount) {
                    ++current->scroll;
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
                } else {
                    playChannelEffect(20, 1, 0x3fff, 0x3fff);
                }
            }
        } else {
            current->scrollDelay = 0;
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->phase = 100;
        }
        break;
    case 3:
        current->slide += current->column ? 24 : -24;
        current->alpha -= 16;
        if (current->alpha <= 0)
            ++current->phase;
        break;
    case 4:
        limit = progress.unlocks & 4 ? 2 : 1;
        if (current->column) {
            if (++current->row > limit)
                current->row = 0;
        } else {
            if (--current->row < 0)
                current->row = limit;
        }
        current->scroll = 0;
        current->scrollDelay = 0;
        buildSprite(&current->art.sprites[2], &rankArt[current->row * 2 + 12]);
        buildSprite(&current->art.sprites[3], &rankArt[current->row * 2 + 13]);
        COUNT_RECORDS()
        current->slide = current->column ? -192 : 192;
        ++current->phase;
        break;
    case 5:
        current->slide += current->column ? 24 : -24;
        current->alpha += 16;
        if (current->alpha >= 128) {
            current->frames = -1;
            ++current->phase;
        }
        break;
    case 6:
        if (--current->frames < -8) {
            current->slide = 0;
            current->alpha = 128;
            current->phase = 2;
        }
        break;
    case 100:
        current->page = 0;
        current->phase = 0;
        current->update = leaveOptionPage;
        break;
    }

    part = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (row = 0; row < current->count; ++row) {
        *part = current->art.sprites[row];
        prepareSprite(part, 2);
        if (row >= 2 && row <= 3)
            part->rgba = ((unsigned)current->alpha << 24) | (part->rgba & 0xffffff);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    // Tesshu's list fits on one page.
    if (current->row != 2) {
        for (unit = 0; unit < 2; ++unit) {
            source = &rankArt[unit + 46];
            buildSprite(part, source);
            part->corners[0].x = (source->x + 1728 + current->slide) << 4;
            part->corners[1].x = part->corners[0].x + part->width;
            if ((!unit && current->scroll) || (unit == 1 && current->scroll + 8 < current->recordCount))
                part->rgba = ((unsigned)current->alpha << 24) | (part->rgba & 0xffffff);
            else
                part->rgba = ((unsigned)(current->alpha >> 1) << 24) | (part->rgba & 0xffffff);
            DRAW_RECORD_SPRITE();
        }
    }
    for (row = current->scroll; row < current->scroll + 8; ++row) {
        if (row >= current->recordCount)
            break;
        if (current->frames >= 0) {
            current->alpha = (current->frames - row) * 32;
            if (current->alpha < 0)
                current->alpha = 0;
            if (current->alpha > 128)
                current->alpha = 128;
        }
        if (progress.missions[current->row][row].skillEarned) {
            buildSprite(part, &rankArt[18]);
            part->corners[0].x = (rankArt[18].x + current->slide + 1728) << 4;
            part->corners[1].x = part->corners[0].x + part->width;
            part->corners[0].y = (((rankArt[row + 19 - current->scroll].y - 14) >> 1) + 1936) << 4;
            part->corners[1].y = part->corners[0].y + part->height;
            part->rgba = ((unsigned)current->alpha << 24) | (part->rgba & 0xffffff);
            DRAW_RECORD_SPRITE();
        }
        source = &rankArt[row + 19];
        buildSprite(part, source);
        part->corners[0].x = (source->x + 1728 + current->slide) << 4;
        part->corners[1].x = part->corners[0].x + part->width;
        part->corners[0].y = ((rankArt[row + 19 - current->scroll].y >> 1) + 1936) << 4;
        part->corners[1].y = part->corners[0].y + part->height;
        source = &rankArt[rankMissionOrder[current->row][row] + 19];
        part->uv[0].u = (source->u << 4) + 8;
        part->uv[0].v = (source->v << 4) + 8;
        part->uv[1].u = ((source->u + source->width) << 4) - 8;
        part->uv[1].v = ((source->v + source->height) << 4) - 8;
        part->rgba = ((unsigned)current->alpha << 24) | (part->rgba & 0xffffff);
        DRAW_RECORD_SPRITE();

        for (unit = 0; unit < 3; ++unit) {
            buildSprite(part, &rankArt[(current->row == 2 ? 44 : 37) - progress.missions[current->row][row].rank[unit]]);
            part->corners[0].x = (rankArt[unit + 4].x + 1728 + current->slide) << 4;
            part->corners[1].x = part->corners[0].x + part->width;
            part->corners[0].y = ((rankArt[row + 19 - current->scroll].y >> 1) + 1936) << 4;
            part->corners[1].y = part->corners[0].y + part->height;
            part->rgba = ((unsigned)current->alpha << 24) | (part->rgba & 0xffffff);
            DRAW_RECORD_SPRITE();
            if (row == 12)
                break;
        }

        part->corners[0].z = 0xfff500;
        part->rgba = ((unsigned)current->alpha << 24) | 0x808080;
        part->flags = EnableBlend;
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = passPacket(packetCursor, (unsigned)(unsigned long)part);
        xPos = 481;
        y = (row - current->scroll) * 34 + 124;
        if (progress.missions[current->row][row].cleared) {
            recordValue = progress.missions[current->row][row].score;
            started = 0;
            for (unit = 1000; unit > 0; unit /= 10) {
                nextDigit = recordValue / unit % 10;
                if (!started) {
                    if (nextDigit || unit == 1)
                        started = 1;
                    else {
                        xPos += 9;
                        continue;
                    }
                }
                drawMenuDigit(part, xPos + current->slide, y, nextDigit);
                xPos += 9;
            }

            // Time is saved in sixtieths of a second and shown to tenths.
            recordValue = progress.missions[current->row][row].time;
            xPos = 539;
            drawMenuDigit(part, xPos + current->slide, y, recordValue / 36000);
            xPos += 9;
            drawMenuDigit(part, xPos + current->slide, y, recordValue / 3600 % 10);
            xPos += 9;
            TIME_SEPARATOR(160);
            drawMenuDigit(part, xPos + current->slide, y, recordValue % 3600 / 600);
            xPos += 9;
            drawMenuDigit(part, xPos + current->slide, y, recordValue % 3600 / 60 % 10);
            xPos += 9;
            TIME_SEPARATOR(176);
            drawMenuDigit(part, xPos + current->slide, y, recordValue % 60 / 6);
        } else {
            // Both value columns use the blank rank tile until the first clear.
            part->corners[0].x = (487 + current->slide + 1728) << 4;
            part->corners[0].y = ((y >> 1) + 1936) << 4;
            part->corners[1].x = part->corners[0].x + (64 << 4);
            part->corners[1].y = part->corners[0].y + (24 << 3);
            part->uv[0].u = (346 << 4) + 8;
            part->uv[1].u = (435 << 4) + 8;
            part->uv[0].v = (274 << 4) + 8;
            part->uv[1].v = (307 << 4) + 8;
            prepareSprite(part, 2);
            packetCursor = submitSprite(packetCursor, part);
            part->corners[0].x = (542 + current->slide + 1728) << 4;
            part->corners[1].x = part->corners[0].x + (64 << 4);
            packetCursor = submitSprite(packetCursor, part);
        }
        finishPackets(packetCursor);
    }
    packetCursor = packetState(packetCursor, 0);
}
