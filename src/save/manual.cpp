#include "input.h"
#include "message_draw.h"

void beginLoad(signed char confirmExit)
{
    SaveTask *work = (SaveTask *)createTask(updateLoad, 31000, sizeof(SaveTask), "MCGSAVE");
    activeSaveTask = work;
    saveSlot = -1;
    work->previous = -1;
    work->unknown26 = -1;
    work->confirmExit = confirmExit;
    work->message = ConfirmLoad;
    work->phase = 0;
}

void updateLoad(void *data)
{
    SpritePacket text, buttons;
    SaveTask *work = (SaveTask *)data;
    int finished = 0;
    switch (work->phase) {
    case 0:
        if (pressedButtons[0] & ButtonA)
            work->phase = 10;
        else if (pressedButtons[0] & ButtonB)
            work->phase = 40;
        break;
    case 10:
        if (!saveExists()) {
            work->phase = 30;
            work->message = MissingSave;
            break;
        }
        ++work->phase;
    case 11:
        if (!readGameSave(&gameSave.data)) {
            work->phase = 20;
            work->message = UnreadableSave;
            break;
        }
        progress = gameSave.data.progress;
        work->message = ReadingSave;
        work->timer = 60;
        ++work->phase;
    case 12:
        if (!--work->timer) {
            work->message = LoadComplete;
            work->timer = 60;
            ++work->phase;
        }
        break;
    case 13:
        if (!--work->timer)
            finished = 1;
        break;
    case 20:
        if ((pressedButtons[0] & ButtonA) || (pressedButtons[0] & Start))
            finished = 1;
        break;
    case 30:
        if ((pressedButtons[0] & ButtonA) || (pressedButtons[0] & Start))
            finished = 1;
        break;
    case 40:
        finished = 1;
        break;
    }

    setPacketBlend(0, PacketTranslucent);
    if (work->message >= 0) {
        DRAW_MESSAGE(text, saveMessages[work->message]);
    }
    if (SHOW_BUTTONS(work->message)) {
        DRAW_MESSAGE(buttons, saveMessages[SaveButtons]);
    }
    if (finished) {
        activeSaveTask = 0;
        destroyTask((Task *)data);
    }
}

void beginSave(signed char confirmExit)
{
    SaveTask *work = (SaveTask *)createTask(updateSave, 31000, sizeof(SaveTask), "MCGSAVE");
    activeSaveTask = work;
    gameSave.data.progress = progress;
    work->previous = -1;
    work->unknown26 = -1;
    work->confirmExit = confirmExit;
    work->unknown2d = 0;
    work->message = ConfirmSave;
    work->phase = 0;
    freeSaveBlocks = 0;
}

void updateSave(void *data)
{
    SpritePacket text, buttons;
    SaveTask *work = (SaveTask *)data;
    int finished = 0;
    switch (work->phase) {
    case 0:
        if (pressedButtons[0] & ButtonA) {
            work->phase = 10;
            work->message = NoSaveMessage;
        } else if (pressedButtons[0] & ButtonB) {
            if (!work->confirmExit) {
                finished = 1;
                work->message = NoSaveMessage;
                break;
            }
            work->phase = 50;
            work->message = ConfirmExit;
        }
        break;
    case 10:
        freeSaveBlocks = 0;
        if (!saveExists()) {
            work->phase = 30;
            work->message = NoSaveMessage;
            break;
        }
        work->message = ConfirmOverwrite;
        ++work->phase;
    case 11:
        if (pressedButtons[0] & ButtonA) {
            ++work->phase;
            work->message = WritingSave;
        } else if (pressedButtons[0] & ButtonB) {
            if (!work->confirmExit) {
                finished = 1;
                work->message = NoSaveMessage;
                break;
            }
            work->phase = 50;
            work->message = ConfirmExit;
        }
        break;
    case 12:
        if (!writeGameSave(&gameSave.data)) {
            work->phase = 20;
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
        if (!--work->timer)
            finished = 1;
        break;
    case 20:
        if ((pressedButtons[0] & ButtonA) || (pressedButtons[0] & Start))
            finished = 1;
        break;
    case 30:
        freeSaveBlocks = availableSaveBlocks(3);
        if (freeSaveBlocks <= 0) {
            work->phase = 40;
            work->message = InsufficientSpace;
            break;
        }
        if (!writeGameSave(&gameSave.data)) {
            work->phase = 20;
            work->message = WriteFailed;
            break;
        }
        work->message = WritingSave;
        work->timer = 60;
        work->phase = 13;
        --work->timer;
        break;
    case 40:
        if (pressedButtons[0] & ButtonA) {
            work->message = NoSaveMessage;
            gameSave.data.settings[1] = 0;
            finished = 1;
        } else if (pressedButtons[0] & ButtonB) {
            work->message = ConfirmExit;
            ++work->phase;
        }
        break;
    case 41:
        if (pressedButtons[0] & ButtonA)
            launchDashboard(2);
        else if (pressedButtons[0] & ButtonB) {
            work->phase = 40;
            work->message = InsufficientSpace;
        }
        break;
    case 50:
        if (pressedButtons[0] & ButtonA) {
            finished = 1;
            break;
        }
        if (pressedButtons[0] & ButtonB) {
            work->message = ConfirmSave;
            work->phase = 0;
        }
    }

    setPacketBlend(0, PacketTranslucent);
    if (work->message >= 0) {
        DRAW_MESSAGE(text, saveMessages[work->message]);
        if (work->message == InsufficientSpace) {
            DRAW_MESSAGE(text, saveDigits[freeSaveBlocks + 2]);
        }
    }
    if (SHOW_BUTTONS(work->message)) {
        DRAW_MESSAGE(buttons, saveMessages[SaveButtons]);
    }
    if (finished) {
        activeSaveTask = 0;
        destroyTask((Task *)data);
    }
}
