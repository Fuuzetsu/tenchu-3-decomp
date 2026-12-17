#include "character.h"
#include "character_menu.h"
#include "linkage.h"
#include "model_motion.h"

DATA_SECTION short selectionModels[3] = {2, 6, 9};

DATA_SECTION SelectionMotion rikimaruSelectionPoses[5] = {
    {3, 1, -1, 1}, {4, 1, -1, 1}, {5, 0, FocusPose, 8}, {6, 0, RestPose, 20}, {2, 0, -1, 1}
};
DATA_SECTION SelectionMotion ayameSelectionPoses[5] = {
    {8, 1, -1, 1}, {9, 1, -1, 1}, {10, 0, FocusPose, 5}, {11, 0, RestPose, 1}, {7, 0, -1, 1}
};
DATA_SECTION SelectionMotion tesshuSelectionPoses[5] = {
    {13, 1, -1, 1}, {14, 1, -1, 1}, {15, 0, FocusPose, 1}, {16, 0, RestPose, 1}, {12, 0, -1, 1}
};
DATA_SECTION SelectionMotion japaneseTesshuPoses[5] = {
    {13, 1, -1, 1}, {14, 1, -1, 1}, {15, 0, FocusPose, 1}, {16, 0, RestPose, 1}, {17, 0, -1, 1}
};
DATA_SECTION SelectionMotion *selectionMotions[4] = {
    rikimaruSelectionPoses, ayameSelectionPoses, tesshuSelectionPoses, japaneseTesshuPoses
};

CharacterFigure *startCharacterFigure(CharacterMenu *menu, int index)
{
    CharacterFigure *actor = (CharacterFigure *)createTask(loadCharacterFigure, 4096,
                                                          sizeof(CharacterFigure), "char0");
    actor->phase = 0;
    actor->menu = menu;
    actor->character = index;
    actor->showEquipment = 0;
    actor->flags = 0;
    return actor;
}

void loadCharacterFigure(void *data)
{
    CharacterFigure *actor = (CharacterFigure *)data;
    CharacterMenu *menu = actor->menu;
    SelectionMotion *entry = &actor->poses[actor->requested];
    switch (actor->phase) {
    case 0:
        actor->unknown290 = 500;
        actor->unknown294 = -50;
        actor->modelId = selectionModels[actor->character];
        ++actor->phase;
        break;
    case 1:
        if (!loadActorModel(&actor->model, actor->modelId, 0))
            break;
        ++actor->phase;
        break;
    case 2:
        switch (actor->character) {
        case Rikimaru:
            startSelectionEquipment(menu, actor, 0);
            break;
        case Ayame:
            startSelectionEquipment(menu, actor, 0);
            startSelectionEquipment(menu, actor, 1);
            break;
        }
        actor->motion = menu->motion;
        ++actor->phase;
        break;
    case 3:
        actor->model.viewDetail[0] = 128;
        actor->model.viewDetail[1] = 128;
        zeroVector(&actor->model.rotation);
        setOrigin(&actor->model.position);
        actor->unknown280 = 0;
        initExternalMotion(&actor->model, actor->motion, 3);
        actor->unknown28c = 0;
        advanceModelAnimation(&actor->model);
        actor->unknown290 = 500;
        actor->model.motionFlags |= HoldFinalFrame;
        actor->unknown298 = 0;
        actor->unknown29c = 0;
        actor->unknown2a0 = 0;
        actor->model.nearest[0] = 0;
        actor->model.nearest[1] = 1;
        actor->model.nearest[2] = 2;
        actor->model.nearest[3] = 0;
        ++actor->phase;
        break;
    case 4:
        actor->update = updateCharacterFigure;
        actor->phase = 0;
        break;
    }
}

void releaseCharacterFigure(void *data)
{
    CharacterFigure *actor = (CharacterFigure *)data;
    switch (actor->phase) {
    case 0:
        ++actor->phase;
        break;
    case 1:
        releaseActorModel(&actor->model);
        destroyTask(actor);
        break;
    }
}

void redrawCharacterFigure(void *data)
{
    CharacterFigure *actor = (CharacterFigure *)data;
    CharacterMenu *menu = actor->menu;
    switch (actor->phase) {
    case 3:
    case 100:
        if (menu->visible & (1 << (actor->character + 10)))
            drawActorModel(&actor->model, 2);
        break;
    }
}
