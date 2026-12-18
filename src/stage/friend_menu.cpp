#include "friend_menu.h"
#include "game_state.h"
#include "input.h"
#include "linkage.h"
#include "packet_api.h"

DATA_SECTION int friendMenuExit = 0;
DATA_SECTION int confirmedExit = 0;

enum FriendMenuOption {
    SessionHeading = 0, LobbyHeading = 8,
    FriendsOption = 19, OpponentsOption, RecentOption, PresenceOption, VoiceOption,
    LeaveLobbyOption, LeaveSessionOption, FirstPresenceLabel = 62
};

FriendMenu *openFriendMenu(int *result)
{
    FriendMenu *task = (FriendMenu *)createTask(updateFriendMenu, 30002,
                                               sizeof(FriendMenu), "LMain");
    task->result = result;
    task->phase = 0;
    menuRepeatBlocked = 1;
    return task;
}

#define BUILD_OPTION(art) \
    label = &current->sprites[current->count++]; \
    buildSprite(label, &friendMenuArt[art])

#define SHOW_INDICATOR(icon) \
    label = &current->indicator; \
    buildSprite(label, &friendMenuArt[FirstPlayerIcon + (icon)]); \
    label->corners[0].x += 368 << 4; \
    label->corners[1].x += 368 << 4; \
    label->corners[0].y += 78 << 4; \
    label->corners[1].y += 78 << 4; \
    packetCursor = setPacketTexture(packetCursor, current->indicator.texture); \
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent); \
    packetCursor = submitSprite(packetCursor, &current->indicator)

void updateFriendMenu(void *data)
{
    FriendMenu *current = (FriendMenu *)data;
    int open = 0;
    unsigned input, controls;
    int option;
    SpritePacket *label;

    if (!menuRepeatBlocked)
        current->phase = 1000;
    if ((gameFlags & 0x01000000) || holdFade) {
        input = 0;
        controls = 0;
    } else {
        input = localMenuButtons;
        controls = localPressedButtons;
    }
    switch (current->phase) {
    case 0:
        friendMenuExit = 0;
        ++current->phase;
        break;
    case 1:
        openLobbyDialog(1, 1);
        current->cursor = 0;
        current->phase = 10;
        break;
    case 10:
        open = drawLobbyDialog(1);
        if (open) {
            if (onlineSessionActive())
                buildSprite(&current->heading, &friendMenuArt[SessionHeading]);
            else
                buildSprite(&current->heading, &friendMenuArt[LobbyHeading]);

            option = 0;
            BUILD_OPTION(FriendsOption);
            if (current->cursor == option++)
                label->rgba = 0x80808080;

            if (onlineSessionActive()) {
                BUILD_OPTION(OpponentsOption);
            } else {
                BUILD_OPTION(RecentOption);
            }
            if (current->cursor == option++)
                label->rgba = 0x80808080;

            BUILD_OPTION(PresenceOption);
            if (current->cursor == option++)
                label->rgba = 0x80808080;
            BUILD_OPTION(VoiceOption);
            if (current->cursor == option++)
                label->rgba = 0x80808080;

            if (onlineSessionActive()) {
                BUILD_OPTION(LeaveSessionOption);
            } else {
                BUILD_OPTION(LeaveLobbyOption);
            }
            if (current->cursor == option++)
                label->rgba = 0x80808080;

            buildSprite(&current->sprites[current->count++], &lobbyPrompts[17]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[18]);
            buildSprite(&current->sprites[current->count++],
                        &friendMenuArt[FirstPresenceLabel + showPresence]);
            BUILD_OPTION(FirstVoiceMode + voiceMode);
            label->corners[0].x += 342 << 4;
            label->corners[1].x += 342 << 4;
            label->corners[0].y += 134 << 4;
            label->corners[1].y += 134 << 4;
        }
        if (input & Up) {
            --current->cursor;
            if (current->cursor < 0)
                current->cursor = 0;
        } else if (input & Down) {
            ++current->cursor;
            if (current->cursor >= 4)
                current->cursor = 4;
        }
        if (controls & ButtonB) {
            *current->result = 10;
            current->phase = 1000;
            break;
        }
        if (controls & ButtonA) {
            switch (current->cursor) {
            case 0:
                current->phase = 20;
                break;
            case 1:
                current->phase = 30;
                break;
            case 2:
                current->phase = 40;
                break;
            case 3:
                current->phase = 50;
                break;
            case 4:
                openLobbyDialog(0, 2);
                current->phase = 60;
            }
        }
        break;
    case 20:
        open = drawLobbyDialog(1);
        current->answer = 0;
        openFriendList(&current->answer);
        ++current->phase;
        break;
    case 21:
        drawLobbyDialog(1);
        if (current->answer == 10)
            current->phase = 10;
        else if (current->answer == 15) {
            ++current->phase;
            current->count = 0;
        }
        break;
    case 30:
        open = drawLobbyDialog(1);
        current->answer = 0;
        openRecentList(&current->answer);
        ++current->phase;
        break;
    case 31:
        drawLobbyDialog(1);
        if (current->answer == 10)
            current->phase = 10;
        break;
    case 40:
        open = drawLobbyDialog(1);
        current->answer = 0;
        openPresenceMenu(&current->answer);
        ++current->phase;
        break;
    case 41:
        drawLobbyDialog(1);
        if (current->answer == 10)
            current->phase = 10;
        break;
    case 50:
        open = drawLobbyDialog(1);
        current->answer = 0;
        openVoiceMenu(&current->answer);
        ++current->phase;
        break;
    case 51:
        drawLobbyDialog(1);
        if (current->answer == 10)
            current->phase = 10;
        break;
    case 60:
        current->phase = 70;
        break;
    case 61:
        if (current->timer++ > 10) {
            friendMenuExit = 1;
            *current->result = 100;
            current->phase = 1000;
        }
        break;
    case 70:
        open = drawLobbyDialog(2);
        if (open) {
            if (onlineSessionActive())
                buildSprite(&current->sprites[current->count++], &lobbyDialogLayouts[51]);
            else
                buildSprite(&current->sprites[current->count++], &lobbyDialogLayouts[17]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[0]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[9]);
        }
        if (controls & ButtonB)
            current->phase = 10;
        if (controls & ButtonA) {
            current->timer = 0;
            ++current->phase;
        }
        break;
    case 71:
        if (current->timer++ > 10) {
            friendMenuExit = 1;
            confirmedExit = 1;
            *current->result = 100;
            current->phase = 1000;
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

    if (current->phase < 20 && open) {
        if (hasIncomingInvite() && !joiningInvite) {
            SHOW_INDICATOR(IncomingInvite);
        } else if (hasFriendRequest()) {
            SHOW_INDICATOR(IncomingRequest);
        }
    }
    if (current->phase < 60) {
        packetCursor = setPacketTexture(packetCursor, current->heading.texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, &current->heading);
    }
    for (int slot = 0; slot < current->count; ++slot) {
        label = &current->sprites[slot];
        packetCursor = setPacketTexture(packetCursor, label->texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, label);
    }
    if (current->phase == 10 || current->phase >= 60)
        current->count = 0;
}

#undef SHOW_INDICATOR
#undef BUILD_OPTION
