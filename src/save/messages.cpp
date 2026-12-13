#include "linkage.h"
#include "save_task.h"

#define ROW(x, y, v, height, slot) \
    {x, y, 0x8fffffe, 0, v, 512, height, slot, 0x80808080, EnableBlend}

DATA_SECTION SpriteLayout saveMessages[19] = {
    ROW(64, 300,   0,  72, 261), // UnreadableSave
    ROW(64, 324,  72,  48, 261), // LoadComplete
    ROW(64, 324, 120,  48, 261), // ConfirmLoad
    ROW(64, 300, 168,  72, 261), // MissingSave
    ROW(64, 348,   0,  24, 260), // ConfirmSave
    ROW(64, 348,  24,  24, 260), // SaveChoice
    ROW(64, 348,  48,  24, 260), // SaveComplete
    ROW(64, 300,  72,  72, 260), // WriteFailed
    ROW(64, 252, 144, 120, 260), // InsufficientSpace
    ROW(64, 348, 264,  24, 260), // ConfirmExit
    ROW(64, 324, 288,  48, 260), // ConfirmOverwrite
    ROW(64, 348, 336,  24, 260), // WritingSave
    ROW(64, 324, 360,  48, 260), // SaveNotice
    ROW(64, 372, 408,  24, 260), // SaveButtons
    ROW(64, 348, 240,  24, 261), // ReadingSave
    ROW(48, 300,   0,  48, 104), // AccountNotice
    ROW(48, 300,  48,  48, 104), // ProfileNotice
    ROW(48, 348,  96,  24, 104), // AccountCaption
    ROW(64, 348, 456,  24, 260)  // ConfirmNewSave
};

#define DIGIT(u) {148, 324, 0x8ffffff, u, 432, 16, 24, 260, 0x80808080, EnableBlend}

DATA_SECTION SpriteLayout saveDigits[5] = {
    DIGIT(0), DIGIT(16), DIGIT(32), DIGIT(48), DIGIT(64)
};
