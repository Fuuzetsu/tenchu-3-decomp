#include "audio.h"
#include "character.h"
#include "fade.h"
#include "save.h"
#include "save_task.h"
#include "title.h"
#include "packet_api.h"
#include "texture_cache.h"

#define DISPLAY_SPRITE() \
    packetCursor = setPacketTexture(packetCursor, part->texture); \
    packetCursor = submitSprite(packetCursor, part)

#define TITLE_SPRITE(index) \
    part = &menu->sprites[index]; \
    DISPLAY_SPRITE()

#define SELECT_MENU_ROW() \
    choice = (menu->previous + (drawItem - 2) + (limit + 1)) % (limit + 1); \
    if (limit == 4 && choice == 4) \
        part = &menu->sprites[choice + 7]; \
    else \
        part = &menu->sprites[choice + 6]; \
    part->corners[0].y = (((drawItem * 30 + menu->scrollY + 210) >> 1) + 1936) << 4; \
    part->corners[1].y = part->corners[0].y + part->height

#define ITEM_TINT (choice == 1 && !hasTwoControllers() ? 0x404040 : 0x808080)
#define SCROLL_ROWS(enter, leave, hiddenRow) \
    if (drawItem == enter) \
        part->rgba = (menu->progress << 24) | (part->rgba & ITEM_TINT); \
    else if (drawItem == leave) \
        part->rgba = ((64 - menu->progress) << 24) | (part->rgba & ITEM_TINT); \
    else if (drawItem == hiddenRow) \
        part->rgba = 0x808080; \
    else \
        part->rgba = choice == 1 && !hasTwoControllers() ? 0x40404040 : 0x40808080

void runLocalizedTitle(void *data)
{
    enum {
        MainList = 4, PlayerChoice = 10, LeaveForSubmenu = 20,
        CloseForSubmenu = 30, LaunchSubmenu = 40, ListDisplay = 2
    };
    TitleTask *menu = (TitleTask *)data;
    int drawItem, choice, music;
    SpritePacket *part;
    int unused = 0;
    short limit;
    (void)unused;

    if (sharedButtons | sharedStickButtons)
        menu->startTime = getTimer(UnpausedFrames);
    limit = progress.missions[Rikimaru][12].rank[0] >= 0 ? 5 : 4;
    switch (menu->phase) {
    case 0:
        if (titleReturn) {
            titleReturn = 0;
            menu->cursor = 3;
            menu->previous = 3;
            menu->music = 26;
            menu->sprites[0].rgba = 0x80181818;
            menu->sprites[6].rgba = 0x80808080;
            menu->sprites[15].rgba = 0x80808080;
            menu->sprites[16].rgba = 0x80808080;
            menu->sprites[17].rgba = 0x80808080;
            for (drawItem = 7; drawItem <= 12; ++drawItem)
                menu->sprites[drawItem].rgba = 0x40808080;
            menu->display = 2;
            changeGameMode(15);
            menu->phase = LaunchSubmenu;
            return;
        }
        if (fadeComplete()) {
            menu->startTime = getTimer(UnpausedFrames);
            ++menu->phase;
        }
        break;
    case 1:
        playerPort[0] = playerPort[1] = UnassignedPort;
        if (getTimer(UnpausedFrames) - menu->startTime >= menu->timeout) {
            menu->result = -2;
            menu->phase = 100;
            break;
        }
        if (sharedPressed & Start) {
            menu->progress = 0;
            menu->previous = 0;
            menu->scrollY = 0;
            menu->display = 1;
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            ++menu->phase;
        }
        break;
    case 2:
        menu->sprites[0].rgba -= 0x0d0d0d;
        menu->sprites[6].rgba += 0x10000000;
        menu->sprites[15].rgba += 0x10000000;
        menu->sprites[16].rgba += 0x10000000;
        menu->sprites[17].rgba += 0x10000000;
        for (drawItem = 7; drawItem <= 12; ++drawItem)
            menu->sprites[drawItem].rgba += 0x08000000;
        if (menu->sprites[6].rgba == 0x80808080) {
            menu->display = 2;
            ++menu->phase;
            beginLoadWarning();
        }
        break;
    case 3:
        if (!activeSaveTask)
            ++menu->phase;
        else
            ++menu->startTime;
        break;
#define LAST_ITEM limit
#include "menu_flow.inl"
#undef LAST_ITEM
    }

    switch (menu->display) {
    case 0:
        if (menu->blink) {
            menu->opacity += 3;
            if (menu->opacity >= 128) {
                menu->opacity = 128;
                menu->blink = 0;
            }
        } else {
            menu->opacity -= 3;
            if (menu->opacity <= 0) {
                menu->opacity = 0;
                menu->blink = 1;
            }
        }
        menu->sprites[5].rgba = (truncateFloat(menu->opacity) << 24) | 0x808080;
        packetCursor = resetPacketBlend(packetCursor);
        TITLE_SPRITE(0);
        TITLE_SPRITE(5);
        packetCursor = packetState(packetCursor, 0);
        break;
    case 1:
        packetCursor = resetPacketBlend(packetCursor);
        TITLE_SPRITE(0);
        for (drawItem = 0; drawItem < 5; ++drawItem) {
            SELECT_MENU_ROW();
            if (drawItem == 0 || drawItem == 4)
                part->rgba = 0x808080;
            DISPLAY_SPRITE();
        }
        TITLE_SPRITE(15);
        TITLE_SPRITE(16);
        TITLE_SPRITE(17);
        packetCursor = packetState(packetCursor, 0);
        break;
    case 2:
        packetCursor = resetPacketBlend(packetCursor);
        TITLE_SPRITE(0);
        for (drawItem = 0; drawItem < 5; ++drawItem) {
            SELECT_MENU_ROW();
            if (menu->scrollY > 0) {
                SCROLL_ROWS(0, 3, 4);
            } else if (menu->scrollY < 0) {
                SCROLL_ROWS(4, 1, 0);
            } else if (drawItem == 0 || drawItem == 4) {
                part->rgba = 0x808080;
            } else {
                part->rgba = menu->previous == choice ? 0x80808080 :
                          choice == 1 && !hasTwoControllers() ? 0x40404040 : 0x40808080;
            }
            DISPLAY_SPRITE();
        }
        TITLE_SPRITE(15);
        TITLE_SPRITE(16);
        TITLE_SPRITE(17);
        packetCursor = packetState(packetCursor, 0);
        break;
    case 3:
        packetCursor = resetPacketBlend(packetCursor);
        TITLE_SPRITE(0);
        for (drawItem = 13; drawItem <= 14; ++drawItem) {
            part = &menu->sprites[drawItem];
            part->rgba = menu->cursor + 13 == drawItem ? 0x80808080 : 0x40808080;
            DISPLAY_SPRITE();
        }
        TITLE_SPRITE(15);
        packetCursor = packetState(packetCursor, 0);
        break;
    }
}
