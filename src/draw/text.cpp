#include "debug_text.h"
#include "linkage.h"
#include "projection.h"
#include "settings.h"

extern "C" unsigned strlen(const char *text);

struct TextPosition {
    unsigned short x, y;
};

DATA_SECTION TextPosition messageLines[8] = {
    {48, 67}, {48, 80}, {48, 96}, {48, 106},
    {48, 117}, {48, 127}, {48, 138}, {48, 148}
};

DATA_SECTION signed char glyphWidths[2][192] = {
    {
        12, 16,  9, 16, 16, 16, 16,  3, 16, 16, 12, 12, 16, 12, 16, 14,
        17,  9, 15, 13, 16, 13, 16, 14, 15, 16,  9,  9, 16, 16, 16, 16,
        16, 17, 17, 17, 16, 16, 13, 16, 16,  7,  8, 16, 16, 17, 17, 17,
        15, 17, 16, 15, 15, 16, 16, 17, 16, 16, 16, 16, 16, 16, 16, 16,
        16, 15, 14, 11, 15, 12, 10, 12, 15,  8,  7, 14,  8, 17, 15, 14,
        13, 13, 10, 10, 10, 15, 14, 17, 15, 15, 12, 16, 16, 16, 16, 16,
        12, 12, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         8, 16, 16, 16, 16, 13, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 17, 16, 16, 16, 16,  7,  7,  7,  7,
        16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 14,
        14, 14, 14, 14, 14, 14, 16, 10, 11, 11, 11, 11,  8,  8,  8, 10,
        16, 16, 13, 13, 13, 13, 13, 16, 13, 15, 15, 15, 15, 15, 16, 16,
    },
    {
        12, 16,  9, 16, 16, 16, 16,  4, 16, 16, 12, 12, 16, 12, 16, 14,
        17,  6, 14, 14, 15, 13, 13, 11, 13, 13, 16, 16, 16, 16, 16, 17,
        16, 16, 15, 13, 15, 14, 12, 14, 15,  6, 12, 16, 13, 16, 16, 17,
        13, 16, 16, 14, 16, 16, 16, 17, 16, 15, 15, 16, 16, 16, 16, 16,
        16, 12, 12, 10, 12, 11, 12, 13, 12,  6, 12, 14,  7, 16, 13, 13,
        11, 12, 10, 12, 12, 12, 13, 16, 13, 13, 12, 16, 16, 16, 16, 16,
        12, 12, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         8, 16, 16, 16, 16, 13, 16, 16, 16, 16, 16, 16, 16, 16, 16, 12,
        16, 16, 16, 16, 16, 16, 16, 17, 16, 16, 16, 16,  7,  7,  7,  7,
        16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 14,
        14, 14, 14, 14, 14, 14, 16, 10, 11, 11, 11, 11,  8,  8,  8, 10,
        16, 16, 13, 13, 13, 13, 13, 16, 13, 15, 15, 15, 15, 15, 16, 16,
    },
};

#define WIDTH glyphWidths[fontPage][glyph]

int glyphAdvance(int size, int glyph)
{
    int advance;
    switch (size) {
    default: advance = WIDTH * 16; break;
    case 1: advance = WIDTH * 32; break;
    case 2: advance = WIDTH * 8; break;
    case 3: advance = WIDTH * 8 + WIDTH * 4; break;
    case 4: advance = WIDTH * 10; break;
    case 5: advance = WIDTH * 24; break;
    case 6: advance = WIDTH * 20; break;
    case 9: advance = WIDTH * 10 + WIDTH * 4; break;
    case 7: advance = WIDTH * 9; break;
    case 8: advance = WIDTH * 13; break;
    }
    return advance;
}

// Both the fixed-point and pixel entry points use the same character map.
// A vertical bar forces a new line and is drawn as a space.
#define DRAW_LINES(draw, advance)                                             \
    numChars = strlen(text);                                                  \
    lineX = x;                                                                \
    for (index = 0; index < numChars; ++index) {                              \
        ch = text[index] & 255;                                               \
        if (ch == '|') {                                                      \
            y += advance(size, 1);                                            \
            ch = ' ';                                                         \
            lineX = x - advance(size, ch);                                    \
        }                                                                     \
        ch -= ' ';                                                            \
        if (ch >= 0 && ch <= 96) {                                            \
            srcX = ch % 16u * 16;                                             \
            v = ch / 16u * 32 + 128;                                          \
            draw(lineX, y, srcX, v, fontHeight);                              \
            lineX += advance(size, ch);                                       \
        } else if (ch < 0) {                                                  \
            srcX = 0;                                                         \
            v = 128;                                                          \
            draw(lineX, y, srcX, v, fontHeight);                              \
            lineX += advance(size, 32);                                       \
        } else {                                                              \
            ch -= 32;                                                         \
            srcX = ch % 16u * 16;                                             \
            v = ch / 16u * 32 + 128;                                          \
            draw(lineX, y, srcX, v, fontHeight);                              \
            lineX += advance(size, ch);                                       \
        }                                                                     \
    }

int drawFixedText(int x, int y, const char *text, int size)
{
    int fontHeight, index, numChars, ch, lineX;
    unsigned srcX, v;
    textDrawn = 1;
    if (gameLanguage == Japanese && fontPage == 1)
        setTextMode(0);
    switch (size) {
    default: fontHeight = 16 << 4; break;
    case 1: fontHeight = 32 << 4; break;
    case 2: fontHeight = 8 << 4; break;
    case 3: fontHeight = 12 << 4; break;
    case 4: fontHeight = 10 << 4; break;
    case 5: fontHeight = 24 << 4; break;
    case 6: fontHeight = 20 << 4; break;
    case 9: fontHeight = 14 << 4; break;
    case 7: fontHeight = 9 << 4; break;
    }
    DRAW_LINES(drawGlyph, glyphAdvance)
    return 1;
}

int drawText(int x, int y, const char *text, int size)
{
    return drawFixedText(x << 4, y << 4, text, size);
}

#define MESSAGE_ROWS(number, draw, measure)                                   \
    for (k = 0; k < (number); ++k) {                                          \
        left = messageLines[position].x;                                      \
        yPos = messageLines[position].y;                                      \
        ++position;                                                           \
        draw(left, yPos, lines, font);                                         \
        chars = measure(lines);                                               \
        lines += chars + 1;                                                   \
    }

int drawMessageLines(const char *lines)
{
    int position = 0;
    int left, yPos, k, font, chars;
    textDrawn = 1;
    setTextMode(1);
    font = 0;
    MESSAGE_ROWS(2, drawText, strlen)
    setTextMode(0);
    font = 3;
    MESSAGE_ROWS(6, drawText, strlen)
    return 1;
}

int drawPixelText(int x, int y, const char *text, int size)
{
    int fontHeight, index, numChars, ch, lineX;
    unsigned srcX, v;
    textDrawn = 1;
    switch (size) {
    default: fontHeight = 16; break;
    case 1: fontHeight = 32; break;
    case 2: fontHeight = 8; break;
    case 3: fontHeight = 12; break;
    case 4: fontHeight = 10; break;
    case 5: fontHeight = 24; break;
    case 6: fontHeight = 20; break;
    case 7: fontHeight = 9; break;
    }
    DRAW_LINES(drawPixelGlyph, pixelAdvance)
    return numChars;
}

int drawColoredPixelText(int x, int y, const char *text, int size, unsigned color)
{
    unsigned savedColor = defaultTextColor;
    setTextColor(color);
    int length = drawPixelText(x, y, text, size);
    setTextColor(savedColor);
    return length;
}

int pixelAdvance(int size, int glyph)
{
    return glyphAdvance(size, glyph) >> 4;
}

int wideAdvance(int size, int glyph)
{
    int advance;
    switch (size) {
    default: advance = fixedCoordinate(16 * (5.0f / 6.0f)); break;
    case 1: advance = fixedCoordinate(32 * (5.0f / 6.0f)); break;
    case 2: advance = fixedCoordinate(8 * (5.0f / 6.0f)); break;
    case 3: advance = fixedCoordinate(10.0f); break;
    case 4: advance = fixedCoordinate(10 * (5.0f / 6.0f)); break;
    case 5: advance = fixedCoordinate(20.0f); break;
    case 6: advance = fixedCoordinate(20 * (5.0f / 6.0f)); break;
    case 7: advance = fixedCoordinate(14.999999f); break;
    case 8: advance = fixedCoordinate(13 * (5.0f / 6.0f)); break;
    }
    return advance;
}

int wideTextLength(const unsigned short *text)
{
    int count = 0;
    const unsigned short *cursor = text;
    while (1) {
        if (*cursor++ == 0xffff)
            return count;
        ++count;
    }
    return count;
}

int drawFixedWideText(int x, int y, const unsigned short *text, int size)
{
    int fontHeight, index, len, codePoint, nextX;
    unsigned locX, v;
    const unsigned short *buf;
    textDrawn = 1;
    if (gameLanguage != Japanese)
        return -1;
    fontPage = 1;
    buf = text;
    switch (size) {
    default: fontHeight = 16 << 4; break;
    case 1: fontHeight = 32 << 4; break;
    case 2: fontHeight = 8 << 4; break;
    case 3: fontHeight = 12 << 4; break;
    case 4: fontHeight = 10 << 4; break;
    case 5: fontHeight = 24 << 4; break;
    case 6: fontHeight = 20 << 4; break;
    }
    len = wideTextLength(text);
    if (len == 0)
        return 0;
    nextX = x;
    for (index = 0; index < len; ++index) {
        int firstPage;
        codePoint = buf[index];
        if (codePoint < 190) {
            locX = codePoint % 10u * 24;
            v = codePoint / 10u * 24 + 48;
            firstPage = 1;
        } else {
            codePoint -= 190;
            locX = codePoint % 10u * 24;
            v = codePoint / 10u * 24;
            firstPage = 0;
        }
        if (firstPage)
            setTextMode(17);
        else
            setTextMode(124);
        drawWideGlyph(nextX, y, locX, v, fontHeight);
        nextX += wideAdvance(size, codePoint) * 2;
    }
    return 1;
}

int drawWideText(int x, int y, const unsigned short *text, int size)
{
    return drawFixedWideText(x << 4, y << 4, text, size);
}

int drawWideMessageLines(const unsigned short *lines)
{
    int position = 0;
    int left, yPos, k, font, chars;
    textDrawn = 1;
    font = 0;
    MESSAGE_ROWS(2, drawWideText, wideTextLength)
    font = 3;
    MESSAGE_ROWS(6, drawWideText, wideTextLength)
    return 1;
}
