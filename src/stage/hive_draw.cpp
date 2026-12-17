#include "bees.h"
#include "model_draw.h"
#include "model_motion.h"
#include "view.h"

void drawBee(Bee *bee)
{
    if (bee->flags & BeeVisible) {
        bee->model.position.w = 1;
        advanceModelAnimation(&bee->model);
        updateModelBounds(&bee->model);
        drawModel(&bee->model, 0x1002);
    }
}

void drawHive(BeeHive *hive)
{
    Actor *player = playerActors[0];
    if (!(hive->flags & HiveHidden)) {
        applyRotationX(&hive->model.transform, &identity, hive->model.rotation.x);
        hive->model.transform.rows[0].x = hive->scale;
        hive->model.transform.rows[1].y = hive->scale;
        hive->model.transform.rows[2].z = hive->scale;
        applyRotationY(&hive->model.transform, &hive->model.transform, hive->model.rotation.y);
        translateMatrix(&hive->model.transform, &hive->model.transform, &hive->model.position);
        resetJointWorld(&hive->model);
        updateModelBounds(&hive->model);
        drawModel(&hive->model, 0x1002);
    }
}

void releaseHive(void *data)
{
    BeeHive *current = (BeeHive *)data;
    int i;
    Bee *bee;
    switch (current->phase) {
    case 0:
        current->alternate = 0;
        unregisterHive(current);
        for (i = 0; i < 5; ++i) {
            bee = &current->bees[i];
            // The game passes the hive itself on all five iterations.
            unregisterBee((Bee *)current);
        }
        ++current->phase;
        break;
    case 1:
        releaseLegacyModel(&current->model);
        ++current->phase;
    case 2:
        for (i = 0; i < 5; ++i) {
            bee = &current->bees[i];
            releaseLegacyModel(&bee->model);
        }
        ++current->phase;
        break;
    case 3:
        destroyTask((Task *)data);
    }
}

void redrawHive(void *data)
{
    BeeHive *current = (BeeHive *)data;
    int i;
    Bee *bee;
    if (stageSignals & EndStage) {
        current->update = releaseHive;
        current->phase = 0;
        releaseHive(data);
        return;
    }
    drawHive(current);
    for (i = 0; i < 5; ++i) {
        bee = &current->bees[i];
        drawBee(bee);
    }
}
