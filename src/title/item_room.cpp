#include "area_loading.h"
#include "block_pool.h"
#include "character.h"
#include "doors.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "inventory.h"
#include "item_selection.h"
#include "model_motion.h"
#include "save.h"
#include "sky.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "texture_cache.h"

extern "C" void *memcpy(void *out, const void *source, unsigned size);

ItemSelection *openItemSelection(unsigned *choice)
{
    ItemSelection *menu = (ItemSelection *)createTask(loadItemSelection, 16, sizeof(ItemSelection), "SlItm");
    menu->phase = 0;
    menu->choice = choice;
    return menu;
}

void enterItemRoom(void *data)
{
    ItemSelection *task = (ItemSelection *)data;
    ItemMenuEntry *order = itemMenu[stageLayout];
    Stock *owned = &inventoryStorage.openingStock[1];
    int slot, object;
    if (inputCodes & EnableItems) {
        for (slot = 0; slot < 32; ++slot) {
            object = order[slot].id;
            if (object >= 0)
                owned[object].flags |= StockUnlocked;
        }
        inputCodes &= ~EnableItems;
    }

    switch (task->phase) {
    case 0:
        task->frames = *(int *)task->entrance;
        task->eyes = (Vec4 *)task->entrance + 1;
        task->targets = (Vec4 *)task->entrance + 1 + task->frames;
        startFade(20, FromBlack);
        ++task->phase;
        // Fall through.
    case 1:
        copyVector(&primaryCamera->eye, task->eyes++);
        copyVector(&primaryCamera->target, task->targets++);
        --task->frames;
        if (task->frames)
            break;
        task->phase = 0;
        task->update = updateItemSelection;
        break;
    }

    loadStageLighting(33);
    resetAreaDraws();
    submitModelNode(&task->room, 0);
    advanceModelAnimation(&task->tree);
    drawModel(&task->tree, 2);
    for (slot = 0; slot < 32; ++slot) {
        // The opening pass also tests stock[-1] for empty cells.
        if (owned[order[slot].id].flags & StockUnlocked) {
            advanceModelAnimation(&task->models[slot]);
            drawModel(&task->models[slot], 2);
        }
    }
}

void leaveItemRoom(void *data)
{
    ItemSelection *current = (ItemSelection *)data;
    unsigned short character = stageLayout;
    ItemMenuEntry *choices = itemMenu[character];
    int i;
    switch (current->phase) {
    case 0:
        current->frames = *(int *)current->exitCamera;
        current->eyes = (Vec4 *)current->exitCamera + 1;
        current->targets = (Vec4 *)current->exitCamera + 1 + current->frames;
        startFade(80, ToBlack);
        ++current->phase;
        // Fall through.
    case 1:
        copyVector(&primaryCamera->eye, current->eyes++);
        copyVector(&primaryCamera->target, current->targets++);
        --current->frames;
        if (current->frames)
            break;
        // Fall through.
    case 2:
        gameFlags |= 0x1000000;
        finishFade(ToBlack);
        ++current->phase;
        return;
    case 3:
        resourcePool.release((PoolAddress *)&current->exitCamera);
        resourcePool.release((PoolAddress *)&current->entrance);
        areaMeshes[0].close();
        updateStageArea = 0;
        drawStageModel = 0;
        stageActive = 0;
        releaseLegacyModel(&current->tree);
        for (i = 0; i < 32; ++i) {
            if (choices[i].id < 0)
                continue;
            releaseLegacyModel(&current->models[i]);
        }
        resourcePool.release((PoolAddress *)&current->textures);
        resourcePool.release((PoolAddress *)&current->geometry);
        stopSky();
        stopItemWindow(current->window);
        if (character == Tesshu)
            progress.inventory[Tesshu].funds = current->funds;
        currentStage = current->stage;
        stageActive = 0;
        textureCache.releaseGroup("select_item_E.con");
        memcpy(inventoryStorage.backup, loadouts, sizeof(Loadout));
        *current->choice = 1;
        destroyTask(current);
        return;
    }

    loadStageLighting(33);
    resetAreaDraws();
    submitModelNode(&current->room, 0);
    advanceModelAnimation(&current->tree);
    drawModel(&current->tree, 2);
    for (i = 0; i < 32; ++i) {
        if (choices[i].id < 0)
            continue;
        advanceModelAnimation(&current->models[i]);
        copyVector(&current->models[i].origin, &current->models[i].position);
        drawModel(&current->models[i], 2);
    }
}
