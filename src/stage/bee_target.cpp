#include "bees.h"
#include "body_list.h"
#include "item_actions.h"

void registerBee(Bee *bee)
{
    if (!(bee->flags & BeeRegistered)) {
        registerActor(bee);
        assignActorSerial(bee);
        bee->flags |= BeeRegistered;
    }
}

void unregisterBee(Bee *bee)
{
    if (bee->flags & BeeRegistered) {
        unregisterActor(bee);
        bee->flags &= ~BeeRegistered;
    }
}

void beeDestination(Bee *bee, Vec4 *point)
{
    Actor *actor;
    float elevation;
    if (!(bee->hive->flags & HiveAttacked)) {
        copyVector(point, &bee->hive->model.position);
        return;
    }
    actor = bee->hive->target;
    if (!bee->hive->target) {
        copyVector(point, &bee->hive->model.position);
        return;
    }
    if (actor->stateFlags & StateOnCeiling) {
        copyVector(point, &actor->lighting.position);
        return;
    }
    elevation = absoluteValue(actor->type->height * 0.67f);
    if (elevation > absoluteValue(actor->height)) {
        copyVector(point, &actor->lighting.position);
        return;
    }
    copyVector(point, &actor->stagePosition);
    point->y -= elevation;
}

void registerHive(BeeHive *hive)
{
    if (!(hive->flags & HiveRegistered)) {
        registerActor(hive);
        assignActorSerial(hive);
        hive->flags |= HiveRegistered;
    }
}

void unregisterHive(BeeHive *hive)
{
    if (hive->flags & HiveRegistered) {
        unregisterActor(hive);
        hive->flags &= ~HiveRegistered;
    }
}

int hitHive(BeeHive *hive)
{
    int hit = 0;
    if (hive->source && hive->contactType) {
        switch (hive->source->category) {
        case 13007:
            hit = 0;
            break;
        case 10005: case 10006: case 10008: case 10023: case 10027: case 10055:
            retireWorldItem((WorldItem *)hive->source);
        default:
            hit = 1;
        }
    }
    return hit;
}
