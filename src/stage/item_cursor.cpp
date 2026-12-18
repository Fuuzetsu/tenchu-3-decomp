#include "hud_frames.h"
#include "audio.h"
#include "controller.h"
#include "projection.h"
#include "screen.h"
#include "stealth_gauge.h"
#include "title.h"
#include "view.h"

#define PLACE_CORNER(index) \
    truncateVector(&offset, &corners[index]); \
    highlight->quad.position[index].x = offset.x + highlight->x + 0x6c0; \
    highlight->quad.position[index].y = offset.y / 2 + highlight->y + 0x790

#define SUBMIT_CURSOR() \
    packetCursor = resetPacketBlend(packetCursor); \
    packetCursor = clearPacketTexture(packetCursor); \
    packetCursor = packetStatePair(packetCursor, 0, 1); \
    packetCursor = setPacketTexture(packetCursor, 1); \
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent); \
    packetCursor = submitTexturedQuad(packetCursor, &highlight->quad); \
    packetCursor = packetStatePair(packetCursor, 1, 1); \
    packetCursor = packetState(packetCursor, 1)

void updateItemCursor(void *task)
{
#define REPLAY_CURSOR 0
#include "item_cursor.inl"
#undef REPLAY_CURSOR
}

void redrawItemCursor(void *task)
{
    ItemCursor *highlight = (ItemCursor *)task;
    if (!showStageOverlay())
        return;
    if (highlight->owner->bag->selected == -1)
        return;
    SUBMIT_CURSOR();
}

void replayItemCursor(void *task)
{
#define REPLAY_CURSOR 1
#include "item_cursor.inl"
#undef REPLAY_CURSOR
}
