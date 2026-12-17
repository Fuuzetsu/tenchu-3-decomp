#include "bees.h"
#include "linkage.h"

DATA_SECTION Vec4 stage3HiveSites[2] = {
    {3607, -820, -9503, 1}, {7533, -1400, -2379, 1}
};
DATA_SECTION Vec4 stage6HiveSites[1] = {{3370, -4400, -2050, 1}};

int hiveInRange(BeeHive *hive)
{
    Actor *player = playerActors[0];
    int active = 1;
    active *= areaIsActive(&hive->sites[hive->site], 0);
    active *= 7840000.0f > distanceSquared(&hive->sites[hive->site], &player->stagePosition) ? 1 : 0;
    return active;
}

int selectHiveSite(BeeHive *hive)
{
    Actor *player = playerActors[0];
    int i;
    for (i = 0; i < hive->siteCount; ++i) {
        if (areaIsActive(&hive->sites[i], 0) &&
            7840000.0f > distanceSquared(&hive->sites[i], &player->stagePosition)) {
            hive->site = (short)i;
            copyVector(&hive->position, &hive->sites[i]);
            copyVector(&hive->model.position, &hive->position);
            hive->baseHeight = hive->model.position.y;
            hive->position.y -= hive->height * 0.5f;
            return 1;
        }
    }
    return 0;
}

BeeHive *createHive(Vec4 *sites, short count)
{
    BeeHive *current;
    int i;
    Bee *bee;
    current = (BeeHive *)createTask(loadHive, 9150, sizeof(BeeHive), "Bee");
    if (current) {
        zeroVector(&current->rotation);
        initBody(current, sites, &current->rotation, 65, -160, 20000);
        current->bodyType = 2;
        current->shape = 0;
        current->collisionFlags = 1;
        current->alertTime = 0;
        current->phase = 0;
        current->flags = 0;
        current->scale = 1;
        current->scaleDelay = 0;
        current->activeBee = 0;
        current->shakeTime = 0;
        current->sites = sites;
        current->siteCount = count;
        current->site = 0;
        for (i = 0; i < 5; ++i) {
            bee = &current->bees[i];
            bee->update = loadBee;
            bee->phase = 0;
            bee->flags = 0;
            bee->hive = current;
            bee->index = (short)i;
        }
    }
    return current;
}

BeeHive *startStageHives()
{
    short count = 0;
    Vec4 *sites;
    switch (currentStage) {
    default:
        return 0;
    case 3:
        sites = stage3HiveSites;
        count = 2;
        break;
    case 6:
        sites = stage6HiveSites;
        count = 1;
    }
    return createHive(sites, count);
}
