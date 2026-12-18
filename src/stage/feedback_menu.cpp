#include "friend_menu.h"
#include "debug_text.h"
#include "input.h"
#include "packet_api.h"

extern "C" int sprintf(char *out, const char *format, ...);

void updateFeedback(void *data)
{
    LobbyPanelTask *current = (LobbyPanelTask *)data;
    unsigned buttons, controls;
    SpritePacket *label;
    CalendarTime calendar;
    char buffer[128];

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
        openLobbyDialog(4, 4);
        current->phase = 10;
        break;
    case 10:
        if (drawLobbyDialog(4)) {
            buildSprite(&current->heading, &friendMenuArt[FeedbackHeading]);
            drawColoredText(160, 74, recentPlayers[current->player].name, 7, 0x80326480);
            buffer[0] = 0;
            GetLocalTime(&calendar);
            sprintf(buffer, "Date:%2d/%2d/%4d", calendar.month, calendar.day, calendar.year);
            drawColoredText(366, 76, buffer, 7, 0x80326480);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[FeedbackPositive]);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[FeedbackNegative]);
            for (int i = 0; i < 7; ++i) {
                label = &current->sprites[current->count++];
                buildSprite(label, &friendMenuArt[FirstFeedback + i]);
                if (current->cursor == i)
                    label->rgba = 0x80808080;
            }
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[21]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[22]);
        }
        if (buttons & Up) {
            --current->cursor;
            if (current->cursor < 0)
                current->cursor = 0;
        } else if (buttons & Down) {
            ++current->cursor;
            if (current->cursor >= 7)
                current->cursor = 6;
        }
        // Both tests run. A and B together advance phase 1000 to 1001.
        if (controls & ButtonB) {
            *current->result = 10;
            current->phase = 1000;
        }
        if (controls & ButtonA) {
            current->answer = 0;
            confirmFeedback(&current->answer, current->player, current->cursor);
            ++current->phase;
        }
        break;
    case 11:
        drawLobbyDialog(4);
        if (current->answer == 1)
            current->phase = 10;
        else if (current->answer == 2) {
            startFeedback(current->player, current->cursor);
            *current->result = 10;
            current->phase = 1000;
        }
        break;
    case 12:
        *current->result = 10;
        current->phase = 1000;
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

    packetCursor = setPacketTexture(packetCursor, current->heading.texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitSprite(packetCursor, &current->heading);
#include "submit_lobby_sprites.inl"
}

void updateFeedbackConfirmation(void *data)
{
    LobbyPanelTask *current = (LobbyPanelTask *)data;
    unsigned buttons, controls;
    SpritePacket *label;
    CalendarTime calendar;
    char buffer[128];

    if (!menuRepeatBlocked)
        current->phase = 1000;
    buttons = localMenuButtons;
    controls = localPressedButtons;
    switch (current->phase) {
    case 0:
        openLobbyDialog(3, 5);
        current->phase = 10;
        break;
    case 10:
        if (drawLobbyDialog(5)) {
            buildSprite(&current->heading, &friendMenuArt[ConfirmFeedbackHeading]);
            drawColoredText(160, 91, recentPlayers[current->player].name, 7, 0x80326480);
            buffer[0] = 0;
            GetLocalTime(&calendar);
            sprintf(buffer, "Date:%2d/%2d/%4d", calendar.month, calendar.day, calendar.year);
            drawColoredText(366, 93, buffer, 7, 0x80326480);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[FeedbackPrompt]);
            label = &current->sprites[current->count++];
            buildSprite(label, &friendMenuArt[FirstFeedback + current->category]);
            label->corners[0].x = (1728 + 180) << 4;
            label->corners[1].x = label->corners[0].x + label->width;
            label->corners[0].y = (1936 + 120) << 4;
            label->corners[1].y = label->corners[0].y + label->height;
            label->rgba = 0x80808080;
            buildSprite(&current->sprites[current->count++], &friendMenuArt[FeedbackQuestion]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[19]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[20]);
        }
        if (controls & ButtonB) {
            *current->result = 1;
            current->phase = 1000;
            break;
        }
        if (controls & ButtonA) {
            *current->result = 2;
            current->phase = 1000;
            break;
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

    packetCursor = setPacketTexture(packetCursor, current->heading.texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitSprite(packetCursor, &current->heading);
#include "submit_lobby_sprites.inl"
}
