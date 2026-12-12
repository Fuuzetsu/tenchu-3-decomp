#pragma once

extern unsigned short glyphWidth, glyphHeight, fontPage;
extern unsigned textColor, defaultTextColor;
extern int textDrawn;
int setTextColor(unsigned color);
int setTextMode(unsigned short page);
int initText();
int resetText();
int drawDebugText(int x, int y, const char *text);
int drawGlyph(int x, int y, unsigned u, unsigned v, int size);
int drawWideGlyph(int x, int y, unsigned u, unsigned v, int size);
int drawColoredText(int x, int y, const char *text, int size, unsigned color);
int drawText(int x, int y, const char *text, int size);
int glyphAdvance(int size, int glyph);
int drawPixelGlyph(int x, int y, unsigned u, unsigned v, int size);
int pixelAdvance(int size, int glyph);
int drawPixelText(int x, int y, const char *text, int size);
int drawColoredPixelText(int x, int y, const char *text, int size, unsigned color);
int drawWideText(int x, int y, const unsigned short *text, int size);
int drawMessageLines(const char *lines);
int drawWideMessageLines(const unsigned short *lines);
int wideTextLength(const unsigned short *text);
void setTextDepth(unsigned depth);
int drawTextAtDepth(int x, int y, unsigned depth, const char *text, int size, unsigned color);
