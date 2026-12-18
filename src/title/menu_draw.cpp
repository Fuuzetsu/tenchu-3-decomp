#include "packet_api.h"
#include "title.h"

#define DRAW_MENU_PART() \
    packetCursor = setPacketTexture(packetCursor, part->texture); \
    packetCursor = submitSprite(packetCursor, part)

#define ITEM_TINT (choice == 1 && !hasTwoControllers() ? 0x404040 : 0x808080)

// The entering and departing rows trade opacity as the list slides.
#define SCROLL_ROWS(enter, leave, hiddenRow) \
    if (i == enter) \
        part->rgba = (truncateFloat(current->progress * current->opacity) << 24) | \
                     (part->rgba & ITEM_TINT); \
    else if (i == leave) \
        part->rgba = (truncateFloat((64 - current->progress) * current->opacity) << 24) | \
                     (part->rgba & ITEM_TINT); \
    else if (i == hiddenRow) \
        part->rgba = 0x808080; \
    else \
        part->rgba = choice == 1 && !hasTwoControllers() ? 0x40404040 : 0x40808080

void drawJapaneseTitle(void *data)
{
    TitleTask *current = (TitleTask *)data;
    int i, choice;
    SpritePacket *part;
    if (current->hidden)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    switch (current->display) {
    case 2:
        part = &current->sprites[0];
        part->rgba = (truncateFloat(current->opacity * 128) << 24) | 0x808080;
        DRAW_MENU_PART();
        break;
    case 3:
        part = &current->sprites[0];
        part->rgba = 0x80808080;
        DRAW_MENU_PART();
        for (i = 0; i < 5; ++i) {
            choice = (current->previous + (i - 2) + (current->lastItem + 1)) % (current->lastItem + 1);
            if (current->lastItem == 4 && choice == 4)
                part = &current->sprites[choice + 2];
            else
                part = &current->sprites[choice + 1];
            part->corners[0].y = (((i * 30 + current->scrollY + 277) >> 1) + 1936) << 4;
            part->corners[1].y = part->corners[0].y + part->height;
            if (current->scrollY > 0) {
                SCROLL_ROWS(0, 3, 4);
            } else if (current->scrollY < 0) {
                SCROLL_ROWS(4, 1, 0);
            } else if (i == 0 || i == 4) {
                part->rgba = 0x808080;
            } else {
                part->rgba = (truncateFloat(current->opacity * (current->previous == choice ? 128.0f : 64.0f)) << 24) |
                             ITEM_TINT;
            }
            DRAW_MENU_PART();
        }
        part = &current->sprites[11];
        part->rgba = (truncateFloat(current->opacity * 128) << 24) | 0x808080;
        DRAW_MENU_PART();
        part = &current->sprites[12];
        part->rgba = (truncateFloat(current->opacity * 128) << 24) | 0x808080;
        DRAW_MENU_PART();
        break;
    case 4:
        part = &current->sprites[0];
        part->rgba = 0x80808080;
        DRAW_MENU_PART();
        for (i = 0; i < 2; ++i) {
            part = &current->sprites[i + 8];
            part->rgba = (truncateFloat(current->opacity * (i == current->cursor ? 128.0f : 64.0f)) << 24) |
                         0x808080;
            DRAW_MENU_PART();
        }
        part = &current->sprites[10];
        part->corners[0].x = (titleCursorX[current->cursor] + 1728) << 4;
        part->corners[1].x = (int)(part->corners[0].x + part->width * .7f);
        part->corners[0].y = (((current->cursor * 30 + 276) >> 1) + 1936) << 4;
        part->corners[1].y = (int)(part->corners[0].y + part->height * .7f);
        part->rgba = (truncateFloat(current->opacity * 128) << 24) | 0x808080;
        DRAW_MENU_PART();
        break;
    }
    packetCursor = packetState(packetCursor, 0);
}
