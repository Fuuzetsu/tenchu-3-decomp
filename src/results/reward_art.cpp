#include "result_art.h"
#include "linkage.h"

DATA_SECTION SpriteLayout rewardLabels[13] = {
    {48, 34, 0xfff100, 0, 0, 512, 60, 52, 0x80808080, EnableBlend},
    {40, 114, 0xfff800, 0, 241, 560, 42, 52, 0x80808080, EnableBlend},
    {40, 178, 0xfff800, 0, 241, 560, 42, 52, 0x80808080, EnableBlend},
    {40, 242, 0xfff800, 0, 241, 560, 42, 52, 0x80808080, EnableBlend},
    {40, 302, 0xfff800, 0, 156, 560, 85, 52, 0x80808080, EnableBlend},
    {128, 394, 0xffff00, 0, 160, 128, 20, 7, 0x80808080, EnableBlend},
    {256, 394, 0xffff00, 0, 180, 128, 20, 7, 0x80808080, EnableBlend},
    {384, 394, 0xffff00, 0, 200, 128, 20, 7, 0x80808080, EnableBlend},
    {48, 96, 0xffff00, 0, 60, 512, 24, 52, 0x80808080, EnableBlend},
    {48, 160, 0xffff00, 0, 84, 512, 24, 52, 0x80808080, EnableBlend},
    {48, 224, 0xffff00, 0, 108, 512, 24, 52, 0x80808080, EnableBlend},
    {48, 288, 0xffff00, 0, 132, 512, 24, 52, 0x80808080, EnableBlend},
    {394, 384, 0xffff00, 0, 200, 128, 20, 7, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout moneyLabels[15] = {
    {48, 34, 0xfff100, 0, 0, 550, 60, 52, 0x80808080, EnableBlend},
    {34, 150, 0xfff800, 0, 353, 560, 42, 52, 0x80808080, EnableBlend},
    {40, 302, 0xfff800, 0, 268, 560, 85, 52, 0x80808080, EnableBlend},
    {128, 394, 0xffff00, 0, 160, 128, 20, 7, 0x80808080, EnableBlend},
    {256, 394, 0xffff00, 0, 180, 128, 20, 7, 0x80808080, EnableBlend},
    {384, 394, 0xffff00, 0, 200, 128, 20, 7, 0x80808080, EnableBlend},
    {48, 98, 0xffff00, 0, 60, 448, 26, 52, 0x80808080, EnableBlend},
    {48, 124, 0xffff00, 0, 86, 448, 26, 52, 0x80808080, EnableBlend},
    {90, 160, 0xffff00, 0, 112, 448, 26, 52, 0x80808080, EnableBlend},
    {48, 198, 0xffff00, 0, 138, 240, 26, 52, 0x80808080, EnableBlend},
    {296, 198, 0xffff00, 0, 164, 290, 26, 52, 0x80808080, EnableBlend},
    {48, 224, 0xffff00, 0, 190, 448, 26, 52, 0x80808080, EnableBlend},
    {48, 258, 0xffff00, 0, 216, 448, 26, 52, 0x80808080, EnableBlend},
    {48, 284, 0xffff00, 0, 242, 448, 26, 52, 0x80808080, EnableBlend},
    {394, 384, 0xffff00, 0, 200, 128, 20, 7, 0x80808080, EnableBlend},
};

// Each master item caption pairs a name on page 68 with a description
// on page 66 or 67. Missing captions use two off-screen sprites.
#define CAPTION(u, v, page, line) { \
    {140, 318, 0xfffc00, u, v, 256, 28, 68, 0x80808080, EnableBlend}, \
    {140, 350, 0xfffc00, 0, line, 440, 24, page, 0x80808080, EnableBlend} \
}
#define NO_CAPTION { \
    {999, 999, 0xfffc00, 0, 0, 1, 1, 68, 0x80808080, EnableBlend}, \
    {999, 999, 0xfffc00, 0, 0, 1, 1, 66, 0x80808080, EnableBlend} \
}

DATA_SECTION SpriteLayout masterItemLabels[60][2] = {
    NO_CAPTION, // 0
    CAPTION(256, 0, 67, 0), // 1
    CAPTION(0, 252, 66, 216), // 2
    CAPTION(0, 28, 66, 24), // 3
    CAPTION(0, 280, 66, 240), // 4
    CAPTION(0, 0, 66, 0), // 5
    CAPTION(0, 336, 66, 288), // 6
    CAPTION(0, 112, 66, 96), // 7
    CAPTION(0, 56, 66, 48), // 8
    CAPTION(0, 168, 66, 144), // 9
    CAPTION(0, 224, 66, 192), // 10
    CAPTION(0, 140, 66, 120), // 11
    CAPTION(0, 196, 66, 168), // 12
    CAPTION(0, 84, 66, 72), // 13
    CAPTION(0, 308, 66, 264), // 14
    CAPTION(256, 84, 67, 72), // 15
    NO_CAPTION, // 16
    CAPTION(256, 28, 67, 24), // 17
    CAPTION(256, 56, 67, 48), // 18
    NO_CAPTION, // 19
    CAPTION(256, 112, 67, 96), // 20
    CAPTION(256, 168, 67, 144), // 21
    CAPTION(256, 196, 67, 168), // 22
    CAPTION(256, 224, 67, 192), // 23
    CAPTION(256, 280, 67, 240), // 24
    CAPTION(256, 308, 67, 264), // 25
    CAPTION(256, 336, 67, 288), // 26
    CAPTION(256, 252, 67, 216), // 27
    NO_CAPTION, // 28
    CAPTION(256, 140, 67, 120), // 29
    CAPTION(0, 476, 66, 408), // 30
    NO_CAPTION, // 31
    NO_CAPTION, // 32
    NO_CAPTION, // 33
    NO_CAPTION, // 34
    CAPTION(256, 392, 67, 336), // 35
    CAPTION(256, 420, 67, 360), // 36
    NO_CAPTION, // 37
    CAPTION(256, 448, 67, 384), // 38
    CAPTION(256, 476, 67, 408), // 39
    NO_CAPTION, // 40
    CAPTION(0, 420, 66, 360), // 41
    CAPTION(0, 448, 66, 384), // 42
    CAPTION(0, 392, 66, 336), // 43
    CAPTION(256, 364, 67, 312), // 44
    CAPTION(0, 364, 66, 312), // 45
    NO_CAPTION, // 46
    NO_CAPTION, // 47
    NO_CAPTION, // 48
    NO_CAPTION, // 49
    NO_CAPTION, // 50
    NO_CAPTION, // 51
    NO_CAPTION, // 52
    NO_CAPTION, // 53
    NO_CAPTION, // 54
    NO_CAPTION, // 55
    NO_CAPTION, // 56
    NO_CAPTION, // 57
    CAPTION(256, 504, 66, 456), // 58
    CAPTION(0, 504, 66, 432), // 59
};
