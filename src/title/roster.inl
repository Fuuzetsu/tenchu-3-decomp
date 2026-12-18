#include "audio.h"
#include "block_pool.h"
#include "fade.h"
#include "input.h"
#include "linkage.h"
#include "multiplayer_menu.h"
#include "packet_api.h"
#include "player_frame.h"
#include "portrait_flame.h"
#include "results.h"
#include "save.h"
#include "session_packet.h"
#include "texture_cache.h"
#include "wind.h"

extern SpriteLayout warningLayouts[10];

#if VERSUS
DATA_SECTION signed char sessionCharacterFlags = 0;
DATA_SECTION unsigned sessionRosterMask = 0;
#define ROSTER_ART versusArt
#define ALTERNATE_FACE versusAlternate
#define ROSTER versusRoster
#define INDEX(player) versusGrid[current->cursor[player]]
#define IS_RIKIMARU(player) (!INDEX(player))
enum { Characters = 20, Portrait = 25, Name = 27, Prompts = 30, SpriteCount = 32 };
#else
#define ROSTER_ART coopArt
#define ALTERNATE_FACE coopAlternate
#define ROSTER coopRoster
#define INDEX(player) current->cursor[player]
#define IS_RIKIMARU(player) (!coopRoster[INDEX(player)].character)
enum { Characters = 3, Portrait = 8, Name = 10, Prompts = 13, SpriteCount = 15 };
#endif

#define HIDE_FACE(s) \
    (s).uv[1].v = 0; \
    (s).uv[1].u = 0; \
    (s).uv[0].v = 0; \
    (s).uv[0].u = 0

#define LOCKED_FACE(s) \
    (s).uv[0].u = (400 << 4) + 8; \
    (s).uv[0].v = (320 << 4) + 8; \
    (s).uv[1].u = (455 << 4) + 8; \
    (s).uv[1].v = (375 << 4) + 8

#define SET_PORTRAIT() \
    sprite->texture = INDEX(i) + 83; \
    if (IS_RIKIMARU(i) && !(extraFlags & 1)) \
        sprite->texture = 103

#define CONFIRM_PORTRAIT() \
    sprite = &current->art.sprites[i + Portrait]; \
    sprite->corners[0].x = (ROSTER_ART[i + Portrait].x + 1728) << 4; \
    sprite->corners[1].x = sprite->corners[0].x + sprite->width; \
    SET_PORTRAIT(); \
    if (i) { \
        point.x = 20; \
        point.y = -126.5f; \
        point.z = -150; \
        point.w = 1; \
    } else { \
        point.x = -20; \
        point.y = -126.5f; \
        point.z = -150; \
        point.w = 1; \
    } \
    current->flames[i] = startPortraitFlame(&point, 14.5f, 180); \
    startFade(4, FromWhite); \
    playChannelEffect(39, 2, 0x3fff, 0x3fff); \
    current->confirmed[i] = 1

#define CANCEL_PORTRAIT() \
    playChannelEffect(52, 1, 0x3fff, 0x3fff); \
    current->confirmed[i] = 0; \
    destroyTask(current->flames[i])

// Versus also uses the temporary cursor to walk past empty grid cells.
#if VERSUS
#define REMOTE_CURSOR next
#define READ_CHOICE() next
#else
#define REMOTE_CURSOR choice
#define READ_CHOICE() remoteMenuChoice()
#endif

#define SYNC_ROSTER(local, peer) \
    if (playerFramesReady) { \
        REMOTE_CURSOR = remoteMenuChoice(); \
        if (current->cursor[peer] != REMOTE_CURSOR) { \
            playChannelEffect(38, 1, 0x3fff, 0x3fff); \
            current->cursor[peer] = remoteMenuChoice(); \
            tap[peer] |= cancelButton; \
        } \
        current->cursor[peer] = READ_CHOICE(); \
        if (sessionSignals() & 8) { \
            current->cursor[peer] = remoteMenuChoice(); \
            tap[peer] |= confirmButton; \
            clearSessionSignal(8); \
        } \
        if (sessionSignals() & 16) { \
            current->cursor[peer] = remoteMenuChoice(); \
            tap[peer] |= cancelButton; \
            clearSessionSignal(16); \
        } \
        --playerFramesReady; \
    } \
    if (current->phase < 200) \
        sendMenuChoice(current->cursor[local], tap[local] & confirmButton, tap[local] & cancelButton, 0)

#if VERSUS
void selectVersusRoster(void *data)
#else
void selectCoopRoster(void *data)
#endif
{
#if !VERSUS
    short choice;
#endif
    SpriteLayout *layoutPtr;
    float theta;
    FallingPanel *falling;
#if VERSUS
    signed char extraFlags;
    unsigned tap[2];
#else
    unsigned tap[2];
    signed char extraFlags;
#endif
    int numButtons;
    SpritePacket *sprite;
    SpritePacket *spriteOut;
#if VERSUS
    short next;
#endif
    unsigned mask;
    int i;
    unsigned held[2];
    int x, dy;
    MultiplayerMenu *current = (MultiplayerMenu *)data;
    Vec4 point;

    spriteOut = spriteBuffer;
    if (onlineSessionActive()) {
        if (isSessionHost()) {
            held[0] = menuButtons[0];
            tap[0] = pressedButtons[0];
            held[1] = 0;
            tap[1] = 0;
        } else {
            held[0] = 0;
            tap[0] = 0;
            held[1] = menuButtons[0];
            tap[1] = pressedButtons[0];
        }
    } else {
        held[0] = menuButtons[0];
        tap[0] = pressedButtons[0];
        held[1] = menuButtons[1];
        tap[1] = pressedButtons[1];
    }
    if (menuInputBlocked()) {
        held[0] = 0;
        tap[0] = 0;
        held[1] = 0;
        tap[1] = 0;
    }
    if (sessionExitRequested()) {
        setSessionExit(0);
        current->phase = 200;
    }
    if (onlineSessionActive()) {
        extraFlags = sessionCharacterFlags;
        mask = sessionRosterMask;
    } else {
        extraFlags = progress.flags[1];
        mask = progress.unlocks;
    }
#if VERSUS
    if (onlineSessionActive() && current->phase == 11) {
#else
    if (onlineSessionActive() && current->phase >= 11) {
#endif
        if (isSessionHost()) {
            SYNC_ROSTER(0, 1);
        } else {
            SYNC_ROSTER(1, 0);
        }
    }

    switch (current->phase) {
    case 0:
        finishFade(FromBlack);
        sprite = current->art.sprites;
        layoutPtr = ROSTER_ART;
#if VERSUS
        versusGrid[16] = 16;
        versusGrid[19] = 17;
#endif
        for (i = 0; i < SpriteCount; ++i) {
            buildSprite(sprite, layoutPtr);
            if (i == 1 && !(extraFlags & 1))
                buildSprite(sprite, &ALTERNATE_FACE);
            if (i >= 1 && i <= Characters && !(mask & (1 << (i - 1)))) {
#if VERSUS
                // The two dog cells disappear completely while locked.
                switch (i) {
                case 17:
                    HIDE_FACE(*sprite);
                    versusGrid[16] = -1;
                    break;
                case 18:
                    HIDE_FACE(*sprite);
                    versusGrid[19] = -1;
                    break;
                default:
                    LOCKED_FACE(*sprite);
                }
#else
                LOCKED_FACE(*sprite);
#endif
            }
            ++sprite;
            ++layoutPtr;
        }
        for (i = 0; i < 2; ++i) {
            current->confirmed[i] = 0;
            current->previous[i] = -1;
        }
#if VERSUS
        current->cursor[0] = 1;
        current->cursor[1] = 2;
#endif
        if (onlineSessionActive()) {
            if (isSessionHost())
                receiveMenuCursor(current->cursor[1]);
            else
                receiveMenuCursor(current->cursor[0]);
            clearSessionSignal(8);
            clearSessionSignal(16);
            clearSessionSignal(32);
        }
#if !VERSUS
        current->cursor[0] = 0;
        current->cursor[1] = 1;
#endif
        current->offset = 320;
        ++current->phase;
    case 1:
        // Each tile flies toward the center along its own radial line.
        sprite = &current->art.sprites[1];
        layoutPtr = &ROSTER_ART[1];
        for (i = 1; i < Name + 2; ++i) {
            theta = headingXZ((float)(320 - (layoutPtr->x + (layoutPtr->width >> 1))),
                              (float)(256 - (layoutPtr->y + (layoutPtr->height >> 1))));
            x = (int)(-sine(theta) * current->offset) + layoutPtr->x;
            dy = (int)(-cosine(theta) * current->offset) + layoutPtr->y;
            sprite->corners[0].x = (x + 1728) << 4;
            sprite->corners[0].y = ((dy >> 1) + 1936) << 4;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
            sprite->corners[1].y = sprite->corners[0].y + sprite->height;
            ++sprite;
            ++layoutPtr;
        }
#if VERSUS
        current->offset -= 24;
        if (current->offset <= -48)
#else
        current->offset -= 32;
        if (current->offset <= 0)
#endif
            current->phase = 10;
        break;
    case 5:
        if (sessionSignals() & 0x100) {
            clearSessionSignal(0x100);
            current->timer = 0;
            current->phase = 11;
#if VERSUS
            current->confirmed[0] = 0;
            current->confirmed[1] = 0;
            current->cursor[0] = 1;
            current->cursor[1] = 2;
            clearSessionSignal(8);
            clearSessionSignal(16);
            break;
#endif
        }
        if (current->timer++ > 300) {
            current->timer = 0;
            queueSessionSignal(0x100);
        }
        break;
    case 10:
        sprite = &current->art.sprites[1];
        layoutPtr = &ROSTER_ART[1];
        for (i = 1; i < Name + 2; ++i) {
            sprite->corners[0].x = (layoutPtr->x + 1728) << 4;
            sprite->corners[0].y = ((layoutPtr->y >> 1) + 1936) << 4;
            sprite->corners[1].x = sprite->corners[0].x + (layoutPtr->width << 4);
            sprite->corners[1].y = sprite->corners[0].y + ((layoutPtr->height >> 1) << 4);
            ++sprite;
            ++layoutPtr;
        }
        if (onlineSessionActive()) {
            queueSessionSignal(0x100);
            current->timer = 0;
            current->phase = 5;
        } else {
            ++current->phase;
        }
        // Process both cursors once even when waiting for the peer.
    case 11:
        for (i = 0; i < 2; ++i) {
            if (tap[i] & cancelButton) {
                if (current->confirmed[i]) {
                    if (onlineSessionActive()) {
                        if ((isSessionHost() && !i) || (!isSessionHost() && i == 1))
                            sendMenuChoice(current->cursor[i], 0, 1, 1);
                        clearSessionSignal(32);
                        CANCEL_PORTRAIT();
                    } else {
                        CANCEL_PORTRAIT();
                    }
                } else if (!onlineSessionActive()) {
                    current->phase = 200;
                    goto inputDone;
                }
            }
            if (current->confirmed[i])
                continue;
#if VERSUS
            if (held[i] & Left) {
                playChannelEffect(38, 1, 0x3fff, 0x3fff);
                do {
                    next = current->cursor[i];
                    --next;
                    current->cursor[i] = (current->cursor[i] & 0xfffc) | (next & 3);
                } while (INDEX(i) < 0);
            }
            if (held[i] & Right) {
                playChannelEffect(38, 1, 0x3fff, 0x3fff);
                do {
                    next = current->cursor[i];
                    ++next;
                    current->cursor[i] = (current->cursor[i] & 0xfffc) | (next & 3);
                } while (INDEX(i) < 0);
            }
            if (held[i] & Up) {
                playChannelEffect(38, 1, 0x3fff, 0x3fff);
                do {
                    current->cursor[i] -= 4;
                    if (current->cursor[i] < 0)
                        current->cursor[i] += 24;
                } while (INDEX(i) < 0);
            }
            if (held[i] & Down) {
                playChannelEffect(38, 1, 0x3fff, 0x3fff);
                do {
                    current->cursor[i] += 4;
                    if (current->cursor[i] >= 24)
                        current->cursor[i] -= 24;
                } while (INDEX(i) < 0);
            }
            x = (current->cursor[i] & 3) * 52;
            dy = (current->cursor[i] >> 2) * 52;
            sprite = &current->art.sprites[i + 21];
            sprite->corners[0].x = (x + i * 30 + 182 + 1728) << 4;
            sprite->corners[0].y = (((dy + i * 64 + 60) >> 1) + 1936) << 4;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
            sprite->corners[1].y = sprite->corners[0].y + sprite->height;
            sprite = &current->art.sprites[i + 23];
            sprite->corners[0].x = (x + i * 4 + 242 + 1728) << 4;
            sprite->corners[0].y = (((dy + i * 40 + 20) >> 1) + 1936) << 4;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
            sprite->corners[1].y = sprite->corners[0].y + sprite->height;
#else
            if (held[i] & Left) {
                playChannelEffect(38, 1, 0x3fff, 0x3fff);
                if (--current->cursor[i] < 0)
                    current->cursor[i] = 2;
            }
            if (held[i] & Right) {
                playChannelEffect(38, 1, 0x3fff, 0x3fff);
                if (++current->cursor[i] > 2)
                    current->cursor[i] = 0;
            }
            x = current->cursor[i] * 52;
            sprite = &current->art.sprites[i + 4];
            sprite->corners[0].x = (x + i * 30 + 208 + 1728) << 4;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
            sprite = &current->art.sprites[i + 6];
            sprite->corners[0].x = (x + i * 3 + 269 + 1728) << 4;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
#endif
            sprite = &current->art.sprites[i + Name];
            if (mask & (1 << INDEX(i))) {
#if VERSUS
                // The two extra names sit outside the two nine-row columns.
                if (INDEX(i) == 18) {
                    sprite->uv[0].u = (400 << 4) + 8;
                    sprite->uv[0].v = (48 << 4) + 8;
                    sprite->uv[1].u = sprite->uv[0].u + sprite->width - 16;
                    sprite->uv[1].v = sprite->uv[0].v + sprite->height * 2 - 16;
                } else if (INDEX(i) == 19) {
                    sprite->uv[0].u = (400 << 4) + 8;
                    sprite->uv[0].v = (384 << 4) + 8;
                    sprite->uv[1].u = sprite->uv[0].u + sprite->width - 16;
                    sprite->uv[1].v = sprite->uv[0].v + sprite->height * 2 - 16;
                } else {
                    sprite->uv[0].u = ((INDEX(i) / 9 * 200) << 4) + 8;
                    sprite->uv[0].v = ((INDEX(i) % 9 * 48) << 4) + 8;
                    sprite->uv[1].u = sprite->uv[0].u + sprite->width - 16;
                    sprite->uv[1].v = sprite->uv[0].v + sprite->height * 2 - 16;
                }
#else
                sprite->uv[0].u = 8;
                sprite->uv[0].v = ((INDEX(i) * 48) << 4) + 8;
                sprite->uv[1].u = sprite->uv[0].u + sprite->width - 16;
                sprite->uv[1].v = sprite->uv[0].v + sprite->height * 2 - 16;
#endif
            } else {
                HIDE_FACE(*sprite);
            }
            if (tap[i] & confirmButton) {
#if VERSUS
                if (mask & (1 << INDEX(i))) {
#else
                if ((mask & (1 << INDEX(i))) &&
                    (current->cursor[0] != current->cursor[1] || !current->confirmed[i ^ 1])) {
#endif
                    if (onlineSessionActive()) {
                        if ((isSessionHost() && !i) || (!isSessionHost() && i == 1)) {
                            sendMenuChoice(current->cursor[i], 1, 0, 1);
                            current->timer = 0;
                        }
                        CONFIRM_PORTRAIT();
                    } else {
                        CONFIRM_PORTRAIT();
                    }
                } else {
                    playChannelEffect(20, 1, 0x3fff, 0x3fff);
                }
            }
        }
        if (current->confirmed[0] && current->confirmed[1]) {
            if (onlineSessionActive()) {
                if (sessionSignals() & 32) {
#if !VERSUS
                    current->timer = 20;
#endif
                    current->phase = 100;
                    clearSessionSignal(32);
                    clearSessionSignal(0x100);
                    queueSessionSignal(32);
                } else if (current->timer++ > 20) {
                    current->timer = 0;
                    queueSessionSignal(32);
                }
            } else {
#if !VERSUS
                current->timer = 20;
#endif
                current->phase = 100;
            }
        }
    inputDone:
        break;
#if VERSUS
    case 12:
        if (onlineSessionActive()) {
            if (sessionSignals() & 32) {
                current->phase = 100;
                clearSessionSignal(8);
                clearSessionSignal(16);
                clearSessionSignal(32);
                clearSessionSignal(0x100);
                queueSessionSignal(32);
            } else if (current->timer++ > 20) {
                current->timer = 0;
                queueSessionSignal(32);
            }
        } else {
            current->phase = 100;
        }
        break;
#endif
    case 100:
        // Replace the stationary faces with independently falling panels.
        sprite = &current->art.sprites[1];
        for (i = 1; i <= Characters + 2; ++i) {
            HIDE_FACE(*sprite);
            ++sprite;
        }
        layoutPtr = &ROSTER_ART[1];
#if VERSUS
        for (i = 0; i <= 19; ++i) {
#else
        for (i = 0; i < 3; ++i) {
#endif
            falling = (FallingPanel *)createTask(dropRosterPanel, 24000, sizeof(FallingPanel), "Panel");
            buildSprite(&falling->sprite, layoutPtr);
            if (!i && !(extraFlags & 1))
                buildSprite(&falling->sprite, &ALTERNATE_FACE);
            if (!(mask & (1 << i))) {
#if VERSUS
                if (i < 16 || i > 17) {
                    LOCKED_FACE(falling->sprite);
                } else {
                    HIDE_FACE(falling->sprite);
                }
#else
                LOCKED_FACE(falling->sprite);
#endif
            }
            falling->menu = current;
            falling->phase = 0;
            falling->speed = ROSTER[i].speed;
            falling->delay = ROSTER[i].delay;
            ++layoutPtr;
        }
        current->timer = 20;
        current->offset = 256;
        ++current->phase;
    case 101:
        if (--current->timer > 0)
            break;
        for (i = 0; i < 2; ++i) {
            sprite = &current->art.sprites[i + Portrait];
            sprite->corners[0].x += i ? -current->offset : current->offset;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
        }
        current->offset -= 32;
        if (current->offset < 0) {
            current->timer = 60;
            ++current->phase;
        }
        break;
    case 102:
        if (--current->timer > 0)
            break;
        for (i = 0; i < 2; ++i) {
            sprite = &current->art.sprites[i + Portrait];
            sprite->corners[0].x += i ? -512 : 512;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
            sprite = &current->art.sprites[i + Name];
            sprite->corners[0].x += i ? -512 : 512;
            sprite->corners[1].x = sprite->corners[0].x + sprite->width;
            current->flames[i]->origin.x += i ? -4.0f : 4.0f;
        }
        if (current->art.sprites[Name].corners[0].x > (2528 << 4)) {
            for (i = 0; i < 2; ++i) {
                missionStats[i].character = ROSTER[INDEX(i)].character;
                if (current->flames[i])
                    destroyTask(current->flames[i]);
                current->flames[i] = 0;
            }
            setMenuRepeatBlock(0);
            clearSessionSignal(0x100);
            current->phase = 0;
            current->update = selectMultiplayerStage;
        }
        break;
    case 200:
        if (musicState() == MusicPlaying && !fadeMusic(550))
            break;
        startFade(20, ToBlack);
        ++current->phase;
    case 201:
        if (!fadeComplete())
            break;
        for (i = 0; i < 2; ++i) {
            if (current->flames[i])
                destroyTask(current->flames[i]);
        }
        destroyTask(stageWind);
        stageWind = 0;
        stopMenuSmoke(current->smoke);
        textureCache.releaseGroup("multi_back_E.con");
        textureCache.releaseGroup("multi_chara_E.con");
        textureCache.releaseGroup("multi_mission_E.con");
#if !VERSUS
        for (i = 0; i < 33; ++i)
            resourcePool.release(&current->art.pages[i]);
#endif
        *current->result = 2;
        destroyTask(current);
        return;
    }

    // Slide unlocked portraits in from opposite sides as the cursor moves.
    for (i = 0; i < 2; ++i) {
        if (current->confirmed[i])
            continue;
        sprite = &current->art.sprites[i + Portrait];
        SET_PORTRAIT();
        x = (ROSTER_ART[i + Portrait].x + 1728) << 4;
        if (current->cursor[i] != current->previous[i])
            sprite->corners[0].x = (i ? 4096 : -4096) + x;
        if (mask & (1 << INDEX(i))) {
            sprite->corners[0].x += i ? -512 : 512;
            if ((!i && sprite->corners[0].x > x) || (i && sprite->corners[0].x < x))
                sprite->corners[0].x = x;
        }
        sprite->corners[1].x = sprite->corners[0].x + sprite->width;
        current->previous[i] = current->cursor[i];
    }
    sprite = current->art.sprites;
    for (i = 0; i < Name; ++i) {
        *spriteOut = *sprite;
        ++sprite;
        prepareSprite(spriteOut, 2);
        uploadResultPage(current->legacySlots[spriteOut->texture], 0);
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, spriteOut->texture);
        packetCursor = submitSprite(packetCursor, spriteOut);
        packetCursor = packetState(packetCursor, 0);
    }
    for (i = Name; i < Prompts; ++i) {
        *spriteOut = *sprite;
        ++sprite;
        prepareSprite(spriteOut, 2);
        uploadResultPage(current->legacySlots[spriteOut->texture], 0);
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, spriteOut->texture);
        packetCursor = submitSprite(packetCursor, spriteOut);
        packetCursor = packetState(packetCursor, 1);
    }
    if (isSessionConnected()) {
        if (current->phase < 11)
            numButtons = 0;
        else
            numButtons = 1;
    } else {
        numButtons = 2;
    }
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    for (i = Prompts; i < numButtons + Prompts; ++i) {
        *spriteOut = *sprite;
        ++sprite;
        prepareSprite(spriteOut, 2);
        packetCursor = setPacketTexture(packetCursor, spriteOut->texture);
        packetCursor = submitSprite(packetCursor, spriteOut);
    }
    packetCursor = packetState(packetCursor, 1);
    if (playerPort[1] == UnassignedPort && !onlineSessionActive()) {
        if (!padDialogOpen) {
            openDialog(&padDialog, warningLayouts, 0x8fffffd, 10);
            padDialogOpen = 1;
        } else if (drawDialog(&padDialog)) {
            sprite = spriteBuffer;
            buildSprite(sprite, &missingPadArt);
            setPacketTexture(0, missingPadArt.texture);
            submitSprite(0, sprite);
        }
    }
}
