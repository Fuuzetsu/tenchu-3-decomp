#include "area_loading.h"
#include "audio.h"
#include "block_pool.h"
#include "character.h"
#include "fade.h"
#include "game_state.h"
#include "inventory.h"
#include "item_selection.h"
#include "model_motion.h"
#include "resource.h"
#include "save.h"
#include "screen.h"
#include "settings.h"
#include "sky.h"
#include "stage.h"
#include "stage_lights.h"
#include "stage_resources.h"
#include "texture_cache.h"

extern void *graphicsDevice;

void loadItemSelection(void *data)
{
    unsigned short character;
    unsigned capacity;
    ItemSlot *carried;
    int code;
    signed char amount;
    int index;
    ItemSelection *display = (ItemSelection *)data;
    ArchiveEntry *files;
    Inventory *stockpile = &inventoryStorage.players[0];
    signed char id;
    carried = loadouts[0].slots;
    character = stageLayout;
    drawScreenQuad(0xffffff, 0xff000000, 0, 1);
    switch (display->phase) {
    case 0:
        finishFade(ToBlack);
        display->stage = currentStage;
        currentStage = 31;
        resetLights();
        loadStageLighting(33);
        gameFlags |= 0x1000000;
        capacity = itemSelectionFiles[gameLanguage].size;
        resourcePool.allocate((PoolAddress *)&display->archive, capacity);
        display->loaded = 0;
        startFileRead(itemSelectionFiles[gameLanguage].path, display->archive, capacity, &display->loaded);
        areaMeshes[0].setName("stg_model\\itemselect\\");
        areaMeshes[0].close();
        ++display->phase;
        // Fall through.
    case 1:
        if (!display->loaded)
            break;
        if (areaMeshes[0].open(graphicsDevice, "stg_model\\itemselect\\item.bgm"))
            ++display->phase;
        break;
    case 2:
        files = itemRoomIndex.directory.pages[releaseLanguage == 6 ? 6 : gameLanguage];
        display->geometry = (int *)unpackEntry(display->archive, &files[11]);
        display->textures = unpackEntry(display->archive, &files[12]);
        for (index = 0; index < 32; ++index) {
            code = itemMenu[character][index].id;
            if (code < 0)
                continue;
            initLegacyItem(&display->models[index], display->geometry +
                           itemModelOffsets[code == 5 && !useDefaultRegionLayout() ? 49 : code],
                           0, displayMesh[code], 0);
            copyVector(&display->models[index].position, &itemPositions[character][index]);
            display->models[index].position.w = 1;
            copyVector(&display->models[index].origin, &display->models[index].position);
            if (code == 23) {
                display->models[index].rotation.x = FLOAT_COMPONENT(itemPositions[character][index].w);
                display->models[index].rotation.y = 0;
                display->models[index].rotation.z = 0;
                display->models[index].rotation.w = 1;
            } else {
                display->models[index].rotation.x = 0;
                display->models[index].rotation.y = FLOAT_COMPONENT(itemPositions[character][index].w);
                display->models[index].rotation.z = 0;
                display->models[index].rotation.w = 1;
            }
            setModelLights(&display->models[index], 1, 2, 3, 4, 0);
            initBaseMotion(&display->models[index], 0);
        }
        if (display->stage > 10)
            initLegacyItem(&display->tree, 0, 0, itemRoomIndex.trees.files[itemRoomIndex.extra.stageTree[display->stage]], 1);
        else
            initLegacyItem(&display->tree, 0, 0, itemRoomIndex.trees.files[itemRoomIndex.directory.stageTree[display->stage]], 1);
        initStageDraw(&display->room, &areaMeshes[0], 0);
        display->entrance = unpackEntry(display->archive, &files[18]);
        display->exitCamera = unpackEntry(display->archive, &files[19]);
        resourcePool.release((PoolAddress *)&display->archive);
        primaryCamera->focalLength = 800;

        flames[0].count = 1;
        flames[0].positions[0].x = 0;
        flames[0].positions[0].y = -2;
        flames[0].positions[0].z = 150;
        flames[0].positions[0].w = 1;
        flameLights[0][0] = 2;
        createTorches(flames[0].positions, flameLights[0], &flames[0].count, 1, 21);
        candles.count = 2;
        candles.positions[0].x = -134;
        candles.positions[0].y = -235;
        candles.positions[0].z = 264;
        candles.positions[0].w = 1;
        candles.positions[1].x = -273;
        candles.positions[1].y = -135;
        candles.positions[1].z = 254;
        candles.positions[1].w = 1;
        createCandles(candles.positions, flameLights[0], &candles.count, 2, 21);
        startSkyPreset(1);
        display->window = startItemWindow();

        resetInventory(0);
        inventoryStorage.players[0].active = 1;
        for (index = 0; index < 32; ++index) {
            id = progress.inventory[character].items[index].id;
            if (id < 0)
                break;
            amount = progress.inventory[character].items[index].count;
            if (amount > itemLimits[id].stockLimit) {
                amount = itemLimits[id].stockLimit;
                progress.inventory[character].items[index].count = amount;
            }
            addStock(0, id + ItemCodeBase, amount);
        }
        for (index = 0; index < MaxCarriedTypes; ++index) {
            carried[index].item = -1;
            carried[index].count = 0;
            carried[index].radius = 16;
        }
        setupLoadout(0, 1);
        if (character == Tesshu) {
            display->funds = progress.inventory[Tesshu].funds;
            display->remaining = -1;
            display->cursor = 19;
        } else {
            display->remaining = 15;
            display->cursor = 15;
        }
        display->angle = 0;
        ++display->phase;
        break;
    case 3:
        textureCache.loadGroup("select_item_E.con", -1);
        for (index = 0; index < 5; ++index) {
            buildSprite(&display->labels[index], &itemLabels[index]);
            prepareSprite(&display->labels[index], 2);
        }
        if (character == Tesshu) {
            buildSprite(&display->labels[1], &itemLabels[7]);
            prepareSprite(&display->labels[1], 2);
            if (releaseLanguage == Japanese) {
                buildSprite(&display->labels[0], &itemLabels[8]);
                prepareSprite(&display->labels[1], 2);
            }
        }
        gameFlags &= ~0x1800000;
        playMusic(6);
        display->phase = 0;
        display->update = enterItemRoom;
        break;
    }
}
