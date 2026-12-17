#include "linkage.h"

// Each list starts with a heading. The page count covers the choices only.
// The retail menu does not appear to read this directory.
struct DebugOption {
    short x, y, value;
    char caption[26];
};

struct DebugPage {
    DebugOption *options;
    int count;
};

DATA_SECTION DebugOption debugStageOptions[16] = {
    {220, 10, 0, "STAGE SELECT             "},
    {220, 30, 0, "RONIN VILLAGE            "},
    {220, 42, 1, "BAMBOO FOREST            "},
    {220, 54, 2, "GOHDA CASTLE             "},
    {220, 66, 3, "ECHIGOYA                 "},
    {220, 78, 4, "LIMESTONE CAVERNS        "},
    {220, 90, 5, "CEMETERY                 "},
    {220, 102, 6, "BUDDHA TEMPLE            "},
    {220, 114, 7, "AMAGAI CASTLE            "},
    {220, 126, 8, "TENRAI FORTRESS A        "},
    {220, 138, 9, "TENRAI FORTRESS B        "},
    {220, 150, 17, "SF STAGE                 "},
    {220, 162, 18, "ENEMY CHECK              "},
    {220, 174, 29, "SAMURAI MANSION          "},
    {220, 186, 30, "DESERTED TEMPLE          "},
    {220, 198, 26, "DISPLAYS RIKIMARU Stg    "},
};

DATA_SECTION DebugOption debugModeOptions[9] = {
    {220, 20, 0, "PLAY MODE SELECT         "},
    {220, 40, 10, "MULTI VERSUS             "},
    {220, 52, 11, "MULTI CO-OP              "},
    {220, 64, 1, "SELECT VERSUS            "},
    {220, 76, 2, "SELECT CO-OP             "},
    {220, 88, 3, "BONUS STAGE              "},
    {220, 100, 0, "SINGLE PLAY              "},
    {220, 112, 4, "OPTION                   "},
    {220, 124, 5, "TUTORIAL                 "},
};

DATA_SECTION DebugOption debugCheckerOptions[5] = {
    {220, 20, 0, "CHECKER SELECT           "},
    {220, 40, 100, "MODEL CHECK              "},
    {220, 52, 101, "STAGE CHECK              "},
    {220, 64, 102, "ETC CHECK                "},
    {220, 76, 103, "SOUND CHECK              "},
};

DATA_SECTION DebugOption debugCountryOptions[10] = {
    {220, 20, 0, "COUNTRY SELECT           "},
    {220, 40, 1, "U.S.A                    "},
    {220, 52, 0, "JAPAN                    "},
    {220, 64, 2, "FRENCH                   "},
    {220, 76, 3, "GERMAN                   "},
    {220, 88, 4, "SPANISH                  "},
    {220, 100, 5, "ITALIAN                  "},
    {220, 112, 6, "ENGLAND                  "},
    {220, 124, 7, "KORIA                    "},
    {220, 136, 100, "B-SIDE                   "},
};

// Player two repeats the same choices at x + 270.
DATA_SECTION DebugOption debugCharacterOptions[48] = {
    {90, 0, 0, "1P CHARACTER             "},
    {90, 10, 0, "RIKIMARU "},
    {90, 20, 1, "AYAME    "},
    {90, 30, 2, "TESSHU   "},
    {90, 40, 86, "TATSUMARU"},
    {90, 50, 87, "ONIKAGE  "},
    {90, 60, 88, "GANDA    "},
    {90, 70, 89, "KIMAIRA  "},
    {90, 80, 90, "JINNAI   "},
    {90, 90, 91, "KAGURA   "},
    {90, 100, 92, "NAKADAI  "},
    {90, 110, 93, "NASU     "},
    {90, 120, 94, "HAMADA   "},
    {90, 130, 95, "NINKEN   "},
    {90, 140, 96, "MR.D     "},
    {90, 150, 97, "KUNOICHI "},
    {90, 160, 98, "SUPER NINJA(SWORD)"},
    {90, 170, 99, "SUPER NINJA(CROW) "},
    {90, 180, 100, "KARAKURI          "},
    {90, 190, 101, "SUPER KUNOICHI    "},
    {90, 200, 102, "PRIEST            "},
    {90, 210, 103, "SEMIMARU          "},
    {220, 10, 104, "MIFUYU"},
    {220, 20, 105, "YUGE"},

    {360, 0, 0, "2P CHARACTER             "},
    {360, 10, 0, "RIKIMARU "},
    {360, 20, 1, "AYAME    "},
    {360, 30, 2, "TESSHU   "},
    {360, 40, 86, "TATSUMARU"},
    {360, 50, 87, "ONIKAGE  "},
    {360, 60, 88, "GANDA    "},
    {360, 70, 89, "KIMAIRA  "},
    {360, 80, 90, "JINNAI   "},
    {360, 90, 91, "KAGURA   "},
    {360, 100, 92, "NAKADAI  "},
    {360, 110, 93, "NASU     "},
    {360, 120, 94, "HAMADA   "},
    {360, 130, 95, "NINKEN   "},
    {360, 140, 96, "MR.D     "},
    {360, 150, 97, "KUNOICHI "},
    {360, 160, 98, "SUPER NINJA(SWORD)"},
    {360, 170, 99, "SUPER NINJA(CROW) "},
    {360, 180, 100, "KARAKURI          "},
    {360, 190, 101, "SUPER KUNOICHI    "},
    {360, 200, 102, "PRIEST            "},
    {360, 210, 103, "SEMIMARU          "},
    {490, 10, 104, "MIFUYU"},
    {490, 20, 105, "YUGE"},
};

DATA_SECTION DebugOption debugVersusOptions[7] = {
    {220, 20, 0, "VS MODE STAGE SELECT     "},
    {220, 40, 13, "RONINGAI                 "},
    {220, 52, 14, "BATTLEFIELD              "},
    {220, 64, 15, "GOHDA CASTLE             "},
    {220, 76, 12, "CAVE                     "},
    {220, 88, 10, "TENRAI FORTRESS A        "},
    {220, 100, 11, "TENRAI FORTRESS B        "},
};

DATA_SECTION DebugOption debugCoopOptions[7] = {
    {220, 20, 0, "CO-OP MODE STAGE SELECT  "},
    {220, 40, 23, "RONINGAI                 "},
    {220, 52, 24, "BATTLEFIELD              "},
    {220, 64, 25, "GOHDA CASTLE             "},
    {220, 76, 22, "CAVE                     "},
    {220, 88, 20, "TENRAI FORTRESS A        "},
    {220, 100, 21, "TENRAI FORTRESS B        "},
};

DATA_SECTION DebugPage debugPages[7] = {
    {debugStageOptions, 15},
    {debugModeOptions, 8},
    {debugCheckerOptions, 4},
    {debugCountryOptions, 9},
    {debugCharacterOptions, 23},
    {debugVersusOptions, 6},
    {debugCoopOptions, 6},
};
