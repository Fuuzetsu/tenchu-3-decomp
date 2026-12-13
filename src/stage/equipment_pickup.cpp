#include "stage_items.h"

WorldItem *spawnEquipment(ActorAttachment *equipment, const Vec4 *position, int category)
{
    WorldItem *current;
    unsigned flags = SkipItemModelRelease;
    current = (WorldItem *)allocateWorldItem(updateEquipment, updateEquipment, flags);
    if (current) {
        current->equipment = equipment;
        copyVector(&current->lighting.position, position);
        initWorldItem(current, &current->lighting.position, category, flags);
        registerWorldItem(current);
        activateWorldItem(current);
        current->phase = 0;
    }
    return current;
}

void updateEquipment(void *data)
{
    WorldItem *current = (WorldItem *)data;
    Vec4 position;
    Actor *actor;
    if (stageSignals & EndStage)
        current->phase = 2;
    if (current->flags & RetireItem) {
        if (current->flags & ItemReserved)
            current->equipment->parentModel->renderFlags |= 0x80000000;
        current->phase = 2;
    }
    switch (current->phase) {
    case 0:
        jointPosition(&position, current->equipment->parentModel, 1);
        copyVector(&current->lighting.position, &position);
        copyVector(&current->position, &position);
        staggerItemContact(current, 2, 0);
        break;
    case 1:
        actor = current->owner;
        if (!actor || (unsigned short)current->ownerAction != actor->action) {
            current->flags &= ~ItemReserved;
            activateWorldItem(current);
            current->phase = 0;
        }
        break;
    case 2:
        unregisterWorldItem(current);
        releaseWorldItem(current);
    }
}
