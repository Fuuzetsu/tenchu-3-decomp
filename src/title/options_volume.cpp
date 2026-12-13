#include "audio.h"
#include "options.h"
#include "packet_api.h"
#include "save_task.h"
#include "settings.h"

extern SpritePacket *spriteBuffer;

void runSoundOptions(void *data)
{
    OptionsTask *window = (OptionsTask *)data;
    unsigned keys = sharedButtons | sharedStickButtons;
    unsigned alpha;
    SpritePacket *part;
    int i;
    signed char limit;
    switch (window->phase) {
    case 0:
        for (i = 16; i <= 17; ++i) {
            part = &window->art.sprites[i];
            buildSprite(part, &soundOptionArt[i + 10]);
        }
        window->soundMode = gameSave.data.settings[2];
        window->voice = gameSave.data.voiceOption;
        window->alpha = 0;
        ++window->phase;
        // Fall through.
    case 1:
        window->alpha += 32;
        alpha = ((unsigned)window->alpha << 24) | 0x808080;
        window->art.sprites[8].rgba = alpha;
        window->art.sprites[9].rgba = alpha;
        window->art.sprites[16].rgba = alpha;
        window->art.sprites[17].rgba = alpha;
        if (window->alpha == 128) {
            window->previousButtons = keys;
            ++window->phase;
        }
        break;
    case 2:
        if (sharedMenuButtons & Up) {
            if (--window->row < 0)
                window->row = 2;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            if (++window->row > 2)
                window->row = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        for (i = 2; i <= 5; ++i) {
            part = &window->art.sprites[i];
            part->rgba = (part->rgba & 0xffffff) | (i == window->row + 2 ? 0x80000000 : 0x40000000);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            window->phase = 100;
            break;
        }
        switch (window->row) {
        case 0:
            for (i = 16; i <= 17; ++i) {
                part = &window->art.sprites[i];
                buildSprite(part, &soundOptionArt[i + 10]);
            }
            window->musicVolume = gameSave.data.musicVolume;
            if (keys & Left) {
                if (--window->musicVolume < 0)
                    window->musicVolume = 0;
            }
            if (keys & Right) {
                if (++window->musicVolume > 100)
                    window->musicVolume = 100;
            }
            if (sharedPressed & confirmButton)
                window->musicVolume = newGame.musicVolume;
            gameSave.data.musicVolume = window->musicVolume;
            applySettings();
            part = &window->art.sprites[8];
            part->corners[0].x = ((soundOptionArt[8].x + 1728) << 4) + ((window->musicVolume * 176) << 4) / 100;
            part->corners[1].x = part->corners[0].x + part->width;
            break;
        case 1:
            for (i = 16; i <= 17; ++i) {
                part = &window->art.sprites[i];
                buildSprite(part, &soundOptionArt[i + 12]);
            }
            window->effectsVolume = gameSave.data.effectsVolume;
            if (keys & Left) {
                if (--window->effectsVolume < 0)
                    window->effectsVolume = 0;
            }
            if (keys & Right) {
                if (++window->effectsVolume > 100)
                    window->effectsVolume = 100;
            }
            if (!(window->previousButtons & (Left | Right)) && (keys & (Left | Right)))
                startOptionSound(27, 23);
            if (sharedPressed & confirmButton)
                window->effectsVolume = newGame.effectsVolume;
            gameSave.data.effectsVolume = window->effectsVolume;
            applySettings();
            window->previousButtons = keys;
            part = &window->art.sprites[9];
            part->corners[0].x = ((soundOptionArt[9].x + 1728) << 4) + ((window->effectsVolume * 176) << 4) / 100;
            part->corners[1].x = part->corners[0].x + part->width;
            break;
        case 2:
            for (i = 16; i <= 17; ++i) {
                part = &window->art.sprites[i];
                buildSprite(part, &soundOptionArt[i + 14]);
            }
            if (sharedPressed & confirmButton) {
                for (i = 16; i <= 17; ++i)
                    window->art.sprites[i].rgba = 0x80808080;
                playChannelEffect(39, 1, 0x3fff, 0x3fff);
                window->phase = 20;
            }
            break;
        }
        window->column = window->row;
        break;
    // The Xbox list skips the output-mode row. Its handler still restarts
    // the menu music when the setting changes.
    case 10:
        if ((sharedPressed | sharedStickPressed) & Left) {
            window->soundMode = (window->soundMode + 2) % 3;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        } else if ((sharedPressed | sharedStickPressed) & Right) {
            window->soundMode = (window->soundMode + 4) % 3;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            for (i = 16; i <= 17; ++i)
                window->art.sprites[i].rgba = 0x808080;
            window->soundMode = gameSave.data.settings[2];
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            window->phase = 2;
            break;
        }
        if (sharedPressed & confirmButton) {
            for (i = 16; i <= 17; ++i)
                window->art.sprites[i].rgba = 0x808080;
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            if (gameSave.data.settings[2] == window->soundMode) {
                window->phase = 2;
            } else {
                gameSave.data.settings[2] = window->soundMode;
                applySettings();
                ++window->phase;
            }
        }
        break;
    case 11:
        if (!closeMusic())
            break;
        ++window->phase;
        // Fall through.
    case 12:
        if (musicState() != MusicIdle)
            break;
        ++window->phase;
        // Fall through.
    case 13:
        if (!loadLoopingMusic(28))
            break;
        ++window->phase;
        // Fall through.
    case 14:
        if (playMusic(28))
            window->phase = 2;
        break;
    case 20:
        limit = releaseLanguage != English && releaseLanguage != French && releaseLanguage != 6 ? 1 : 2;
        if ((sharedPressed | sharedStickPressed) & Left) {
            if (--window->voice < 0)
                window->voice = limit;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed | sharedStickPressed) & Right) {
            if (++window->voice > limit)
                window->voice = 0;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            for (i = 16; i <= 17; ++i)
                window->art.sprites[i].rgba = 0x808080;
            window->voice = gameSave.data.voiceOption;
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            window->phase = 2;
            break;
        }
        if (sharedPressed & confirmButton) {
            // B-side voices can be highlighted before the unlock is earned.
            if (window->voice != 2 || (gameSave.data.flags & 1)) {
                for (i = 16; i <= 17; ++i)
                    window->art.sprites[i].rgba = 0x808080;
                playChannelEffect(39, 1, 0x3fff, 0x3fff);
                window->phase = 2;
                gameSave.data.voiceOption = window->voice;
                applySettings();
                gameAudio->closeSceneBank();
                gameAudio->closePlayerBanks();
                gameAudio->closeStageBank();
                gameAudio->clearBankCache();
            } else {
                playChannelEffect(20, 2, 0x3fff, 0x3fff);
            }
        }
        break;
    case 100:
        part = &window->art.sprites[window->row + 2];
        part->rgba = (part->rgba & 0xffffff) | 0x40000000;
        window->page = 1;
        window->phase = 0;
        window->update = leaveOptionPage;
        break;
    }
    part = &window->art.sprites[0];
    part->corners[0].y = (((window->row * 30 + 52) >> 1) + 1936) << 4;
    part->corners[1].y = part->corners[0].y + part->height;
    part = &window->art.sprites[12];
    part->uv[0].v = ((window->row < 2 ? 220 : 0) << 4) + 8;
    part->uv[1].v = part->uv[0].v + part->height * 2 - 16;
    part = &window->art.sprites[15];
    buildSprite(part, &soundOptionArt[18 + (window->voice + (window->voice == 2 && (gameSave.data.flags & 1) ? 1 : 0)) * 2
                                     + (window->row == 2)]);
    alpha = ((unsigned)window->alpha << 24) | 0x808080;
    part->rgba = alpha;
    part = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (i = 0; i < window->count + 4; ++i) {
        if (i == 5 || i == 14)
            continue;
        *part = window->art.sprites[i];
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    for (i = 0; i < 3; ++i) {
        part = &window->art.help[i];
        buildSprite(part, &soundOptionArt[34 + window->row * 3 + i]);
        prepareSprite(part, 2);
        packetCursor = setPacketTexture(packetCursor, part->texture);
        packetCursor = submitSprite(packetCursor, part);
    }
    packetCursor = packetState(packetCursor, 0);
}
