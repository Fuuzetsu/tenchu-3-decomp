// Check the two font layouts at the boundary with the renderer.
#include "debug_text.h"
#include "draw_queue.h"
#include "packet_api.h"
#include "settings.h"
#include <cassert>

DrawQueue drawQueue;
DrawQueue::DrawQueue() {}
unsigned short gameLanguage;
static int slot, glyphs;
static TexturedPoint origins[8];
static int page[8];

PacketCursor *setPacketTexture(PacketCursor *cursor, int texture)
{
    slot = texture;
    return cursor;
}

PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned blend)
{
    assert(blend == 0x44);
    return cursor;
}

void DrawQueue::screenSprite(const TexturedPoint *points)
{
    assert(glyphs < 8);
    page[glyphs] = slot;
    origins[glyphs] = points[0];
    assert(points[1].x > points[0].x && points[2].y > points[0].y);
    ++glyphs;
}

int main()
{
    initText();
    const unsigned short wide[] = {189, 190, 0xffff};
    assert(wideTextLength(wide) == 2);
    gameLanguage = English;
    assert(drawWideText(5, 10, wide, 0) == -1 && !glyphs);
    gameLanguage = Japanese;
    assert(!drawWideText(5, 10, wide + 2, 0));
    assert(drawWideText(5, 10, wide, 0) == 1 && glyphs == 2);
    assert(page[0] == 29 && page[1] == 136);
    assert(origins[0].u == 216.0f / 256 && origins[0].v == 480.0f / 512);
    assert(origins[1].u == 0 && origins[1].v == 0);

    glyphs = 0;
    setTextMode(1);
    assert(drawColoredText(30, 20, "A|B", 0, 0x80102030));
    assert(!fontPage && glyphs == 3);
    assert(origins[0].color == 0x80302010 && textColor == 0x80808080);
    assert(origins[0].x == 30 && origins[0].y == 56);
    assert(origins[1].x == 14 && origins[1].y == 88);
    assert(origins[2].x == 26 && origins[2].y == 88);
    assert(pixelAdvance(3, 'A' - ' ') == 12);
    assert(drawPixelText(0, 0, "AB", 3) == 2);
    assert(origins[4].x == 12);
    assert(drawDebugText(5, 5, "01"));
    assert(origins[6].x == 17 && glyphs == 7);
}
