#include "bees.h"
#include "model_draw.h"
#include "model_motion.h"

void loadBee(void *data)
{
    Bee *bee = (Bee *)data;
    switch (bee->phase) {
    case 0:
        initSharedModel(&bee->model, 0, 0, &legacyItems[64], 0);
        bee->model.viewDetail[1] = 128;
        bee->model.viewDetail[0] = 128;
        bee->model.unknown166 = 30;
        ++bee->phase;
        break;
    case 1:
        attachModel(&bee->model, 0, 0, 0);
        initBaseMotion(&bee->model, 0);
        copyVector(&bee->model.position, &bee->hive->model.position);
        copyVector(&bee->center, &bee->model.position);
        zeroVector(&bee->model.rotation);
        bee->model.rotation.y = randomUnit() * 2 * 3.1415927f;
        bee->flags |= BeeReady;
        bee->turnStep = 0;
        bee->angle = 0;
        initBody(bee, &bee->model.position, &bee->model.rotation, 20, -10, 13007);
        bee->bodyType = 0;
        bee->shape = 3;
        bee->damageFlags = 0x8d0000;
        bee->collisionFlags = 0;
        bee->damage = 15;
        ++bee->phase;
    case 2:
        bee->update = flyAroundHive;
        bee->phase = 0;
        bee->flightPhase = 0;
    }
}

void loadHive(void *data)
{
    BeeHive *current = (BeeHive *)data;
    int i;
    Bee *bee;
    switch (current->phase) {
    case 0:
        initSharedModel(&current->model, 0, 0, &legacyItems[65], 0);
        current->model.viewDetail[1] = 128;
        current->model.viewDetail[0] = 128;
        current->model.unknown166 = 30;
        ++current->phase;
        break;
    case 1:
        attachModel(&current->model, 0, 0, 0);
        copyVector(&current->model.position, &current->position);
        current->baseHeight = current->model.position.y;
        current->position.y -= current->height * 0.5f;
        copyVector(&current->model.rotation, &current->rotation);
        current->shakeAngle = 0;
        current->soundDelay = 0;
        ++current->phase;
        break;
    case 2:
        for (i = 0; i < 5; ++i) {
            bee = &current->bees[i];
            bee->update(bee);
        }
        for (i = 0; i < 5; ++i) {
            bee = &current->bees[i];
            if (!(bee->flags & BeeReady))
                break;
        }
        if (i == 5)
            ++current->phase;
        break;
    case 3:
        registerHive(current);
        current->update = updateHive;
        current->alternate = redrawHive;
        current->phase = 0;
    }
}
