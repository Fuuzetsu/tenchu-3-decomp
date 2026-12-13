#include "audio.h"
#include "options.h"
#include "packet_api.h"
#include "save_task.h"

extern SpritePacket *spriteBuffer;

void runControlOptions(void *data)
{
    // The port still has space for two columns, but edits one pad at a time.
    enum { Columns = 1, ButtonCount = 8, FirstButton = 27, ColumnWidth = 284 };
    OptionsTask *current = (OptionsTask *)data;
    int i, j;
    SpritePacket *part;
    signed char selected;
    switch (current->phase) {
    case 0:
        for (i = 0; i < Columns; ++i) {
            current->alpha = 0;
            current->controlRow[i] = 0;
            current->controlMode[i] = 0;
            current->vibration[i] = gameSave.data.vibration[playerPort[i]];
            current->manualCamera[i] = gameSave.data.manualCamera[playerPort[i]];
        }
        ++current->phase;
        // Fall through.
    case 1:
        current->alpha += 32;
        if (current->alpha == 128)
            ++current->phase;
        break;
    case 2:
        for (i = 0; i < Columns; ++i) {
            switch ((int)current->controlMode[i]) {
            case 0:
                if (menuButtons[i] & Up) {
                    if (--current->controlRow[i] < 0)
                        current->controlRow[i] = 10;
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
                }
                if (menuButtons[i] & Down) {
                    if (++current->controlRow[i] > 10)
                        current->controlRow[i] = 0;
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
                }
                if ((pressedButtons[0] & cancelButton) || (pressedButtons[0] & (Back | ButtonB))) {
                    playChannelEffect(52, 1, 0x3fff, 0x3fff);
                    current->phase = 100;
                    break;
                }
                if (pressedButtons[i] & confirmButton) {
                    playChannelEffect(39, 1, 0x3fff, 0x3fff);
                    switch (current->controlRow[i]) {
                    case 8:
                        current->controlMode[i] = 2;
                        break;
                    case 9:
                        current->controlMode[i] = 3;
                        break;
                    case 10:
                        for (j = 0; j < ButtonCount; ++j)
                            gameSave.data.controls[playerPort[i]][j] = newGame.controls[playerPort[i]][j];
                        gameSave.data.vibration[playerPort[i]] = current->vibration[i] = newGame.vibration[playerPort[i]];
                        gameSave.data.manualCamera[playerPort[i]] = current->manualCamera[i] = newGame.manualCamera[playerPort[i]];
                        break;
                    default:
                        // Saves index by physical button. The menu indexes by action.
                        for (j = 0; j < ButtonCount; ++j)
                            current->byAction[i][gameSave.data.controls[playerPort[i]][j]] = j;
                        current->binding[i] = current->byAction[i][current->controlRow[i]];
                        ++current->controlMode[i];
                        break;
                    }
                }
                break;
            case 1:
                if (menuButtons[i] & Left) {
                    playChannelEffect(22, 1, 0x3fff, 0x3fff);
                    if (--current->binding[i] < 0)
                        current->binding[i] = ButtonCount - 1;
                }
                if (menuButtons[i] & Right) {
                    playChannelEffect(22, 1, 0x3fff, 0x3fff);
                    if (++current->binding[i] > ButtonCount - 1)
                        current->binding[i] = 0;
                }
                if (pressedButtons[i] & confirmButton) {
                    playChannelEffect(39, 1, 0x3fff, 0x3fff);
                    for (j = 0; j < ButtonCount; ++j) {
                        if (current->binding[i] == current->byAction[i][j]) {
                            current->byAction[i][j] = current->byAction[i][current->controlRow[i]];
                            current->byAction[i][current->controlRow[i]] = current->binding[i];
                            break;
                        }
                    }
                    for (j = 0; j < ButtonCount; ++j)
                        gameSave.data.controls[playerPort[i]][current->byAction[i][j]] = j;
                    --current->controlMode[i];
                    break;
                }
                if ((pressedButtons[0] & cancelButton) || (pressedButtons[0] & (Back | ButtonB))) {
                    playChannelEffect(52, 1, 0x3fff, 0x3fff);
                    --current->controlMode[i];
                }
                break;
            case 2:
                if ((pressedButtons[i] | stickPressed[i]) & (Left | Right)) {
                    current->vibration[i] ^= 1;
                    if (current->vibration[i])
                        forceVibration(i, 1, 100, 10);
                    playChannelEffect(22, 1, 0x3fff, 0x3fff);
                }
                if (pressedButtons[i] & confirmButton) {
                    if (current->vibration[i])
                        forceVibration(i, 1, 120, 30);
                    gameSave.data.vibration[playerPort[i]] = current->vibration[i];
                    playChannelEffect(39, 1, 0x3fff, 0x3fff);
                    current->controlMode[i] = 0;
                    break;
                }
                if ((pressedButtons[0] & cancelButton) || (pressedButtons[0] & (Back | ButtonB))) {
                    current->vibration[i] = gameSave.data.vibration[playerPort[i]];
                    playChannelEffect(52, 1, 0x3fff, 0x3fff);
                    current->controlMode[i] = 0;
                }
                break;
            case 3:
                if ((pressedButtons[i] | stickPressed[i]) & (Left | Right)) {
                    current->manualCamera[i] ^= 1;
                    playChannelEffect(22, 1, 0x3fff, 0x3fff);
                }
                if (pressedButtons[i] & confirmButton) {
                    gameSave.data.manualCamera[playerPort[i]] = current->manualCamera[i];
                    playChannelEffect(39, 1, 0x3fff, 0x3fff);
                    current->controlMode[i] = 0;
                    break;
                }
                if ((pressedButtons[0] & cancelButton) || (pressedButtons[0] & (Back | ButtonB))) {
                    current->manualCamera[i] = gameSave.data.manualCamera[playerPort[i]];
                    playChannelEffect(52, 1, 0x3fff, 0x3fff);
                    current->controlMode[i] = 0;
                }
                break;
            }
            if (current->phase == 100)
                break;
        }
        break;
    case 100:
        stopVibration(0);
        stopVibration(1);
        stopVibration(2);
        stopVibration(3);
        ++current->phase;
        break;
    case 101:
        current->page = 2;
        current->phase = 0;
        playerPort[0] = playerPort[1] = UnassignedPort;
        current->update = leaveOptionPage;
        break;
    }

    part = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (i = 0; i < 5; ++i) {
        *part = current->art.sprites[i];
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    for (i = 5; i < 16; ++i) {
        *part = current->art.sprites[i];
        part->rgba = (part->rgba & 0xffffff) |
                     (i == current->controlRow[0] + 5 || i == current->controlRow[1] + 16 ? 0x80000000 : 0x40000000);
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    for (i = FirstButton; i < FirstButton + ButtonCount; ++i) {
        part = &current->art.sprites[i];
        for (j = 0; j < Columns; ++j) {
            buildSprite(part, &controlArt[i]);
            part->corners[0].x += (j * ColumnWidth) << 4;
            part->corners[1].x += (j * ColumnWidth) << 4;
            // The closing frame uses port -2. Index from the start of the
            // buffer so that the final eight icon reads land in reserved[].
            enum { FirstControl = -UnassignedPort * 16 };
            selected = ((const unsigned char *)&gameSave)[playerPort[j] * 16 + i + (FirstControl - FirstButton)];
            part->corners[0].y = ((controlArt[selected + 5].y >> 1) + 1936) << 4;
            part->corners[1].y = part->corners[0].y + part->height;
            part->rgba &= 0xffffff;
            if (current->controlRow[j] == selected) {
                part->rgba |= (unsigned)current->alpha << 24;
                if (current->controlMode[j]) {
                    part->uv[0].u = (controlArt[current->binding[j] + FirstButton].u << 4) + 8;
                    part->uv[1].u = part->uv[0].u + part->width - 16;
                }
            } else {
                part->rgba |= (unsigned)current->alpha << 23;
            }
            prepareSprite(part, 2);
            packetCursor = setPacketTexture(packetCursor, part->texture);
            packetCursor = submitSprite(packetCursor, part);
        }
    }
    part = &current->art.sprites[35];
    for (i = 0; i < Columns; ++i) {
        buildSprite(part, &controlArt[current->vibration[i] + 35]);
        part->corners[0].x += (i * ColumnWidth) << 4;
        part->corners[1].x += (i * ColumnWidth) << 4;
        part->rgba = (part->rgba & 0xffffff) | ((unsigned)current->alpha << (current->controlRow[i] == 8 ? 24 : 23));
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    part = &current->art.sprites[35];
    for (i = 0; i < Columns; ++i) {
        buildSprite(part, &controlArt[current->manualCamera[i] + 38]);
        part->corners[0].x += (i * ColumnWidth) << 4;
        part->corners[1].x += (i * ColumnWidth) << 4;
        part->corners[0].y = ((controlArt[14].y >> 1) + 1936) << 4;
        part->corners[1].y = part->corners[0].y + part->height;
        part->rgba = (part->rgba & 0xffffff) | ((unsigned)current->alpha << (current->controlRow[i] == 9 ? 24 : 23));
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    part = &current->art.sprites[36];
    for (i = 0; i < Columns; ++i) {
        if (current->controlMode[i]) {
            buildSprite(part, &controlArt[37]);
            part->corners[0].x += (i * ColumnWidth) << 4;
            part->corners[1].x += (i * ColumnWidth) << 4;
            part->corners[0].y = ((controlArt[current->controlRow[i] + 5].y >> 1) + 1936) << 4;
            part->corners[1].y = part->corners[0].y + part->height;
            prepareSprite(part, 2);
            packetCursor = setPacketTexture(packetCursor, part->texture);
            packetCursor = submitSprite(packetCursor, part);
        }
    }
    packetCursor = packetState(packetCursor, 0);
}
