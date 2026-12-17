#include "hosted_match.h"
#include "friend_menu.h"
#include "input.h"
#include "linkage.h"
#include "packet_api.h"

DATA_SECTION int advertisingSession = 0;
DATA_SECTION int voiceMaskIndex = 0;

LobbyPanelTask *openPresenceMenu(int *result)
{
    LobbyPanelTask *task = (LobbyPanelTask *)createTask(updatePresenceMenu, 30003,
                                                       sizeof(LobbyPanelTask), "LMain");
    task->result = result;
    task->phase = 0;
    return task;
}

void updatePresenceMenu(void *data)
{
    LobbyPanelTask *current = (LobbyPanelTask *)data;
    unsigned buttons, controls;
    SpritePacket *label;

    if (!menuRepeatBlocked)
        current->phase = 1000;
    buttons = localMenuButtons;
    controls = localPressedButtons;
    switch (current->phase) {
    case 0:
        current->cursor = 0;
        ++current->phase;
        break;
    case 1:
        openLobbyDialog(6, 2);
        current->phase = 10;
        break;
    case 10:
        if (drawLobbyDialog(2)) {
            for (int i = 0; i < 2; ++i) {
                label = &current->sprites[current->count++];
                buildSprite(label, &friendMenuArt[FirstPresenceChoice + i]);
                if (current->cursor == i)
                    label->rgba = 0x80808080;
            }
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[23]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[24]);
        }
        if (buttons & Up) {
            --current->cursor;
            if (current->cursor < 0)
                current->cursor = 0;
        } else if (buttons & Down) {
            ++current->cursor;
            if (current->cursor >= 1)
                current->cursor = 1;
        }
        if (controls & ButtonB) {
            *current->result = 10;
            current->phase = 1000;
            break;
        }
        if (controls & ButtonA) {
            if (current->cursor == 0)
                showPresence = 1;
            else if (current->cursor == 1)
                showPresence = 0;
            unsigned flags = 0;
            if (advertisingSession)
                flags |= Playing;
            if (showPresence)
                flags |= Online;
            if (headsetReady)
                flags |= VoiceAvailable;
            if (advertisingSession)
                XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
            else
                XOnlineNotificationSetState(onlinePort, flags, NetworkSessionId(), 0, 0);
            *current->result = 10;
            current->phase = 1000;
            break;
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
    }
#include "submit_lobby_sprites.inl"
}

LobbyPanelTask *openVoiceMenu(int *result)
{
    LobbyPanelTask *task = (LobbyPanelTask *)createTask(updateVoiceMenu, 30003,
                                                       sizeof(LobbyPanelTask), "LMain");
    task->result = result;
    task->phase = 0;
    return task;
}

// The arrows and mode labels use the same origin on the sprite sheet.
#define OFFSET_LABEL(dx, dy) \
    label->corners[0].x += (dx) << 4; \
    label->corners[1].x += (dx) << 4; \
    label->corners[0].y += (dy) << 4; \
    label->corners[1].y += (dy) << 4

#define VOICE_ARROWS(row) \
    label = &current->sprites[current->count++]; \
    buildSprite(label, &lobbyDialogLayouts[28]); \
    OFFSET_LABEL(334, row); \
    label = &current->sprites[current->count++]; \
    buildSprite(label, &lobbyDialogLayouts[29]); \
    OFFSET_LABEL(450, row)

void updateVoiceMenu(void *data)
{
    LobbyPanelTask *current = (LobbyPanelTask *)data;
    unsigned buttons, controls;
    SpritePacket *label;

    if (!menuRepeatBlocked)
        current->phase = 1000;
    buttons = localMenuButtons;
    controls = localPressedButtons;
    switch (current->phase) {
    case 0:
        current->cursor = 0;
        ++current->phase;
        break;
    case 1:
        openLobbyDialog(6, 2);
        current->phase = 10;
        break;
    case 10:
    case 11:
        if (drawLobbyDialog(2)) {
            for (int i = 0; i < 2; ++i) {
                label = &current->sprites[current->count++];
                buildSprite(label, &friendMenuArt[VoiceModeLabel + i]);
                if (current->cursor == i)
                    label->rgba = 0x80808080;
            }
            label = &current->sprites[current->count++];
            buildSprite(label, &friendMenuArt[FirstVoiceMode + voiceMode]);
            OFFSET_LABEL(358, 90);
            if (current->phase == 11 && current->cursor == 0) {
                label->rgba = 0x80808080;
                VOICE_ARROWS(90);
            } else
                label->rgba = 0x40808080;

            label = &current->sprites[current->count++];
            buildSprite(label, &friendMenuArt[FirstMask + voiceMaskIndex]);
            if (current->phase == 11 && current->cursor == 1) {
                label->rgba = 0x80808080;
                VOICE_ARROWS(102);
            } else
                label->rgba = 0x40808080;

            buildSprite(&current->sprites[current->count++], &lobbyPrompts[23]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[24]);
        }

        if (current->phase == 10) {
            if (buttons & Up) {
                --current->cursor;
                if (current->cursor < 0)
                    current->cursor = 0;
            } else if (buttons & Down) {
                ++current->cursor;
                if (current->cursor >= 1)
                    current->cursor = 1;
            }
        } else {
            if (current->cursor == 0) {
                if (buttons & Left)
                    --voiceMode;
                else if (buttons & Right)
                    ++voiceMode;
                voiceMode = (voiceMode + 3) % 3;
            } else {
                if (buttons & Left)
                    --voiceMaskIndex;
                else if (buttons & Right)
                    ++voiceMaskIndex;
                voiceMaskIndex = (voiceMaskIndex + 5) % 5;
            }
        }

        if (controls & ButtonB) {
            if (current->phase == 10) {
                *current->result = 10;
                current->phase = 1000;
            } else {
                if (current->cursor == 0)
                    voiceMode = current->previousValue;
                else
                    voiceMaskIndex = current->previousValue;
                --current->phase;
            }
            break;
        }
        if (controls & ButtonA) {
            if (current->phase == 10) {
                if (current->cursor == 0)
                    current->previousValue = voiceMode;
                else
                    current->previousValue = voiceMaskIndex;
                ++current->phase;
            } else {
                if (voiceActive) {
                    if (current->cursor == 0)
                        updateVoiceChat();
                    else if (current->cursor == 1)
                        voiceService.setMask(onlinePort, &voiceMasks[voiceMaskIndex]);
                    --current->phase;
                } else if (!voiceDisabled) {
                    unsigned flags = 0;
                    if (advertisingSession)
                        flags |= Playing;
                    if (showPresence)
                        flags |= Online;
                    if (voiceMode == VoiceOnHeadset)
                        flags |= VoiceAvailable;
                    else if (voiceMode == VoiceOnSpeakers)
                        flags |= VoiceAvailable;
                    if (advertisingSession)
                        XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
                    else
                        XOnlineNotificationSetState(onlinePort, flags, NetworkSessionId(), 0, 0);
                    --current->phase;
                } else {
                    voiceMode = VoiceOff;
                    --current->phase;
                }
            }
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }
#include "submit_lobby_sprites.inl"
}

#undef VOICE_ARROWS
#undef OFFSET_LABEL
