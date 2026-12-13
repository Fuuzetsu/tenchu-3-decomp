#include "audio.h"
#include "fade.h"
#include "options.h"
#include "packet_api.h"
#include "save_task.h"
#include "settings.h"

extern SpritePacket *spriteBuffer;

void runOptionTransfer(void *data)
{
    OptionsTask *current = (OptionsTask *)data;
    int i;
    SpritePacket *part;
    switch (current->phase) {
    case 0:
        if (current->row)
            beginLoad(0);
        else
            beginSave(0);
        ++current->phase;
        // Fall through.
    case 1:
        if (!activeSaveTask)
            ++current->phase;
        break;
    case 2:
        if (current->row)
            applySettings();
        current->page = 10;
        current->phase = 0;
        current->update = leaveOptionPage;
        break;
    }
    part = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (i = 0; i < current->count; ++i) {
        *part = current->art.sprites[i];
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    packetCursor = packetState(packetCursor, 0);
}

void showBrightnessChart(void *data)
{
    OptionsTask *current = (OptionsTask *)data;
    int i;
    SpritePacket *part;
    switch (current->phase) {
    case 0:
        part = &current->art.sprites[0];
        buildSprite(part, &brightnessArt);
        prepareSprite(part, 2);
        startFade(10, FromBlack);
        ++current->phase;
        // Fall through.
    case 1:
        if (fadeComplete())
            ++current->phase;
        break;
    case 2:
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            ++current->phase;
        }
        break;
    case 3:
        startFade(15, ToBlack);
        ++current->phase;
        // Fall through.
    case 4:
        if (fadeComplete()) {
            startFade(15, FromBlack);
            current->column = -1;
            current->page = 0;
            current->phase = 0;
            current->update = enterOptionPage;
        }
        break;
    }
    packetCursor = resetPacketBlend(packetCursor);
    for (i = 0; i < 1; ++i) {
        part = &current->art.sprites[i];
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    packetCursor = packetState(packetCursor, 0);
}
