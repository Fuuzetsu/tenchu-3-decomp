#include "character.h"
#include "character_menu.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "projection.h"
#include "weapon_effects.h"

DATA_SECTION short selectionEquipment[3] = {1, 20, 10};

SelectionEquipment *startSelectionEquipment(CharacterMenu *menu, CharacterFigure *figure, int side)
{
    SelectionEquipment *task = (SelectionEquipment *)createTask(updateSelectionEquipment, 9300,
                                                                sizeof(SelectionEquipment), "weapon");
    task->phase = 0;
    task->menu = menu;
    task->figure = figure;
    task->preset = selectionEquipment[figure->character];
    task->parent = &figure->model;
    switch (figure->character) {
    default:
        task->joint = 5;
        break;
    case Ayame:
        task->joint = side ? 7 : 5;
        break;
    case Tesshu:
        task->joint = 5;
        break;
    }
    zeroVector(&task->model.rotation);
    return task;
}

void updateSelectionEquipment(void *data)
{
    SelectionEquipment *equipment = (SelectionEquipment *)data;
    CharacterMenu *selection = equipment->menu;
    CharacterFigure *current = equipment->figure;
    WeaponPreset *spec = &weaponPresets[equipment->preset];
    Vec4 angles;
    int i;
    if (selection->closing)
        equipment->phase = 1000;
    switch (equipment->phase) {
    case 0:
        copyVector(&angles, &equipment->model.rotation);
        if (equipment->preset == 1)
            initLegacyItem(&equipment->model, (const int *)(selection->equipment + spec->offset), 0, 71, 0);
        else
            initLegacyItem(&equipment->model, (const int *)(selection->equipment + spec->offset), 0, 73, 0);
        copyVector(&equipment->model.rotation, &angles);
        initBaseMotion(&equipment->model, 0);
        setOrigin(&equipment->model.position);
        equipment->model.nearest[0] = 0;
        equipment->model.nearest[1] = 0;
        equipment->model.nearest[2] = 2;
        equipment->model.nearest[3] = 3;
        equipment->model.viewDetail[1] = 128;
        equipment->model.viewDetail[0] = 128;
        ++equipment->phase;
        // Fall through.
    case 1:
        if (equipment->parent) {
            attachModel(&equipment->model, equipment->parent, equipment->joint, 0);
            ++equipment->phase;
        }
        break;
    case 2:
        for (i = 0; i < 4; ++i)
            equipment->model.nearest[i] = current->model.nearest[i];
        equipment->model.ambientIndex = current->model.ambientIndex;
        if (current->showEquipment) {
            advanceModelAnimation(&equipment->model);
            setProjection(&equipment->model.transform);
            copyVector(&equipment->model.origin, &equipment->model.position);
            drawModel(&equipment->model, 0x1002);
        }
        break;
    case 1000:
        equipment->update = releaseSelectionEquipment;
        equipment->phase = 0;
        break;
    }
}

void releaseSelectionEquipment(void *data)
{
    SelectionEquipment *task = (SelectionEquipment *)data;
    switch (task->phase) {
    case 0:
        ++task->phase;
        break;
    case 1:
        releaseLegacyModel(&task->model);
        destroyTask(task);
        break;
    }
}
