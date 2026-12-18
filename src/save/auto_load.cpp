#include "application.h"
#include "linkage.h"
#include "packet_api.h"
#include "save_task.h"

DATA_SECTION int freeSaveBlocks = 0;
DATA_SECTION int autoLoadResult = 0;
DATA_SECTION Task *activeSaveTask = 0;
DATA_SECTION signed char saveReady = 0;
DATA_SECTION signed char saveEnabled = 0;
DATA_SECTION signed char loadEnabled = 0;
DATA_SECTION signed char saveSlot = 0;
DATA_SECTION int saveWork[5] = {};

void initializeSaveState()
{
    resetSaveData();
    saveReady = 0;
    activeSaveTask = 0;
    saveEnabled = 1;
    loadEnabled = 1;
    saveWork[0] = 0;
    saveWork[1] = 0;
    saveWork[2] = 0;
    saveWork[3] = 0;
    saveWork[4] = 0;
    saveReady = 1;
}

void beginAutoLoad()
{
    SaveTask *work = (SaveTask *)createTask(updateAutoLoad, 31000, sizeof(SaveTask), "MCGALOAD");
    activeSaveTask = work;
    saveSlot = -1;
    work->message = NoSaveMessage;
    work->phase = 0;
    autoLoadResult = 0;
}

void updateAutoLoad(void *data)
{
    SpritePacket text;
    SaveTask *work = (SaveTask *)data;
    int finished = 0;
    switch (work->phase) {
    case 0:
        if (!saveExists()) {
            autoLoadResult = 20;
            finished = 1;
            break;
        }
        ++work->phase;
    case 1:
        if (!readGameSave(&gameSave.data)) {
            autoLoadResult = 10;
            finished = 1;
            break;
        }
        progress = gameSave.data.progress;
        work->message = LoadComplete;
        work->timer = 60;
        ++work->phase;
    case 2:
        if (!--work->timer)
            finished = 1;
        break;
    }
    setPacketBlend(0, PacketTranslucent);
    if (work->message >= 0) {
        buildSprite(&text, &saveMessages[work->message]);
        setPacketTexture(0, saveMessages[work->message].texture);
        submitSprite(packetCursor, &text);
    }
    if (finished) {
        activeSaveTask = 0;
        destroyTask((Task *)data);
    }
}
