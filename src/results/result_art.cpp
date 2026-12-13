#include "result_art.h"
#include "linkage.h"

DATA_SECTION const char *resultPaths[6] = {
    "\\TDATA\\RES_J.BIN;1",
    "\\TDATA\\RES_E.BIN;1",
    "\\TDATA\\RES_F.BIN;1",
    "\\TDATA\\RES_G.BIN;1",
    "\\TDATA\\RES_S.BIN;1",
    "\\TDATA\\RES_I.BIN;1",
};

// Offsets and lengths are in 2 KiB sectors in each RES_*.BIN.
#define GROUP(first, count) {(first) * 2048, (count) * 2048}
#define NO_GROUP {~0u, ~0u}

DATA_SECTION ResultGroup resultGroups[6][3][13] = {
    { // Japanese
        { // Rikimaru
            GROUP(0, 362), GROUP(362, 355), GROUP(717, 343), GROUP(1060, 344),
            GROUP(1404, 350), GROUP(1754, 320), GROUP(2074, 364), GROUP(2438, 326),
            GROUP(2764, 329), GROUP(3093, 380), GROUP(3473, 353),
            GROUP(3826, 367), GROUP(4193, 506),
        },
        { // Ayame
            GROUP(4699, 353), GROUP(5052, 346), GROUP(5398, 335), GROUP(5733, 336),
            GROUP(6069, 341), GROUP(6410, 378), GROUP(6788, 355), GROUP(7143, 324),
            GROUP(7467, 321), GROUP(7788, 371), NO_GROUP,
            GROUP(8159, 367), GROUP(8526, 506),
        },
        { // Tesshu
            GROUP(9032, 366), NO_GROUP, GROUP(9398, 348), GROUP(9746, 349),
            GROUP(10095, 354), GROUP(10449, 391), GROUP(10840, 368), NO_GROUP,
            NO_GROUP, NO_GROUP, NO_GROUP,
            GROUP(11208, 350), GROUP(11558, 374),
        },
    },
    { // English
        { // Rikimaru
            GROUP(0, 367), GROUP(367, 360), GROUP(727, 349), GROUP(1076, 350),
            GROUP(1426, 355), GROUP(1781, 326), GROUP(2107, 369), GROUP(2476, 331),
            GROUP(2807, 335), GROUP(3142, 385), GROUP(3527, 359),
            GROUP(3886, 482), GROUP(4368, 512),
        },
        { // Ayame
            GROUP(4880, 359), GROUP(5239, 351), GROUP(5590, 340), GROUP(5930, 341),
            GROUP(6271, 346), GROUP(6617, 383), GROUP(7000, 360), GROUP(7360, 329),
            GROUP(7689, 326), GROUP(8015, 377), NO_GROUP,
            GROUP(8392, 482), GROUP(8874, 512),
        },
        { // Tesshu
            GROUP(9386, 376), NO_GROUP, GROUP(9762, 357), GROUP(10119, 358),
            GROUP(10477, 363), GROUP(10840, 400), GROUP(11240, 377), NO_GROUP,
            NO_GROUP, NO_GROUP, NO_GROUP,
            GROUP(11617, 467), GROUP(12084, 382),
        },
    },
    { // French
        { // Rikimaru
            GROUP(0, 373), GROUP(373, 365), GROUP(738, 354), GROUP(1092, 355),
            GROUP(1447, 360), GROUP(1807, 331), GROUP(2138, 374), GROUP(2512, 336),
            GROUP(2848, 340), GROUP(3188, 390), GROUP(3578, 364),
            GROUP(3942, 400), GROUP(4342, 517),
        },
        { // Ayame
            GROUP(4859, 364), GROUP(5223, 357), GROUP(5580, 346), GROUP(5926, 347),
            GROUP(6273, 352), GROUP(6625, 389), GROUP(7014, 366), GROUP(7380, 334),
            GROUP(7714, 332), GROUP(8046, 382), NO_GROUP,
            GROUP(8428, 400), GROUP(8828, 517),
        },
        { // Tesshu
            GROUP(9345, 379), NO_GROUP, GROUP(9724, 360), GROUP(10084, 361),
            GROUP(10445, 366), GROUP(10811, 403), GROUP(11214, 380), NO_GROUP,
            NO_GROUP, NO_GROUP, NO_GROUP,
            GROUP(11594, 383), GROUP(11977, 385),
        },
    },
    { // German
        { // Rikimaru
            GROUP(0, 373), GROUP(373, 365), GROUP(738, 354), GROUP(1092, 355),
            GROUP(1447, 360), GROUP(1807, 331), GROUP(2138, 374), GROUP(2512, 336),
            GROUP(2848, 340), GROUP(3188, 390), GROUP(3578, 364),
            GROUP(3942, 402), GROUP(4344, 517),
        },
        { // Ayame
            GROUP(4861, 364), GROUP(5225, 357), GROUP(5582, 346), GROUP(5928, 347),
            GROUP(6275, 352), GROUP(6627, 388), GROUP(7015, 366), GROUP(7381, 334),
            GROUP(7715, 331), GROUP(8046, 382), NO_GROUP,
            GROUP(8428, 402), GROUP(8830, 517),
        },
        { // Tesshu
            GROUP(9347, 383), NO_GROUP, GROUP(9730, 364), GROUP(10094, 365),
            GROUP(10459, 371), GROUP(10830, 407), GROUP(11237, 385), NO_GROUP,
            NO_GROUP, NO_GROUP, NO_GROUP,
            GROUP(11622, 389), GROUP(12011, 389),
        },
    },
    { // Spanish
        { // Rikimaru
            GROUP(0, 374), GROUP(374, 366), GROUP(740, 355), GROUP(1095, 356),
            GROUP(1451, 362), GROUP(1813, 332), GROUP(2145, 376), GROUP(2521, 337),
            GROUP(2858, 341), GROUP(3199, 392), GROUP(3591, 365),
            GROUP(3956, 406), GROUP(4362, 518),
        },
        { // Ayame
            GROUP(4880, 365), GROUP(5245, 358), GROUP(5603, 347), GROUP(5950, 348),
            GROUP(6298, 353), GROUP(6651, 390), GROUP(7041, 367), GROUP(7408, 336),
            GROUP(7744, 333), GROUP(8077, 383), NO_GROUP,
            GROUP(8460, 406), GROUP(8866, 518),
        },
        { // Tesshu
            GROUP(9384, 382), NO_GROUP, GROUP(9766, 363), GROUP(10129, 364),
            GROUP(10493, 369), GROUP(10862, 406), GROUP(11268, 383), NO_GROUP,
            NO_GROUP, NO_GROUP, NO_GROUP,
            GROUP(11651, 390), GROUP(12041, 388),
        },
    },
    { // Italian
        { // Rikimaru
            GROUP(0, 371), GROUP(371, 364), GROUP(735, 353), GROUP(1088, 354),
            GROUP(1442, 359), GROUP(1801, 330), GROUP(2131, 373), GROUP(2504, 335),
            GROUP(2839, 339), GROUP(3178, 389), GROUP(3567, 362),
            GROUP(3929, 405), GROUP(4334, 515),
        },
        { // Ayame
            GROUP(4849, 363), GROUP(5212, 355), GROUP(5567, 344), GROUP(5911, 345),
            GROUP(6256, 350), GROUP(6606, 387), GROUP(6993, 364), GROUP(7357, 333),
            GROUP(7690, 330), GROUP(8020, 381), NO_GROUP,
            GROUP(8401, 405), GROUP(8806, 515),
        },
        { // Tesshu
            GROUP(9321, 383), NO_GROUP, GROUP(9704, 365), GROUP(10069, 365),
            GROUP(10434, 371), GROUP(10805, 407), GROUP(11212, 385), NO_GROUP,
            NO_GROUP, NO_GROUP, NO_GROUP,
            GROUP(11597, 392), GROUP(11989, 389),
        },
    },
};

DATA_SECTION int resultTextureCounts[3][5] = {
    {6, 19, 19, 19, 11}, // Rikimaru
    {6, 19, 19, 19, 11}, // Ayame
    {9, 19, 19, 19, 11}, // Tesshu
};

DATA_SECTION SpriteLayout resultLabels[17] = {
    {48, 34, 0xfff000, 0, 0, 256, 60, 50, 0x80808080, EnableBlend},
    {50, 98, 0xfff100, 0, 60, 66, 24, 50, 0x80808080, EnableBlend},
    {392, 112, 0xfff100, 0, 212, 200, 20, 50, 0x80808080, EnableBlend},
    {56, 154, 0xfff100, 0, 84, 256, 24, 50, 0x80808080, EnableBlend},
    {56, 200, 0xfff100, 0, 108, 256, 24, 50, 0x80808080, EnableBlend},
    {56, 244, 0xfff100, 0, 132, 256, 24, 50, 0x80808080, EnableBlend},
    {56, 290, 0xfff100, 0, 156, 256, 24, 50, 0x80808080, EnableBlend},
    {52, 314, 0xfff100, 0, 320, 275, 10, 51, 0x80808080, EnableBlend},
    {327, 314, 0xfff100, 0, 330, 275, 10, 51, 0x80808080, EnableBlend},
    {60, 322, 0xfff100, 0, 180, 256, 32, 50, 0x80808080, EnableBlend},
    {340, 350, 0xfff100, 256, 160, 256, 40, 51, 0x80808080, EnableBlend},
    {256, 384, 0xffff00, 0, 160, 128, 20, 7, 0x80808080, EnableBlend},
    {56, 154, 0xfff100, 0, 84, 64, 24, 50, 0x80808080, EnableBlend},
    {56, 200, 0xfff100, 64, 84, 64, 24, 50, 0x80808080, EnableBlend},
    {56, 244, 0xfff100, 128, 84, 64, 24, 50, 0x80808080, EnableBlend},
    {56, 290, 0xfff100, 192, 84, 64, 24, 50, 0x80808080, EnableBlend},
    {24, 54, 0xfff000, 0, 108, 256, 60, 50, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout rankLabels[5] = {
    {340, 350, 0xfff100, 256, 160, 256, 40, 51, 0x80808080, EnableBlend},
    {340, 350, 0xfff100, 256, 120, 256, 40, 51, 0x80808080, EnableBlend},
    {84, 350, 0xfff100, 0, 80, 512, 40, 51, 0x80808080, EnableBlend},
    {84, 350, 0xfff100, 0, 40, 512, 40, 51, 0x80808080, EnableBlend},
    {84, 350, 0xfff100, 0, 0, 512, 40, 51, 0x80808080, EnableBlend},
};

DATA_SECTION SpriteLayout tesshuRankLabels[5] = {
    {340, 350, 0xfff100, 0, 160, 256, 40, 51, 0x80808080, EnableBlend},
    {340, 350, 0xfff100, 0, 120, 256, 40, 51, 0x80808080, EnableBlend},
    {84, 350, 0xfff100, 0, 280, 512, 40, 51, 0x80808080, EnableBlend},
    {84, 350, 0xfff100, 0, 240, 512, 40, 51, 0x80808080, EnableBlend},
    {84, 350, 0xfff100, 0, 200, 512, 40, 51, 0x80808080, EnableBlend},
};
