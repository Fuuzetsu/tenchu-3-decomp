#include "block_pool.h"
#include "character_menu.h"
#include "linkage.h"

DATA_SECTION unsigned selectionWaveColor = 0;

SelectionWave *startSelectionWave(CharacterMenu *menu, int index, int parameter)
{
    // The Xbox build schedules cleanup immediately. It never builds the wave grid.
    SelectionWave *wave = (SelectionWave *)createTask(releaseSelectionWave, 18, sizeof(SelectionWave), "wave0");
    wave->phase = 0;
    wave->menu = menu;
    wave->index = index >= 10 ? index - 10 : index;
    wave->parameter = parameter;
    wave->buffers[0] = 0;
    wave->buffers[1] = 0;
    wave->buffers[2] = 0;
    wave->buffers[3] = 0;
    wave->buffers[4] = 0;
    switch (index) {
    case 0:
        wave->x = -50;
        wave->y = -120;
        wave->scale = 4.54f;
        wave->stepX = 0.15f;
        wave->stepY = 0.3f;
        wave->unknown54 = 32;
        wave->columns = 30;
        wave->rows = 20;
        break;
    case 1:
        wave->x = 0;
        wave->y = -120;
        wave->scale = 4.54f;
        wave->stepX = 0.14926f;
        wave->stepY = 0.297805f;
        wave->unknown54 = 32;
        wave->columns = 30;
        wave->rows = 20;
        break;
    case 10:
        wave->x = -404;
        wave->y = -120;
        wave->scale = 4.54f;
        wave->stepX = 0.15f;
        wave->stepY = 0.3f;
        wave->unknown54 = 32;
        wave->columns = 15;
        wave->rows = 20;
        break;
    case 11:
        wave->x = -404;
        wave->y = -120;
        wave->scale = 4.54f;
        wave->stepX = 0.14926f;
        wave->stepY = 0.297805f;
        wave->unknown54 = 32;
        wave->columns = 15;
        wave->rows = 20;
        break;
    case 12:
        wave->x = 484;
        wave->y = -120;
        wave->scale = 4.54f;
        wave->stepX = 0.15f;
        wave->stepY = 0.3f;
        wave->unknown54 = 32;
        wave->columns = 15;
        wave->rows = 20;
        break;
    case 13:
        wave->x = 484;
        wave->y = -120;
        wave->scale = 4.54f;
        wave->stepX = 0.14926f;
        wave->stepY = 0.297805f;
        wave->unknown54 = 32;
        wave->columns = 15;
        wave->rows = 20;
        break;
    case 20:
        wave->x = 10;
        wave->y = 10;
        wave->scale = 4.4f;
        wave->stepX = 0.14f;
        wave->stepY = 0.28f;
        wave->unknown54 = 32;
        wave->columns = 30;
        wave->rows = 20;
        break;
    }
    wave->verticesX = wave->columns + 1;
    wave->verticesY = wave->rows + 1;
    selectionWaveColor = 0x808080;
    return wave;
}

void releaseSelectionWave(void *data)
{
    SelectionWave *wave = (SelectionWave *)data;
    if (wave->buffers[0])
        resourcePool.release(&wave->buffers[0]);
    if (wave->buffers[1])
        resourcePool.release(&wave->buffers[1]);
    if (wave->buffers[2])
        resourcePool.release(&wave->buffers[2]);
    if (wave->buffers[3])
        resourcePool.release(&wave->buffers[3]);
    if (wave->buffers[4])
        resourcePool.release(&wave->buffers[4]);
    destroyTask(wave);
}
