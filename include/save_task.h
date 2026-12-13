#pragma once

#include "dialog.h"
#include "save.h"
#include "task.h"

enum SaveMessage {
    NoSaveMessage = -1, UnreadableSave, LoadComplete, ConfirmLoad, MissingSave,
    ConfirmSave, SaveChoice, SaveComplete, WriteFailed, InsufficientSpace, ConfirmExit,
    ConfirmOverwrite, WritingSave, SaveNotice, SaveButtons, ReadingSave,
    AccountNotice, ProfileNotice, AccountCaption, ConfirmNewSave
};

struct SaveTask : Task {
    signed char phase, unknown21;
    short timer;
    signed char message, previous, unknown26, confirmExit;
    unsigned char unknown28[5];
    signed char unknown2d;
    unsigned char unknown2e[6];
};

extern SaveData newGame;
extern Task *activeSaveTask;
extern int freeSaveBlocks, autoLoadResult;
extern signed char saveSlot;
extern SpriteLayout saveMessages[19], saveDigits[5];
extern SpriteLayout warningLayouts[10];
extern DialogBox warningBox;

int saveExists();
int availableSaveBlocks(unsigned required);
int writeGameSave(SaveData *data);
int readGameSave(SaveData *data);
void launchDashboard(int reason);
void beginAutoLoad();
void updateAutoLoad(void *data);
void beginLoadWarning();
void updateLoadWarning(void *data);
void beginSpaceWarning();
void updateSpaceWarning(void *data);
void beginSave(signed char confirmExit);
void updateSave(void *data);
void beginLoad(signed char confirmExit);
void updateLoad(void *data);
