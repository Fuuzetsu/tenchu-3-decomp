#include "stage_traps.h"
#include "attachment.h"
#include "model_draw.h"
#include "model_motion.h"

TrapMaster *startStageTraps()
{
    TrapMaster *master = (TrapMaster *)createTask(loadStageTraps, 9150, sizeof(TrapMaster), "Trap");
    if (master) {
        master->phaseC = 0;
        master->phaseB = 0;
        master->phase = 0;
        master->timerC = 0;
        master->timerB = 0;
        master->timer = 0;
        master->zone = 0;
        master->previousZone = master->zone;
    }
    return master;
}

void loadStageTraps(void *data)
{
    TrapMaster *master = (TrapMaster *)data;
    TrapShadows *shadows;
    switch (master->phase) {
    case 0:
        initSharedModel(&master->models[master->timer], 0, 0, &legacyEquipment[17], 0);
        master->models[master->timer].viewDetail[1] = 128;
        master->models[master->timer].viewDetail[0] = 128;
        master->models[master->timer].unknown166 = 30;
        master->traps[master->timer].flags = 0;
        master->traps[master->timer].model = 0;
        highlightModel(&master->models[master->timer]);
        ++master->timer;
        if (master->timer >= 12)
            ++master->phase;
        break;
    case 1:
        createTrapCannon(&upperCannons[0], &upperCannons[1], 10018, 0, 1);
        createTrapCannon(&upperCannons[2], &upperCannons[3], 10018, 0, 2);
        createTrapCannon(&sideCannon[0], &sideCannon[1], 10018, 0, 3);
        createGasTrap(&gasVent);
        ++master->phase;
        break;
    case 2:
        createMagmaTrap(magmaPaths, 3, 10, magmaBounds);
        ++master->phase;
    case 3:
        shadows = (TrapShadows *)createTask(drawTrapShadows, 22000, sizeof(TrapShadows), "TrapS");
        if (shadows) {
            shadows->alternate = drawTrapShadows;
            shadows->master = master;
            shadows->unknown24 = 0;
        }
        master->update = updateStageTraps;
        master->alternate = redrawStageTraps;
        master->phase = 0;
    }
}

void releaseStageTraps(void *data)
{
    TrapMaster *current = (TrapMaster *)data;
    int i;
    switch (current->phase) {
    case 0:
        current->alternate = 0;
        for (i = 0; i < 12; ++i)
            unregisterTrap(&current->traps[i]);
        ++current->phase;
        break;
    case 1:
        for (i = 0; i < 12; ++i)
            releaseLegacyModel(&current->models[i]);
        ++current->phase;
        break;
    case 2:
        destroyTask(current);
    }
}

void redrawStageTraps(void *data)
{
    TrapMaster *current = (TrapMaster *)data;
    int i;
    TrapBody *trap;
    if (stageSignals & EndStage) {
        current->update = releaseStageTraps;
        current->phase = 0;
        releaseStageTraps(data);
        return;
    }
    for (i = 0; i < 12; ++i) {
        trap = &current->traps[i];
        if (trap->model && (trap->flags & TrapVisible)) {
            trap->model->position.w = 1;
            advanceModelAnimation(trap->model);
            updateModelBounds(trap->model);
            if (drawModel(trap->model, 0x1002) != -1 && (trap->flags & TrapTrail))
                drawMotionTrail(trap->trail, &trap->model->transform);
        }
    }
}

void updateStageTraps(void *data)
{
    TrapMaster *current = (TrapMaster *)data;
    int i;
    if (stageSignals & EndStage) {
        current->update = releaseStageTraps;
        current->phase = 0;
        releaseStageTraps(data);
        return;
    }
    current->zone = (short)selectTrapZone();
    if (current->previousZone != current->zone) {
        for (i = 0; i < 12; ++i) {
            current->traps[i].shape = 0;
            unregisterTrap(&current->traps[i]);
            current->traps[i].flags = 0;
        }
        current->phase = 0;
        current->phaseB = 0;
        current->phaseC = 0;
    }
    switch (current->zone) {
    case 1:
        launchSpikeRow(current);
        break;
    case 2:
        extendSpikeRow(current);
        break;
    case 3:
        launchItemVolley(current);
        break;
    case 4:
        placeBlastTraps(current);
        break;
    case 7:
        extendShortRow(current);
        break;
    case 9:
        extendFirstRow(current);
        extendSecondRow(current);
        extendThirdRow(current);
    }
    current->previousZone = current->zone;
}
