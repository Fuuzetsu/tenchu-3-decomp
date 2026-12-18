#include "audio.h"
#include "options.h"
#include "packet_api.h"
#include "save.h"

extern SpritePacket *spriteBuffer;

// Each character sheet reserves the same strip for an unearned skill.
#define HIDE_SKILL(sprite) \
    (sprite)->uv[0].u = 8; \
    (sprite)->uv[0].v = (297 << 4) + 8; \
    (sprite)->uv[1].u = (320 << 4) - 8; \
    (sprite)->uv[1].v = (330 << 4) - 8

void runSkillList(void *data)
{
    OptionsTask *current = (OptionsTask *)data;
    int i, rows, characters;
    SpritePacket *part;
    switch (current->phase) {
    case 0:
        for (i = 0; i < 11; ++i) {
            part = &current->art.sprites[i + 10];
            buildSprite(part, &skillListArt[i + 9]);
            part->rgba = 0x404040;
            if (!progress.missions[0][i].skillEarned) {
                HIDE_SKILL(part);
            }
            prepareSprite(part, 2);
        }
        current->frames = 1;
        current->listFocus = 0;
        current->showingSkill = 0;
        ++current->phase;
        // Fall through.
    case 1:
        for (i = 0; i < current->frames; ++i) {
            part = &current->art.sprites[i + 10];
            part->rgba += 0x10000000;
            if (part->rgba >= 0x30404040)
                part->rgba = 0x30404040;
        }
        if (part->rgba == 0x30404040) {
            current->phase = 10;
            break;
        }
        if (++current->frames > 11)
            current->frames = 11;
        break;
    case 10:
        characters = (progress.unlocks & 4) ? 2 : 1;
        if (sharedMenuButtons & Up) {
            if (--current->row < 0)
                current->row = characters;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            if (++current->row > characters)
                current->row = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        for (i = 3; i <= characters + 3; ++i) {
            part = &current->art.sprites[i];
            part->rgba = (part->rgba & 0xffffff) | (i == current->row + 3 ? 0x80000000 : 0x30000000);
        }
        rows = current->row == 2 ? 8 : 11;
        for (i = 0; i < rows; ++i) {
            part = &current->art.sprites[i + 10];
            buildSprite(part, &skillListArt[current->row * 11 + i + 9]);
            if (!progress.missions[current->row][i].skillEarned) {
                HIDE_SKILL(part);
            }
            prepareSprite(part, 2);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->page = 4;
            current->phase = 100;
            break;
        }
        if (sharedPressed & confirmButton) {
            for (i = 3; i <= characters + 3; ++i) {
                part = &current->art.sprites[i];
                part->rgba = (part->rgba & 0xff000000) | 0x404040;
            }
            for (i = 0; i < rows; ++i) {
                part = &current->art.sprites[i + 10];
                part->rgba = (part->rgba & 0xff000000) | 0x808080;
            }
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            current->listFocus = 1;
            current->column = 0;
            ++current->phase;
        }
        break;
    case 11:
        rows = current->row == 2 ? 8 : 11;
        if (sharedMenuButtons & Up) {
            if (--current->column < 0)
                current->column = rows - 1;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            if (++current->column >= rows)
                current->column = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        for (i = 0; i < rows; ++i) {
            part = &current->art.sprites[i + 10];
            part->rgba = (part->rgba & 0xffffff) | 0x30000000;
        }
        if (sharedPressed & confirmButton) {
            if (progress.missions[current->row][current->column].skillEarned) {
                current->art.sprites[2].rgba = 0x80808080;
                current->art.sprites[7].rgba = 0x808080;
                current->art.sprites[8].rgba = 0x808080;
                for (i = 0; i < 2; ++i) {
                    part = &current->art.help[i];
                    buildSprite(part, &skillPanelArt[i * 30 + current->row * 11 + current->column]);
                    prepareSprite(part, 2);
                }
                part = &current->art.help[2];
                buildSprite(part, &skillPanelFrame);
                prepareSprite(part, 2);
                playChannelEffect(39, 1, 0x3fff, 0x3fff);
                current->listFocus = 0;
                current->showingSkill = 1;
                ++current->phase;
            } else {
                playChannelEffect(20, 2, 0x3fff, 0x3fff);
            }
            break;
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            characters = (progress.unlocks & 4) ? 2 : 1;
            for (i = 3; i <= characters + 3; ++i) {
                part = &current->art.sprites[i];
                part->rgba = (part->rgba & 0xff000000) | 0x808080;
            }
            for (i = 0; i < rows; ++i) {
                part = &current->art.sprites[i + 10];
                part->rgba = (part->rgba & 0xff000000) | 0x404040;
            }
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->listFocus = 0;
            --current->phase;
            break;
        }
        if (progress.missions[current->row][current->column].skillEarned)
            current->art.sprites[current->column + 10].rgba += 0x50000000;
        break;
    case 12:
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            current->art.sprites[2].rgba = 0x808080;
            current->art.sprites[7].rgba = 0x80808080;
            current->art.sprites[8].rgba = 0x80808080;
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->listFocus = 1;
            current->showingSkill = 0;
            --current->phase;
        }
        break;
    case 100:
        part = &current->art.sprites[current->row + 3];
        part->rgba = (part->rgba & 0xffffff) | 0x30000000;
        current->phase = 0;
        current->update = leaveOptionPage;
        break;
    }
    part = &current->art.sprites[0];
    part->corners[0].y = ((((current->showingSkill ? 0 : current->row) * 53 + 63) >> 1) + 1936) << 4;
    part->corners[1].y = part->corners[0].y + part->height;
    part = &current->art.sprites[6];
    if (current->listFocus) {
        // Retail overwrites the first cursor alignment before submitting it.
        part->corners[0].y = (((current->column * 33 - 11) >> 1) + 1936) << 4;
        part->corners[0].y = (((current->column * 33 + 23) >> 1) + 1936) << 4;
        part->corners[1].y = part->corners[0].y + part->height;
        part->rgba = 0x80808080;
        current->art.sprites[0].rgba = 0x80404040;
    } else {
        part->rgba = 0x808080;
        current->art.sprites[0].rgba = 0x80808080;
    }
    part = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    rows = current->showingSkill ? 3 : current->count;
    for (i = 0; i < rows; ++i) {
        *part = current->art.sprites[i];
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    if (current->showingSkill) {
        packetCursor = packetState(packetCursor, 0);
        for (i = 0; i < 2; ++i) {
            *part = current->art.help[i];
            packetCursor = resetPacketBlend(packetCursor);
            setPacketBlend(0, PacketClamped);
            packetCursor = clearPacketTexture(packetCursor);
            packetCursor = setPacketTexture(packetCursor, part->texture);
            packetCursor = submitSprite(packetCursor, part);
            packetCursor = packetState(packetCursor, 0);
        }
        *part = current->art.help[2];
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
        packetCursor = packetState(packetCursor, 0);
    } else {
        rows = current->row == 2 ? 8 : 11;
        for (i = 0; i < rows; ++i) {
            *part = current->art.sprites[i + 10];
            packetCursor = setPacketTexture(packetCursor, part->texture);
            packetCursor = submitSprite(packetCursor, part);
        }
        packetCursor = packetState(packetCursor, 0);
    }
}
