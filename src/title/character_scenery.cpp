#include "character_menu.h"
#include "lens_flare.h"
#include "model_draw.h"
#include "model_motion.h"

SelectionScenery *startSelectionScenery(CharacterMenu *menu, int index)
{
    short queue[6] = {16, 16, 22, 22, 22, 20};
    int priority = queue[index];
    SelectionScenery *background = (SelectionScenery *)createTask(updateSelectionScenery, priority,
                                                           sizeof(SelectionScenery), "BG3D");
    background->phase = 0;
    background->menu = menu;
    background->piece = index;

    // The old packed geometry offsets survive even though initLegacyItem
    // opens individual meshes by file number and ignores the address.
    switch (index) {
    case LeftPaper:
        background->geometry = menu->background;
        background->textures = menu->textures;
        break;
    case RightPaper:
        background->geometry = menu->background + 0x2690;
        background->textures = menu->textures;
        break;
    case LeftScreen:
        background->geometry = menu->background + 0x4d20;
        background->textures = menu->textures;
        break;
    case RightScreen:
        background->geometry = menu->background + 0x60cc0;
        background->textures = menu->textures;
        break;
    case ScreenFrame:
        background->geometry = menu->background + 0xae230;
        background->textures = menu->textures;
        break;
    case TesshuShadow:
        background->geometry = menu->background + 0xae030;
        background->textures = menu->textures;
        break;
    }
    return background;
}

void updateSelectionScenery(void *data)
{
    SelectionScenery *background = (SelectionScenery *)data;
    CharacterMenu *menu = background->menu;
    int i;
    float intensity;
    Vec4 lightDir;
    switch (background->phase) {
    case 0:
        switch (background->piece) {
        case LeftPaper:
            initLegacyItem(&background->model, (const int *)background->geometry, 0, 493, 1);
            break;
        case RightPaper:
            initLegacyItem(&background->model, (const int *)background->geometry, 0, 494, 1);
            break;
        case LeftScreen:
            initLegacyItem(&background->model, (const int *)background->geometry, 0, 495, 1);
            break;
        case RightScreen:
            initLegacyItem(&background->model, (const int *)background->geometry, 0, 496, 1);
            break;
        case ScreenFrame:
            initLegacyItem(&background->model, (const int *)background->geometry, 0, 497, 1);
            break;
        case TesshuShadow:
            initLegacyItem(&background->model, (const int *)background->geometry, 0, 498, 1);
            break;
        }
        background->model.rotation.x = 0;
        background->model.rotation.y = 0;
        background->model.rotation.z = 0;
        background->model.rotation.w = 1;
        background->model.position.x = 0;
        background->model.position.y = 0;
        background->model.position.z = 0;
        background->model.position.w = 1;
        if (menu->layout) {
            switch (background->piece) {
            case LeftPaper:
            case LeftScreen:
                background->model.position.x = -60;
                background->model.position.y = 0;
                background->model.position.z = 0;
                background->model.position.w = 1;
                break;
            case RightPaper:
            case RightScreen:
                background->model.position.x = 60;
                background->model.position.y = 0;
                background->model.position.z = 0;
                background->model.position.w = 1;
                break;
            }
        }
        background->model.ambientIndex = 1;
        background->model.nearest[0] = 0;
        background->model.nearest[1] = 0;
        background->model.nearest[2] = 0;
        background->model.nearest[3] = 1;
        initBaseMotion(&background->model, 0);
        ++background->phase;
        return;
    case 1:
        background->alternate = redrawSelectionScenery;
        ++background->phase;
        return;
    case 2:
        if (background->piece == LeftScreen || background->piece == RightScreen)
            background->model.lightScale.x = 16;
        else
            background->model.lightScale.x = 128;
        background->model.lightScale.y = 16;
        background->model.lightScale.z = 16;
        ++background->phase;
        // Fall through.
    case 3:
        if (menu->signals & EnableSelection)
            ++background->phase;
        break;
    case 4:
        background->model.lightScale.x = 128;
        background->model.lightScale.y = 128;
        background->model.lightScale.z = 128;
        background->phase = 100;
        // Fall through.
    case 100:
        if (menu->closing) {
            background->update = releaseSelectionScenery;
            background->phase = 0;
            break;
        }
        if (menu->layout) {
            intensity = 1;
            lightDir.x = -0.14835298f;
            lightDir.y = 3.1241393f;
            lightDir.z = 0;
            lightDir.w = 1;
            drawDirectionalEffect(0, intensity, &lightDir, 0);
        }
        if (background->piece >= LeftScreen && background->piece <= ScreenFrame) {
            for (i = 0; i < 4; ++i)
                background->model.nearest[i] = menu->lightSets[0][i];
            background->model.ambientIndex = menu->lightSets[0][4];
        } else {
            for (i = 0; i < 4; ++i)
                background->model.nearest[i] = menu->lightSets[1][i];
            background->model.ambientIndex = menu->lightSets[1][4];
        }
        break;
    }
    advanceModelAnimation(&background->model);
    updateModelBounds(&background->model);
    if (menu->visible & (1 << (background->piece + 4))) {
        copyVector(&background->model.origin, &background->model.position);
        drawModel(&background->model, 2);
    }
}

void redrawSelectionScenery(void *data)
{
    SelectionScenery *part = (SelectionScenery *)data;
    drawModel(&part->model, 0);
}

void releaseSelectionScenery(void *data)
{
    SelectionScenery *part = (SelectionScenery *)data;
    switch (part->phase) {
    case 0:
        ++part->phase;
        break;
    case 1:
        releaseLegacyModel(&part->model);
        destroyTask(part);
        break;
    }
}
