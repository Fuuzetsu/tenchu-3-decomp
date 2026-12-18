#include "debug_text.h"
#include "draw_queue.h"
#include "linkage.h"
#include "packet_api.h"

extern "C" unsigned strlen(const char *text);

DATA_SECTION unsigned short glyphWidth = 12;
DATA_SECTION unsigned short glyphHeight = 12;
DATA_SECTION unsigned short fontPage = 0;
DATA_SECTION unsigned textColor = 0;
DATA_SECTION unsigned defaultTextColor = 0;
DATA_SECTION int textDrawn = 0;

int setTextColor(unsigned color)
{
    textColor = color;
    return 0;
}

int setTextMode(unsigned short page)
{
    fontPage = page;
    return 1;
}

int initText()
{
    defaultTextColor = textColor = 0x80808080;
    fontPage = 0;
    textDrawn = 0;
    glyphWidth = 12;
    glyphHeight = 12;
    return 1;
}

int resetText()
{
    return initText();
}

// Glyphs occupy 256 by 512 texture pages. Screen Y is measured in half-lines.
#define GLYPH(right, depth, columns, rows)                                           \
    sprite[0].x = sprite[2].x = (float)x;                                           \
    sprite[1].x = sprite[3].x = (right);                                            \
    sprite[0].y = sprite[1].y = top * 2.0f;                                         \
    sprite[2].y = sprite[3].y = bottom * 2.0f;                                      \
    sprite[0].z = sprite[1].z = sprite[2].z = sprite[3].z = (depth);                \
    sprite[0].u = sprite[2].u = u / 256.0f;                                         \
    sprite[1].u = sprite[3].u = (u + (columns) - 1) / 256.0f;                       \
    sprite[0].v = sprite[1].v = v / 512.0f;                                         \
    sprite[2].v = sprite[3].v = (v + (rows) - 1) / 512.0f;                          \
    sprite[0].color = sprite[1].color = sprite[2].color = sprite[3].color =          \
        toARGB(textColor);                                                          \
    setPacketBlend(0, PacketTranslucent);                                           \
    setPacketTexture(0, fontPage + 12);                                             \
    drawQueue.screenSprite(sprite)

int drawDebugGlyph(int x, int y, unsigned u, unsigned v)
{
    TexturedPoint sprite[4];
    float w = (float)glyphWidth;
    float height = (float)glyphHeight;
    float top = y + 8.0f;
    float bottom = y + 8.0f + height;
    GLYPH(x + w, 1.0f, 8, 16);
    return 1;
}

int drawDebugText(int x, int y, const char *text)
{
    int size, i;
    unsigned u, v;
    char glyph;
    textDrawn = 1;
    size = strlen(text);
    for (i = 0; i < size; ++i) {
        glyph = text[i];
        glyph -= ' ';
        if (glyph >= 0 && glyph <= 96) {
            u = glyph % 32u * 8;
            v = glyph / 32u * 16;
        } else {
            u = 0;
            v = 0;
        }
        drawDebugGlyph(x + glyphWidth * i, y, u, v);
    }
    return 1;
}

int drawGlyph(int x, int y, unsigned u, unsigned v, int size)
{
    TexturedPoint sprite[4];
    x >>= 4;
    y >>= 4;
    size >>= 4;
    float top = y + 8.0f;
    float bottom = y + 8.0f + size;
    GLYPH((float)(x + size), 0.55555558f, 16, 32);
    return 1;
}

int drawWideGlyph(int x, int y, unsigned u, unsigned v, int size)
{
    TexturedPoint sprite[4];
    x >>= 4;
    y >>= 4;
    size >>= 4;
    float top = y + 8.0f;
    float bottom = y + 8.0f + size;
    GLYPH((float)(x + size * 2), 0.55555558f, 24, 24);
    return 1;
}

int drawColoredText(int x, int y, const char *text, int size, unsigned color)
{
    unsigned restore = defaultTextColor;
    setTextColor(color);
    drawText(x, y, text, size);
    setTextColor(restore);
    return 1;
}

DATA_SECTION unsigned textDepth = 0xfff030;

void setTextDepth(unsigned depth)
{
    textDepth = depth;
}

int drawPixelGlyph(int x, int y, unsigned u, unsigned vCoord, int size)
{
    TexturedPoint v[4];
    float top = (float)y;
    float bottom = (float)y + (float)size;
    v[0].x = (float)x;
    v[0].y = top * 2.0f + 16.0f;
    v[0].u = u / 256.0f;
    v[0].v = vCoord / 512.0f;
    v[1].x = (float)(x + size);
    v[1].y = top * 2.0f + 16.0f;
    v[1].u = (u + 15) / 256.0f;
    v[1].v = vCoord / 512.0f;
    v[2].x = (float)x;
    v[2].y = bottom * 2.0f + 16.0f;
    v[2].u = u / 256.0f;
    v[2].v = (vCoord + 31) / 512.0f;
    v[3].x = (float)(x + size);
    v[3].y = bottom * 2.0f + 16.0f;
    v[3].u = (u + 15) / 256.0f;
    v[3].v = (vCoord + 31) / 512.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = toARGB(textColor);
    v[0].z = v[1].z = v[2].z = v[3].z = textDepth / 150994944.0f;
    setPacketTexture(0, fontPage + 12);
    setPacketBlend(0, PacketTranslucent);
    drawQueue.screenSprite(v);
    return 1;
}

int drawTextAtDepth(int x, int y, unsigned depth, const char *text, int size, unsigned color)
{
    setTextDepth(depth);
    return drawColoredPixelText(x, y, text, size, color);
}
