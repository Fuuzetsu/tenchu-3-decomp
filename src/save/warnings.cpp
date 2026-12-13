#include "input.h"
#include "message_draw.h"

extern const unsigned short *saveName;
extern "C" unsigned __stdcall XDeleteSaveGame(const char *root, const unsigned short *name);
int accountNoticePending();
int accountNoticeFlag();
void findAccountName();
void drawAccountName(int x, int y);

void beginLoadWarning()
{
    SaveTask *work = (SaveTask *)createTask(updateLoadWarning, 31000, sizeof(SaveTask), "MCGALOAD");
    activeSaveTask = work;
    saveSlot = -1;
    switch (autoLoadResult) {
    case 10:
        work->message = work->previous = UnreadableSave;
        break;
    case 20:
        work->message = work->previous = MissingSave;
        break;
    default:
        work->message = work->previous = NoSaveMessage;
        break;
    }

    if (autoLoadResult >= 0) {
        if (autoLoadResult == 0)
            autoLoadResult = -1;
        if (accountNoticePending()) {
            if (accountNoticeFlag())
                work->message = AccountNotice;
            else
                work->message = ProfileNotice;
            work->phase = 30;
        } else {
            work->phase = autoLoadResult;
        }
    } else {
        work->phase = autoLoadResult;
    }
    openDialog(&warningBox, warningLayouts, 0x8fffffd, 10);
}

void updateLoadWarning(void *data)
{
    SpritePacket text, buttons;
    SaveTask *work = (SaveTask *)data;
    int finished = 0;
    int height;

    if (work->phase < 0) {
        activeSaveTask = 0;
        destroyTask((Task *)data);
        return;
    }
    if (!drawDialog(&warningBox))
        return;

    switch (work->phase) {
    case 10:
        if ((sharedPressed & ButtonA) || (sharedPressed & Start)) {
            XDeleteSaveGame("U:\\", saveName);
            work->message = ConfirmNewSave;
            ++work->phase;
        }
        break;
    case 11:
        if ((sharedPressed & ButtonA) || (sharedPressed & Start)) {
            work->message = NoSaveMessage;
            ++work->phase;
        } else if (sharedPressed & ButtonB) {
            autoLoadResult = -1;
            finished = 1;
        }
        break;
    case 12:
        if (!writeGameSave(&newGame)) {
            work->phase = 50;
            work->message = WriteFailed;
            break;
        }
        work->message = WritingSave;
        work->timer = 60;
        ++work->phase;
    case 13:
        if (!--work->timer) {
            work->message = SaveComplete;
            work->timer = 60;
            ++work->phase;
        }
        break;
    case 14:
        if (!--work->timer) {
            autoLoadResult = -1;
            finished = 1;
        }
        break;
    case 20:
        if ((sharedPressed & ButtonA) || (sharedPressed & Start)) {
            autoLoadResult = -1;
            finished = 1;
        }
        break;
    case 30:
        findAccountName();
        work->phase = 40;
    case 40:
        if ((sharedPressed & ButtonA) || (sharedPressed & Start)) {
            work->phase = autoLoadResult;
            work->message = work->previous;
        }
        break;
    case 50:
        if ((sharedPressed & ButtonA) || (sharedPressed & Start)) {
            autoLoadResult = -1;
            finished = 1;
        }
        break;
    }

    setPacketBlend(0, 0x44);
    if (work->message == SaveComplete || work->message == WritingSave || work->message == ConfirmNewSave)
        height = 160;
    else
        height = 112;
    if (work->message >= 0) {
        DRAW_WARNING(text, saveMessages[work->message]);
    }
    if (SHOW_BUTTONS(work->message)) {
        DRAW_WARNING(buttons, saveMessages[SaveButtons]);
    }
    if (work->phase == 40) {
        drawAccountName(84, 212);
        DRAW_WARNING(buttons, saveMessages[AccountCaption]);
    }
    if (finished) {
        activeSaveTask = 0;
        destroyTask((Task *)data);
    }
}

void beginSpaceWarning()
{
    SaveTask *work = (SaveTask *)createTask(updateSpaceWarning, 31000, sizeof(SaveTask), "MCGSAVE");
    activeSaveTask = work;
    saveSlot = -1;
    work->phase = 0;
    work->message = NoSaveMessage;
    if (!saveExists()) {
        freeSaveBlocks = availableSaveBlocks(3);
        if (freeSaveBlocks <= 0) {
            if (playerPort[0] == UnassignedPort)
                work->phase = 20;
            else {
                forceControllerCheck = 1;
                work->phase = 10;
            }
            work->message = InsufficientSpace;
        }
    }
    openDialog(&warningBox, warningLayouts, 0x8fffffd, 10);
}

void updateSpaceWarning(void *data)
{
    SpritePacket text, buttons;
    SaveTask *work = (SaveTask *)data;
    int finished = 0;
    int height;

    if (!work->phase) {
        activeSaveTask = 0;
        destroyTask((Task *)data);
        return;
    }
    if (!drawDialog(&warningBox))
        return;

    switch (work->phase) {
    case 10:
        if (pressedButtons[0] & ButtonA) {
            forceControllerCheck = 0;
            work->message = NoSaveMessage;
            gameSave.settings[1] = 0;
            finished = 1;
        } else if (pressedButtons[0] & ButtonB) {
            work->message = ConfirmExit;
            ++work->phase;
        }
        break;
    case 11:
        if (pressedButtons[0] & ButtonA) {
            forceControllerCheck = 0;
            launchDashboard(2);
        } else if (pressedButtons[0] & ButtonB) {
            work->phase = 10;
            work->message = InsufficientSpace;
        }
        break;
    case 20:
        if (sharedPressed & ButtonA) {
            work->message = NoSaveMessage;
            gameSave.settings[1] = 0;
            finished = 1;
        } else if (sharedPressed & ButtonB) {
            work->message = ConfirmExit;
            ++work->phase;
        }
        break;
    case 21:
        if (sharedPressed & ButtonA)
            launchDashboard(2);
        else if (sharedPressed & ButtonB) {
            work->phase = 20;
            work->message = InsufficientSpace;
        }
    }

    setPacketBlend(0, 0x44);
    if (work->message == ConfirmExit)
        height = 160;
    else
        height = 112;
    if (work->message >= 0) {
        DRAW_WARNING(text, saveMessages[work->message]);
        if (work->message == InsufficientSpace) {
            DRAW_WARNING(text, saveDigits[freeSaveBlocks + 2]);
        }
    }
    if (SHOW_BUTTONS(work->message)) {
        DRAW_WARNING(buttons, saveMessages[SaveButtons]);
    }
    if (finished) {
        activeSaveTask = 0;
        destroyTask((Task *)data);
    }
}
