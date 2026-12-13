#include "linkage.h"
#include "stage.h"
#include "stage_scenery.h"

DATA_SECTION BackgroundBlock stage0Background[] = {
    {0xd70d0, 0x40b0, 0x10b20, 2}, {}
};
DATA_SECTION BackgroundBlock stage1Background[] = {
    {0x6e2c0, 0x98e0, 0x105a0, 0x100}, {}
};
DATA_SECTION BackgroundBlock stage3Background[] = {
    {0x10bef0, 0x11430, 0x10520, 0x400000}, {}
};
DATA_SECTION BackgroundBlock stage6Background[] = {
    {0x4d0a0, 0x71e0, 0x108a0, 0x100},
    {0x45ec0, 0x71e0, 0x108a0, 0x20000}, {}
};
DATA_SECTION BackgroundBlock stage7Background[] = {
    {0xe2a60, 0xd170, 0x106a0, 0x800}, {}
};

extern unsigned stageBlockCount;
extern void *stageBlocks[16];

struct BackgroundEntry {
    unsigned mask;
    unsigned char work[0x600];
};

struct BackgroundTask : Task {
    int count;
    unsigned short index;
    BackgroundEntry entries[16];
};

// All four work hooks point to folded no-ops on Xbox.
int prepareBackgroundBlock(void *block);
void initBackgroundEntry(void *work, void *block);
void submitBackgroundEntry(void *work, int mode);
void closeBackgroundEntry(void *work);

void releaseBackgroundTask(void *task)
{
    BackgroundTask *bg = (BackgroundTask *)task;
    switch (bg->index) {
    case 0:
        for (bg->index = 0; bg->index < bg->count; ++bg->index)
            closeBackgroundEntry(bg->entries[bg->index].work);
        ++bg->index;
        break;
    default:
        destroyTask(bg);
    }
}

void updateBackgroundTask(void *task)
{
    BackgroundTask *bg = (BackgroundTask *)task;
    if (stageSignals & EndStage) {
        bg->index = 0;
        bg->update = releaseBackgroundTask;
        bg->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    for (bg->index = 0; bg->index < bg->count; ++bg->index) {
        if (bg->entries[bg->index].mask && !(activeAreaMask & bg->entries[bg->index].mask))
            continue;
        submitBackgroundEntry(bg->entries[bg->index].work, 0);
    }
}

void createBackgroundTask(const BackgroundBlock *blocks)
{
    BackgroundTask *bg = (BackgroundTask *)createTask(updateBackgroundTask, 7000, sizeof(BackgroundTask), "BgClt");
    if (bg) {
        bg->count = stageBlockCount;
        for (bg->index = 0; bg->index < bg->count; ++bg->index) {
            prepareBackgroundBlock(stageBlocks[bg->index]);
            initBackgroundEntry(bg->entries[bg->index].work, stageBlocks[bg->index]);
            bg->entries[bg->index].mask = blocks->mask;
            ++blocks;
        }
        bg->alternate = updateBackgroundTask;
    }
}
