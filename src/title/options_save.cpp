#include "audio.h"
#include "options.h"
#include "packet_api.h"
#include "save.h"

extern SpritePacket *spriteBuffer;

void runSaveOptions(void *data)
{
    OptionsTask *current = (OptionsTask *)data;
    int i;
    SpritePacket *part;
    switch (current->phase) {
    case 0:
        current->autoSave = gameSave.data.settings[1];
        current->alpha = 0;
        for (i = 10; i <= 11; ++i) {
            part = &current->art.sprites[i];
            buildSprite(part, &saveOptionArt[i + 3]);
            part->rgba = 0x808080;
        }
        ++current->phase;
        // Fall through.
    case 1:
        current->alpha += 32;
        if (current->alpha == 128)
            ++current->phase;
        break;
    case 2:
        if (sharedMenuButtons & Up) {
            if (--current->row < 0)
                current->row = 2;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            if (++current->row > 2)
                current->row = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        for (i = 2; i <= 4; ++i) {
            part = &current->art.sprites[i];
            part->rgba = (part->rgba & 0xffffff) | (i == current->row + 2 ? 0x80000000 : 0x40000000);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->page = 3;
            forceVibration(playerPort[0], 0, 0, 0);
            forceVibration(playerPort[1], 0, 0, 0);
            playerPort[0] = playerPort[1] = UnassignedPort;
            current->phase = 100;
            break;
        }
        if (sharedPressed & confirmButton) {
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            switch (current->row) {
            case 0:
            case 1:
                current->page = 11;
                current->phase = 100;
                break;
            case 2:
                for (i = 10; i <= 11; ++i)
                    current->art.sprites[i].rgba = 0x80808080;
                current->phase = 10;
                break;
            }
        }
        current->column = current->row;
        break;
    case 10:
        if ((sharedPressed | sharedStickPressed) & (Left | Right)) {
            current->autoSave ^= 1;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            for (i = 10; i <= 11; ++i)
                current->art.sprites[i].rgba = 0x808080;
            current->autoSave = gameSave.data.settings[1];
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->phase = 2;
            break;
        }
        if (sharedPressed & confirmButton) {
            for (i = 10; i <= 11; ++i)
                current->art.sprites[i].rgba = 0x808080;
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            gameSave.data.settings[1] = current->autoSave;
            current->phase = 2;
        }
        break;
    case 100:
        part = &current->art.sprites[current->row + 2];
        part->rgba = (part->rgba & 0xffffff) | 0x40000000;
        current->phase = 0;
        current->update = leaveOptionPage;
        break;
    }
    part = &current->art.sprites[0];
    part->corners[0].y = (((current->row * 30 + 52) >> 1) + 1936) << 4;
    part->corners[1].y = part->corners[0].y + part->height;
    part = &current->art.sprites[9];
    buildSprite(part, &saveOptionArt[9 + current->autoSave * 2 + (current->row == 2)]);
    part->rgba = ((unsigned)current->alpha << 24) | 0x808080;
    part = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (i = 0; i < current->count + 3; ++i) {
        *part = current->art.sprites[i];
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    for (i = 0; i < 2; ++i) {
        part = &current->art.help[i];
        buildSprite(part, &saveOptionArt[15 + i + current->row * 2]);
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    packetCursor = packetState(packetCursor, 0);
}
