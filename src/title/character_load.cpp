#include "block_pool.h"
#include "character_menu.h"
#include "game_state.h"
#include "model_motion.h"
#include "resource.h"
#include "save.h"
#include "settings.h"
#include "texture_cache.h"
#include "view.h"

int loadResultTexture(unsigned char *archive, ArchiveEntry *entry, int mode);
void selectResultTexture(int slot, int mode);

CharacterMenu *openCharacterSelection(unsigned *choice, int mode)
{
    CharacterMenu *menu = (CharacterMenu *)createTask(loadCharacterMenu, 16, sizeof(CharacterMenu), "chara");
    menu->phase = 0;
    menu->closing = 0;
    menu->choice = choice;
    menu->layout = progress.unlocks & 4 ? 1 : gameLanguage ? 2 : 0;
    menu->signals = 0;
    menu->visible = 0;
    menu->flame = 0;
    menu->haze = 0;
    menu->wind = startWind(0.1f, 0, 3000);
    return menu;
}

void loadCharacterMenu(void *data)
{
    CharacterMenu *menu = (CharacterMenu *)data;
    Vec4 lightColor;
    int page;
    unsigned size;
    SelectionLabels *caption;
    SelectionLights *fire;
    SelectionCamera *cam;

    lightColor.x = 0.287f;
    lightColor.y = 0.319f;
    lightColor.z = 0.365f;
    lightColor.w = 1;
    switch (menu->phase) {
    case 0:
        gameFlags |= 0x1000000;
        prepareResource(0);
        size = selectionFiles[gameLanguage].size;
        resourcePool.allocate((PoolAddress *)&menu->archive, size);
        menu->loaded = 0;
        startFileRead(selectionFiles[gameLanguage].path, menu->archive, size, &menu->loaded);
        resetLights();
        loadStageLighting(31);
        setAmbientColor(1, &lightColor);
        for (page = 0; page < 4; ++page)
            menu->pose[page] = 0;
        menu->color = 0x808080;
        ++menu->phase;
        break;
    case 1:
        if (menu->loaded) {
            textureCache.loadGroup("charselect.con", -1);
            gameFlags &= ~0x1800000;
            for (page = 0; page < 5; ++page) {
                menu->slots[page] = loadResultTexture(menu->archive, &selectionPages[gameLanguage][page], 0);
                selectResultTexture(menu->slots[page], 0);
            }
            menu->motion = unpackEntry(menu->archive, &selectionPages[gameLanguage][7]);
            markMotionBank(menu->motion);
            resourcePool.release((PoolAddress *)&menu->archive);
            ++menu->phase;
            textureCache.loadGroup("chr_sel_moji_E.con", -1);
        }
        break;
    case 2:
        menu->closing = 0;
        startSelectionScenery(menu, 0);
        startSelectionScenery(menu, 1);
        startSelectionScenery(menu, 2);
        startSelectionScenery(menu, 3);
        startSelectionScenery(menu, 4);
        if (!menu->layout) {
            startSelectionScenery(menu, 5);
            startSelectionEffect(menu, 0, 12);
            startSelectionEffect(menu, 1, 12);
        } else {
            startSelectionEffect(menu, 10, 12);
            startSelectionEffect(menu, 11, 12);
            startSelectionEffect(menu, 12, 12);
            startSelectionEffect(menu, 13, 12);
        }

        cam = (SelectionCamera *)createTask(applySelectionCamera, 16, sizeof(SelectionCamera), "camera");
        cam->phase = 0;
        switch (menu->layout) {
        case 0:
            cam->eye.x = 0;
            cam->eye.y = -134.22202f;
            cam->eye.z = -230.57549f;
            cam->eye.w = 1;
            cam->target.x = 0;
            cam->target.y = -155.20221f;
            cam->target.z = -0.073035f;
            cam->target.w = 1;
            break;
        case 1:
        case 2:
            cam->eye.x = 0;
            cam->eye.y = -134.22202f;
            cam->eye.z = -230.57549f;
            cam->eye.w = 1;
            cam->target.x = 0;
            cam->target.y = -155.20221f;
            cam->target.z = -0.073035f;
            cam->target.w = 1;
            break;
        }
        caption = (SelectionLabels *)createTask(drawSelectionLabels, 30000, sizeof(SelectionLabels), "moji");
        caption->phase = 0;
        caption->menu = menu;
        caption->layout = menu->layout;
        fire = (SelectionLights *)createTask(updateSelectionLights, 15, sizeof(SelectionLights), "fire");
        fire->phase = 0;
        fire->menu = menu;
        fire->mask = 0x92;
        fire->mode = 3;
        startSelectionShadow(menu, 0);
        menu->figures[0] = startCharacterFigure(menu, 0);
        menu->figures[1] = startCharacterFigure(menu, 1);
        if (menu->layout)
            menu->figures[2] = startCharacterFigure(menu, 2);
        menu->update = updateCharacterMenu;
        menu->phase = 0;
        break;
    }
}

void applySelectionCamera(void *data)
{
    SelectionCamera *cam = (SelectionCamera *)data;
    switch (cam->phase) {
    case 0:
        copyVector(&primaryCamera->target, &cam->target);
        copyVector(&primaryCamera->eye, &cam->eye);
        primaryCamera->focalLength = 800;
        ++cam->phase;
        break;
    case 1:
        destroyTask(cam);
        break;
    }
}
