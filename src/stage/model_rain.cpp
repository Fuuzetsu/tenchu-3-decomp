#include "block_pool.h"
#include "linkage.h"
#include "model_rain.h"
#include "screen.h"
#include "stage.h"

DATA_SECTION RainBone rainBones[16] = {
    {12, 16}, {9, 20}, {9, 10}, {10, 11},
    {12, 13}, {13, 14}, {14, 15}, {16, 17},
    {17, 18}, {18, 19}, {21, 22}, {22, 23},
    {23, 24}, {26, 27}, {27, 28}, {28, 29}
};

DATA_SECTION RainTile rainTiles[5] = {
    {{{0, 1032}, {504, 1032}, {0, 1528}, {504, 1528}}},
    {{{0, 1032}, {504, 1032}, {0, 1528}, {504, 1528}}},
    {{{512, 1544}, {1016, 1544}, {512, 2040}, {1016, 2040}}},
    {{{512, 1544}, {1016, 1544}, {512, 2040}, {1016, 2040}}},
    {{{0, 3072}, {1016, 3072}, {0, 4088}, {1016, 4088}}}
};

Task *createRain(int amount, ModelLighting *model)
{
    ModelDrop *drop;
    ModelRain *task;
    int slot;
    if (gameFlags & SplitScreen)
        return 0;
    amount -= 3;
    if (amount <= 0)
        amount = 2;
    task = (ModelRain *)createTask(updateModelRain, 23000, sizeof(ModelRain), "rains");
    task->phase = 0;
    task->count = (unsigned short)amount;
    task->source = model;
    task->flags = 0x148;
    task->secondColor = 0x404030;
    task->color = 0x404030;
    task->tile = rainTiles[0];
    task->alternate = drawModelRain;
    task->group = 17;
    resourcePool.allocate((void **)&task->drops, amount * sizeof(ModelDrop));
    drop = task->drops;
    for (slot = 0; slot < amount; ++slot) {
        drop->phase = 0;
        drop->state = 0;
        drop->position.w = 1;
        drop->flags = 0;
        ++drop;
    }
    return task;
}

void updateModelRain(void *task)
{
    ModelRain *rain = (ModelRain *)task;
    if ((stageSignals & EndStage) || (rain->source->renderFlags & 0x400)) {
        resourcePool.release((void **)&rain->drops);
        destroyTask(rain);
        return;
    }
    renderModelRain(rain, 1);
}

void drawModelRain(void *task)
{
    ModelRain *rain = (ModelRain *)task;
    renderModelRain(rain, 0);
}
