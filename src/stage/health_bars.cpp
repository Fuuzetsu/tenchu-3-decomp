#include "stage_hud.h"
#include "controller.h"
#include "screen.h"
#include "stealth_gauge.h"

extern "C" void *memcpy(void *dest, const void *source, unsigned size);

// With no intensity left the game writes the base colour twice.
#define SOLID_LOSS_COLOR()                                      \
    if ((s.entry->flags & 1) && (s.entry->flags & 32)) {         \
        display->sprite.rgba = 0x8000ff00;                      \
        display->sprite.rgba = 0x8000ff00;                      \
    } else {                                                    \
        display->sprite.rgba = 0x800000ff;                      \
        display->sprite.rgba = 0x800000ff;                      \
    }

#define FLASH_LOSS_COLOR()                                                   \
    if ((s.entry->flags & 1) && (s.entry->flags & 32)) {                      \
        display->sprite.rgba = 0x8000ff00 | s.entry->intensity |             \
                               (s.entry->intensity << 16);                   \
    } else {                                                                 \
        display->sprite.rgba = 0x800000ff | (s.entry->intensity << 8) |      \
                               (s.entry->intensity << 16);                   \
    }

#define SIZE_HEALTH_BAR(field)                                                       \
    display->width = truncateFloat(90.0f / s.entry->maximum * s.entry->field);         \
    if (display->width < 1)                                                          \
        display->width = 1;                                                          \
    display->sprite.corners[0].x = s.x << 4;                                        \
    display->sprite.corners[1].x = (s.x + display->width) << 4

void drawHealthBars(HealthDisplay *display, int redraw)
{
    struct {
        struct {
            unsigned count;
            HealthEntry entries[5];
        } visible;
        int reserved;
        HealthEntry *entry;
        int margin, column;
        HealthList *list;
        int y, x, offset;
    } s;
    int row;

    if ((gameFlags & SplitScreen) && !display->player)
        shareHealthDisplays();
    s.list = &healthLists[display->player];
    if (!redraw) {
        // Newest requests first. Fill the remaining slots with bars
        // that still have time left and were not refreshed this frame.
        s.visible.count = 0;
        display->other = (unsigned short)(pendingHealth.count - 1);
        for (display->index = 0; display->index < pendingHealth.count; ++display->index) {
            if (s.visible.count >= 5)
                break;
            if (display->player == pendingHealth.entries[display->other].player ||
                pendingHealth.entries[display->other].player == 2) {
                memcpy(&s.visible.entries[s.visible.count], &pendingHealth.entries[display->other], sizeof(HealthEntry));
                ++s.visible.count;
            }
            --display->other;
        }
        if (s.visible.count < 5) {
            display->added = (unsigned short)s.visible.count;
            for (display->index = 0; display->index < s.list->count; ++display->index) {
                if (!s.list->entries[display->index].duration)
                    continue;
                for (display->other = 0; display->other < display->added; ++display->other) {
                    if (s.list->entries[display->index].actorIndex == s.visible.entries[display->other].actorIndex)
                        break;
                }
                if (display->other == display->added) {
                    if (s.visible.count >= 5)
                        continue;
                    memcpy(&s.visible.entries[s.visible.count], &s.list->entries[display->index], sizeof(HealthEntry));
                    ++s.visible.count;
                }
            }
        }
        memcpy(s.list, &s.visible, sizeof(s.visible));
    }

    if (!s.list->count)
        return;
    if (!showStageOverlay())
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 1);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    if (isSessionConnected())
        s.offset = 0;
    else if (!display->player)
        s.offset = 0;
    else
        s.offset = 320;
    for (display->index = 0; display->index < s.list->count; ++display->index) {
        s.entry = &s.list->entries[display->index];
        if (isSessionConnected()) {
            row = display->index / 5;
            s.column = display->index % 5;
            s.margin = 0;
        } else if (!(gameFlags & SplitScreen)) {
            row = display->index / 5;
            s.column = display->index % 5;
            s.margin = 0;
        } else {
            row = display->index / 2;
            s.column = display->index % 2;
            s.margin = 16;
        }
        s.x = s.column * 123 + s.offset + 0x6dc;
        s.y = (row << 4) + s.margin + 0x7ae;
        if (s.entry->duration < 8)
            display->sprite.rgba = (s.entry->duration << 4) << 24;
        else
            display->sprite.rgba = 0x80000000;
        display->sprite.uv[0].v = 0x740;
        display->sprite.uv[1].v = 0x7d0;
        display->sprite.uv[0].u = 0x60;
        display->sprite.uv[1].u = 0x5b0;
        display->sprite.corners[0].x = s.x << 4;
        display->sprite.corners[1].x = (s.x + 90) << 4;
        display->sprite.corners[0].y = s.y << 4;
        display->sprite.corners[1].y = (s.y + 5) << 4;
        prepareSprite(&display->sprite, 2);
        packetCursor = submitSprite(packetCursor, &display->sprite);

        display->sprite.uv[0].u = 0x4a0;
        display->sprite.uv[0].v = 0x500;
        display->sprite.uv[1].u = 0x4d0;
        display->sprite.uv[1].v = 0x530;
        if (s.entry->current > s.entry->previous) {
            s.entry->previous = s.entry->current;
        } else if (s.entry->current != s.entry->previous) {
            if (!redraw) {
                if (s.entry->delay >= 27) {
                    display->sprite.rgba = 0x80000000;
                    --s.entry->delay;
                } else {
                    if (s.entry->delay)
                        --s.entry->delay;
                    else
                        --s.entry->previous;
                    if (!s.entry->intensity) {
                        SOLID_LOSS_COLOR();
                    } else {
                        if (s.entry->intensity - 12 < 0)
                            s.entry->intensity = 0;
                        else
                            s.entry->intensity -= 12;
                        FLASH_LOSS_COLOR();
                    }
                }
            } else {
                if (s.entry->delay >= 27) {
                    display->sprite.rgba = 0x80000000;
                } else if (!s.entry->intensity) {
                    SOLID_LOSS_COLOR();
                } else {
                    FLASH_LOSS_COLOR();
                }
            }
            SIZE_HEALTH_BAR(previous);
            packetCursor = submitSprite(packetCursor, &display->sprite);
        }
        if (s.entry->current > 0) {
            SIZE_HEALTH_BAR(current);
            display->sprite.uv[0].u = 0x60;
            display->sprite.uv[1].u = (short)((display->width + 6) << 4);
            display->sprite.uv[0].v = 0x740;
            display->sprite.uv[1].v = 0x7d0;
            if ((s.entry->flags & 1) && (s.entry->flags & 32))
                display->sprite.rgba = 0xf000;
            else
                display->sprite.rgba = 0xf0;
            if (s.entry->duration < 8)
                display->sprite.rgba = ((s.entry->duration << 4) << 24) | display->sprite.rgba;
            else
                display->sprite.rgba |= 0x80000000;
            packetCursor = submitSprite(packetCursor, &display->sprite);
        }

        display->sprite.rgba = 0x80808080;
        display->sprite.corners[0].x = (s.x - 14) << 4;
        display->sprite.corners[1].x = (s.x + 98) << 4;
        display->sprite.corners[0].y = (s.y - 8) << 4;
        display->sprite.corners[1].y = (s.y + 8) << 4;
        prepareSprite(&display->sprite, 2);
        display->sprite.uv[0].u = 0;
        display->sprite.uv[0].v = 0x800;
        display->sprite.uv[1].u = 0x6f0;
        display->sprite.uv[1].v = 0x9f0;
        if (s.entry->duration < 8)
            display->sprite.rgba = ((s.entry->duration << 4) << 24) | 0x808080;
        else
            display->sprite.rgba = 0x80808080;
        packetCursor = submitSprite(packetCursor, &display->sprite);
        packetCursor = setPacketTexture(packetCursor, 3);
        drawHealthNumber(&display->sprite, s.x - 0x680, s.y - 0x78a, s.entry->current, 0);
        packetCursor = setPacketTexture(packetCursor, 1);
        if (!redraw)
            --s.entry->duration;
    }
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}
