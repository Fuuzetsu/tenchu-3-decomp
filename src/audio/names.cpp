#include "audio_files.h"
#include "linkage.h"

DATA_SECTION const char *stageBankNames[69] = {
    "RSTAGE0", "RSTAGE1", "RSTAGE2", "RSTAGE3", "RSTAGE4",
    "RSTAGE5", "RSTAGE6", "RSTAGE7", "RSTAGE8", "RSTAGE9",
    "MSTAGE10", "MSTAGE11", "MSTAGE12", "MSTAGE13", "MSTAGE14",
    "MSTAGE14", "RSTAGE16", "RSTAGE17", "RSTAGE17", "RSTAGE17",
    "RSTAGE17", "RSTAGE17", "RSTAGE17", "RSTAGE17", "RSTAGE17",
    "RSTAGE17", "RSTAGE26", "RSTAGE26", "RSTAGE1_1", "RSTAGE2_1",
    "RSTAGE3_1", "RSTAGE4_1", "RSTAGE6_1", "RSTAGE8_1", "RSTAGE9_1",
    "ASTAGE0", "ASTAGE1", "ASTAGE2", "ASTAGE3", "ASTAGE4",
    "ASTAGE5", "ASTAGE6", "ASTAGE7", "ASTAGE8", "ASTAGE9",
    "ASTAGE0_1", "ASTAGE0_2", "ASTAGE1_1", "ASTAGE2_1", "ASTAGE3_1",
    "ASTAGE4_1", "ASTAGE6_1", "ASTAGE8_1", "ASTAGE9_1", "TSTAGE0",
    "TSTAGE2", "TSTAGE3", "TSTAGE4", "TSTAGE5", "TSTAGE6",
    "TSTAGE2_1", "TSTAGE0_1", "TSTAGE6_1", "RSTAGE29", "RSTAGE30",
    "ASTAGE29", "ASTAGE30", "TSTAGE29", "TSTAGE30",
};

extern DATA_SECTION const unsigned char rikimaruBanks[31][3] = {
    { 0,  0,  0}, { 1, 28,  1}, { 2, 29,  2}, { 3, 30,  3}, { 4, 31,  4},
    { 5,  5,  5}, { 6, 32,  6}, { 7,  7,  7}, { 8, 33,  8}, { 9, 34,  9},
    {10, 10, 10}, {11, 11, 11}, {12, 12, 12}, {13, 13, 13}, {14, 14, 14},
    {15, 15, 15}, {16, 16, 16}, {17, 17, 17}, {18, 18, 18}, {19, 19, 19},
    {10, 10, 10}, {11, 11, 11}, {12, 12, 12}, {13, 13, 13}, {14, 14, 14},
    {15, 15, 15}, {26, 26, 26}, {27, 27, 27}, {16, 16, 16}, {63, 63, 63},
    {64, 64, 64},
};

extern DATA_SECTION const unsigned char ayameBanks[31][3] = {
    {35, 45, 46}, {36, 47, 36}, {37, 48, 37}, {38, 49, 38}, {39, 50, 39},
    {40, 40, 40}, {41, 51, 41}, {42, 42, 42}, {43, 52, 43}, {44, 53, 44},
    {10, 10, 10}, {11, 11, 11}, {12, 12, 12}, {13, 13, 13}, {14, 14, 14},
    {15, 15, 15}, {16, 16, 16}, {17, 17, 17}, {18, 18, 18}, {19, 19, 19},
    {10, 10, 10}, {11, 11, 11}, {12, 12, 12}, {13, 13, 13}, {14, 14, 14},
    {15, 15, 15}, {26, 26, 26}, {27, 27, 27}, {16, 16, 16}, {65, 65, 65},
    {66, 66, 66},
};

extern DATA_SECTION const unsigned char tesshuBanks[31][3] = {
    {54, 61, 54}, { 1,  1,  1}, {55, 60, 55}, {56, 56, 56}, {57, 57, 57},
    {58, 58, 58}, {59, 62, 59}, { 7,  7,  7}, { 8,  8,  8}, { 9,  9,  9},
    {10, 10, 10}, {11, 11, 11}, {12, 12, 12}, {13, 13, 13}, {14, 14, 14},
    {15, 15, 15}, {16, 16, 16}, {17, 17, 17}, {18, 18, 18}, {19, 19, 19},
    {10, 10, 10}, {11, 11, 11}, {12, 12, 12}, {13, 13, 13}, {14, 14, 14},
    {15, 15, 15}, {26, 26, 26}, {27, 27, 27}, {16, 16, 16}, {67, 67, 67},
    {68, 68, 68},
};

DATA_SECTION const unsigned char (*stageBankIndices[3])[3] = {
    rikimaruBanks, ayameBanks, tesshuBanks,
};

DATA_SECTION const char *sceneBankNames[3][31][7] = {
    { // Rikimaru
        {"RST00CUT1", "RST00CUT2", "RST00CUT3"},  // Stage 0
        {"RST01CUT1", "RST01CUT2", "RST01CUT3", "RST01CUT4"},  // Stage 1
        {"RST02CUT1", "RST02CUT2", "RST02CUT3", "RST02CUT4"},  // Stage 2
        {"RST03CUT1", "RST03CUT2", "RST03CUT3", "RST03CUT4", "RST03CUT5"},  // Stage 3
        {"RST04CUT1", "RST04CUT2", "RST04CUT3", "RST04CUT4"},  // Stage 4
        {"RST05CUT1", "RST05CUT2", "RST05CUT3"},  // Stage 5
        {"RST06CUT1", "RST06CUT2", "RST06CUT3", "RST06CUT4"},  // Stage 6
        {"RST07CUT1", "RST07CUT2", "RST07CUT3"},  // Stage 7
        {"RST08CUT1", "RST08CUT2", "RST08CUT3", "RST08CUT4"},  // Stage 8
        {"RST09CUT1", "RST09CUT2", "RST09CUT3", "RST09CUT4", "RST09CUT5", "RST09CUT6", "RST09CUT7"},  // Stage 9
        {0},  // Stage 10
        {0},  // Stage 11
        {0},  // Stage 12
        {0},  // Stage 13
        {0},  // Stage 14
        {0},  // Stage 15
        {"RST16CUT1", "RST16CUT2", "RST16CUT3", "RST16CUT4"},  // Stage 16
        {"RST17CUT1", "RST17CUT2", "RST17CUT3"},  // Stage 17
        {0},  // Stage 18
        {0},  // Stage 19
        {0},  // Stage 20
        {0},  // Stage 21
        {0},  // Stage 22
        {0},  // Stage 23
        {0},  // Stage 24
        {0},  // Stage 25
        {"RST26CUT1", "RST26CUT2"},  // Stage 26
        {0},  // Stage 27
        {"RST16CUT1", "RST16CUT2", "RST16CUT3", "RST16CUT4"},  // Stage 28
        {"RST29CUT1", "RST29CUT2", "RST29CUT3", "RST29CUT4"},  // Stage 29
        {"RST30CUT1", "RST30CUT2"},  // Stage 30
    },
    { // Ayame
        {"AST00CUT1", "AST00CUT2", "AST00CUT3", "AST00CUT4", "AST00CUT5"},  // Stage 0
        {"AST01CUT1", "AST01CUT2"},  // Stage 1
        {"AST02CUT1", "AST02CUT2"},  // Stage 2
        {"AST03CUT1", "AST03CUT2", "AST03CUT3", "AST03CUT4"},  // Stage 3
        {"AST04CUT1", "AST04CUT2", "AST04CUT3", "AST04CUT4", "AST04CUT5", "AST04CUT6"},  // Stage 4
        {"AST05CUT1", "AST05CUT2"},  // Stage 5
        {"AST06CUT1", "AST06CUT2", "AST06CUT3"},  // Stage 6
        {"AST07CUT1", "AST07CUT2", "AST07CUT3", "AST07CUT4", "AST07CUT5"},  // Stage 7
        {"AST08CUT1", "AST08CUT2", "AST08CUT3", "AST08CUT4"},  // Stage 8
        {"AST09CUT1", "AST09CUT2", "AST09CUT3", "AST09CUT4"},  // Stage 9
        {0},  // Stage 10
        {0},  // Stage 11
        {0},  // Stage 12
        {0},  // Stage 13
        {0},  // Stage 14
        {0},  // Stage 15
        {0},  // Stage 16
        {0},  // Stage 17
        {0},  // Stage 18
        {0},  // Stage 19
        {0},  // Stage 20
        {0},  // Stage 21
        {0},  // Stage 22
        {0},  // Stage 23
        {0},  // Stage 24
        {0},  // Stage 25
        {"AST26CUT1"},  // Stage 26
        {0},  // Stage 27
        {0},  // Stage 28
        {"AST29CUT1", "AST29CUT2", "AST29CUT3", "AST29CUT4"},  // Stage 29
        {"AST30CUT1", "AST30CUT2", "AST30CUT3"},  // Stage 30
    },
    { // Tesshu
        {"TST00CUT1", "TST00CUT2", "TST00CUT3", "TST00CUT4", "TST00CUT5"},  // Stage 0
        {0},  // Stage 1
        {"TST02CUT1", "TST02CUT2", "TST02CUT3"},  // Stage 2
        {"TST03CUT1", "TST03CUT2", "TST03CUT3"},  // Stage 3
        {"TST04CUT1", "TST04CUT2"},  // Stage 4
        {"TST05CUT1", "TST05CUT2"},  // Stage 5
        {"TST06CUT1", "TST06CUT2", "TST06CUT3"},  // Stage 6
        {0},  // Stage 7
        {0},  // Stage 8
        {0},  // Stage 9
        {0},  // Stage 10
        {0},  // Stage 11
        {0},  // Stage 12
        {0},  // Stage 13
        {0},  // Stage 14
        {0},  // Stage 15
        {0},  // Stage 16
        {0},  // Stage 17
        {0},  // Stage 18
        {0},  // Stage 19
        {0},  // Stage 20
        {0},  // Stage 21
        {0},  // Stage 22
        {0},  // Stage 23
        {0},  // Stage 24
        {0},  // Stage 25
        {0},  // Stage 26
        {0},  // Stage 27
        {0},  // Stage 28
        {"TST29CUT1", "TST29CUT2", "TST29CUT3"},  // Stage 29
        {"TST30CUT1", "TST30CUT2", "TST30CUT3"},  // Stage 30
    },
};

DATA_SECTION const char *playerBankNames[18] = {
    "PlayRikimaru", "PlayAyame", "PlayTetusyu", "PlayKuno", "PlayKyonin",
    "PlayBose", "PlayNasu", "PlayTajima", "PlayHama", "PlayKagura",
    "PlayJinnai", "PlayOnikage", "PlayTatumaru", "PlayMrd", "PlayDog",
    "PlayKarakuri", "PlayMifuyu", "PlayYuge",
};

DATA_SECTION const char *trackNames[66] = {
    "STM5.wma", "STM10.wma", "GM1.wma", "STM2.wma", "GM4.wma",
    "GM5.wma", "GM3.wma", "STM1.wma", "STM6.wma", "STM3.wma",
    "GM2.wma", "STM11.wma", "RM01.wma", "RM02.wma", "RM03.wma",
    "RM05.wma", "RM06.wma", "RM11.wma", "STM4.wma", "STM12.wma",
    "STM8.wma", "STM7.wma", "STM14.wma", "STM15.wma", "STM16.wma",
    "STM13.wma", "STM17.wma", "STM18.wma", "GM8.wma", "GM7.wma",
    "GM6.wma", "STM9.wma", "EDM1.wma", "OPM1V.wma", "RM04.wma",
    "RM07.wma", "RM08.wma", "RM09.wma", "RM10.wma", "RM12.wma",
    "RM13.wma", "RM14.wma", "RM15.wma", "RM16.wma", "RM17.wma",
    "RM18.wma", "AM01.wma", "AM02.wma", "AM03.wma", "AM04.wma",
    "AM05.wma", "AM06.wma", "AM07.wma", "AM08_1.wma", "AM08_2.wma",
    "AM09.wma", "AM10.wma", "AM11.wma", "TM01.wma", "TM02.wma",
    "TM03.wma", "TM04.wma", "AM12.wma", "STM10.wma", "Bukeyashiki_48.wma",
    "Haidera_48.wma",
};
