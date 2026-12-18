#include "audio.h"
#include "fade.h"
#include "input.h"
#include "linkage.h"
#include "multiplayer_menu.h"
#include "packet_api.h"
#include "save.h"
#include "session_packet.h"
#include "texture_cache.h"

DATA_SECTION signed char sessionStageRanks[6] = {};
DATA_SECTION short versusTimeChoice = 0;

// A negative first rank hides the entry but leaves the other rows in place.
#define SHOW_UNLOCKED_ROWS() \
    for (i = 0; i < 6; ++i) { \
        if (onlineSessionActive()) \
            current->art.sprites[i + 7].rgba = sessionStageRanks[i] < 0 ? 0x00808080 : 0x80808080; \
        else \
            current->art.sprites[i + 7].rgba = progress.extra[i].rank[0] < 0 ? 0x00808080 : 0x80808080; \
    }

#define SLIDE_PANELS() \
    caption = current->art.sprites; \
    layoutPtr = multiplayerStageArt; \
    for (i = 0; i < 20; ++i) { \
        caption->corners[0].x = (layoutPtr->x + (slideDirection[i] ? \
            (slideDirection[i] == 1 ? -current->offset : current->offset) : 0) + 1728) << 4; \
        caption->corners[1].x = caption->corners[0].x + (layoutPtr->width << 4); \
        ++caption; \
        ++layoutPtr; \
    }

#define STAGE_CHOSEN() \
    playChannelEffect(39, 2, 0x3fff, 0x3fff); \
    startFade(4, FromWhite); \
    current->offset = 120; \
    current->phase = 100

#define BACK_TO_ROSTER() \
    current->phase = 0; \
    if (current->versus) \
        current->update = selectVersusRoster; \
    else \
        current->update = selectCoopRoster

#define DRAW_STAGE_PANELS(total) \
    for (i = 0; i < total; ++i) { \
        *output = *caption; \
        ++caption; \
        prepareSprite(output, 2); \
        uploadResultPage(current->legacySlots[output->texture], 0); \
        packetCursor = resetPacketBlend(packetCursor); \
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent); \
        packetCursor = clearPacketTexture(packetCursor); \
        packetCursor = setPacketTexture(packetCursor, output->texture); \
        packetCursor = submitSprite(packetCursor, output); \
        packetCursor = packetState(packetCursor, 0); \
    }

void selectMultiplayerStage(void *data)
{
    MultiplayerMenu *current = (MultiplayerMenu *)data;
    SpritePacket *output = spriteBuffer;
    SpritePacket *caption;
    SpriteLayout *layoutPtr;
    int i, numButtons;
    short x, dy;
    unsigned movement = menuButtons[0] | menuButtons[1];
    unsigned tap = pressedButtons[0] | pressedButtons[1];
    if (onlineSessionActive()) {
        if (isSessionHost()) {
            movement = menuButtons[0];
            tap = pressedButtons[0];
            sendMenuPreview(current->cursor[0], current->timeChoice, (tap & confirmButton) != 0);
        } else {
            movement = 0;
            tap = 0;
            current->cursor[0] = remoteMenuChoice() & 255;
            current->timeChoice = (remoteMenuChoice() & 0xff00) >> 8;
        }
    }
    if (menuInputBlocked()) {
        movement = 0;
        tap = 0;
    }
    switch (current->phase) {
    case 0:
        caption = current->art.sprites;
        layoutPtr = multiplayerStageArt;
        for (i = 0; i < 22; ++i) {
            buildSprite(caption, layoutPtr);
            ++caption;
            ++layoutPtr;
        }
        SHOW_UNLOCKED_ROWS();
        if (current->versus) {
            buildSprite(&current->art.sprites[1], &stagesHeader);
            buildSprite(&current->art.sprites[15], &stageSelectHeader);
            ++current->art.sprites[5].texture;
        }
        changeGameMode(MissionScreen);
        if (onlineSessionActive()) {
            receiveMenuCursor(0);
            clearSessionSignal(8);
            clearSessionSignal(16);
            clearSessionSignal(32);
        }
        current->previous[0] = 0;
        current->cursor[0] = 0;
        current->lastTime = 0;
        current->timeChoice = 0;
        current->offset = 320;
        ++current->phase;
    case 1:
        SLIDE_PANELS();
        current->timer = 0;
        current->offset -= 32;
        if (current->offset <= 0)
            current->phase = 10;
        break;
    case 10:
        caption = current->art.sprites;
        layoutPtr = multiplayerStageArt;
        for (i = 0; i < 20; ++i) {
            if (slideDirection[i]) {
                caption->corners[0].x = (layoutPtr->x + 1728) << 4;
                caption->corners[1].x = caption->corners[0].x + (layoutPtr->width << 4);
            }
            ++caption;
            ++layoutPtr;
        }
    case 11:
        if (!onlineSessionActive() && (inputCodes & 0x4000)) {
            for (i = 0; i < 6; ++i) {
                if (progress.extra[i].rank[0] < 0)
                    progress.extra[i].rank[0] = 0;
            }
            inputCodes &= ~0x4000;
        }
        SHOW_UNLOCKED_ROWS();
        // Skip hidden rows. At the ends keep the previous selection.
        if (movement & Up) {
            for (;;) {
                if (--current->cursor[0] < 0) {
                    current->cursor[0] = current->previous[0];
                    break;
                }
                if (onlineSessionActive()) {
                    if (sessionStageRanks[current->cursor[0]] >= 0)
                        break;
                } else {
                    if (progress.extra[current->cursor[0]].rank[0] >= 0)
                        break;
                }
            }
        }
        if (movement & Down) {
            for (;;) {
                if (++current->cursor[0] > 5) {
                    current->cursor[0] = current->previous[0];
                    break;
                }
                if (onlineSessionActive()) {
                    if (sessionStageRanks[current->cursor[0]] >= 0)
                        break;
                } else {
                    if (progress.extra[current->cursor[0]].rank[0] >= 0)
                        break;
                }
            }
        }
        if (current->cursor[0] != current->previous[0])
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        dy = current->cursor[0] * 40 + 70;
        caption = &current->art.sprites[6];
        caption->corners[0].y = (((dy + 32) >> 1) + 1936) << 4;
        caption->corners[1].y = caption->corners[0].y + caption->height;
        if (onlineSessionActive())
            current->art.sprites[14].texture = sessionStageRanks[current->cursor[0]] < 0 ? 111 : current->cursor[0] + 105;
        else
            current->art.sprites[14].texture = progress.extra[current->cursor[0]].rank[0] < 0 ? 111 : current->cursor[0] + 105;
        caption = &current->art.sprites[5];
        buildSprite(caption, &stageDescriptions[current->cursor[0]]);
        if (!current->versus)
            ++caption->texture;
        if (current->versus) {
            if (movement & (Left | LeftTrigger))
                current->timeChoice = (current->timeChoice + 3) % 4;
            if (movement & (Right | RightTrigger))
                current->timeChoice = (current->timeChoice + 5) % 4;
            if (current->timeChoice != current->lastTime) {
                buildSprite(&current->art.sprites[19], &timeArt[current->timeChoice]);
                playChannelEffect(38, 1, 0x3fff, 0x3fff);
            }
        }

        if (sessionSignals() & 8) {
            clearSessionSignal(8);
            if (isSessionHost() && !current->timer) {
                queueSessionSignal(32);
            } else {
                current->cursor[0] = remoteMenuChoice() & 255;
                current->timeChoice = (remoteMenuChoice() & 0xff00) >> 8;
                queueSessionSignal(32);
            }
            STAGE_CHOSEN();
            break;
        }
        if (sessionSignals() & 32) {
            clearSessionSignal(32);
            STAGE_CHOSEN();
            break;
        }
        if (tap & confirmButton) {
            if (onlineSessionActive()) {
                if (!current->timer) {
                    sendMenuConfirmation(current->cursor[0], current->timeChoice);
                    current->timer = 1;
                }
            } else {
                STAGE_CHOSEN();
                break;
            }
        }
        if (!onlineSessionActive() && (tap & cancelButton)) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->offset = 0;
            current->phase = 200;
            break;
        }
        current->previous[0] = current->cursor[0];
        current->lastTime = current->timeChoice;
        break;
    case 100:
        // Bring the marker down onto the chosen row.
        x = current->offset + 148;
        dy = current->cursor[0] * 40 + 70 - (current->offset << 1);
        caption = &current->art.sprites[13];
        caption->corners[0].x = (x + 1728) << 4;
        caption->corners[0].y = ((dy >> 1) + 1936) << 4;
        caption->corners[1].x = caption->corners[0].x + caption->width;
        caption->corners[1].y = caption->corners[0].y + caption->height;
        current->offset -= 15;
        if (current->offset < 0)
            ++current->phase;
        break;
    case 101:
        if (musicState() == MusicPlaying && !fadeMusic(550))
            break;
        current->timer = 50;
        ++current->phase;
    case 102:
        if (--current->timer < 0) {
            startFade(20, ToBlack);
            ++current->phase;
        }
        break;
    case 103:
        if (!fadeComplete())
            break;
        versusTimeChoice = current->timeChoice;
        currentStage = multiplayerStages[current->versus][current->cursor[0]];
        gameFlags |= 0x4000000;
        checkBothPads = 0;
        stopMenuSmoke(current->smoke);
        textureCache.releaseGroup("multi_back_E.con");
        textureCache.releaseGroup("multi_chara_E.con");
        textureCache.releaseGroup("multi_mission_E.con");
        setMenuRepeatBlock(0);
        *current->result = 1;
        destroyTask(current);
        return;
    case 200:
        SLIDE_PANELS();
        current->offset += 40;
        if (current->offset >= 320) {
            setMenuRepeatBlock(0);
            BACK_TO_ROSTER();
        }
        break;
    }
    if (sessionExitRequested()) {
        BACK_TO_ROSTER();
    }
    caption = current->art.sprites;
    if (current->versus) {
        DRAW_STAGE_PANELS(20);
    } else {
        DRAW_STAGE_PANELS(16);
    }
    if (isSessionConnected()) {
        if (isSessionHost())
            numButtons = 1;
        else
            numButtons = 0;
    } else {
        numButtons = 2;
    }
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    caption = &current->art.sprites[20];
    for (i = 20; i < numButtons + 20; ++i) {
        *output = *caption;
        ++caption;
        prepareSprite(output, 2);
        packetCursor = setPacketTexture(packetCursor, output->texture);
        packetCursor = submitSprite(packetCursor, output);
    }
    packetCursor = packetState(packetCursor, 0);
}
