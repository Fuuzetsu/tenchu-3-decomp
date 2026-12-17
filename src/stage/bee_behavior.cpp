#include "bees.h"

void flyAroundHive(void *data)
{
    Bee *bee = (Bee *)data;
    if (bee->hive->flags & HiveAttacked) {
        bee->update = chaseHiveTarget;
        bee->phase = 0;
        return;
    }
    switch (bee->phase) {
    case 0:
        bee->flags |= BeeVisible;
        ++bee->phase;
        break;
    case 1:
        bee->flightPhase = 0;
        bee->flight = (short)randomBelow(4);
        ++bee->phase;
    case 2:
        switch (bee->flight) {
        default:
            if (steerBee(bee, &bee->hive->model.position))
                bee->phase = 1;
            break;
        case 1:
            if (circleHive(bee))
                bee->phase = 1;
            break;
        case 2:
            if (loopBee(bee))
                bee->phase = 1;
        }
    }
    drawBee(bee);
}

void chaseHiveTarget(void *data)
{
    Bee *bee = (Bee *)data;
    Vec4 target;
    switch (bee->phase) {
    case 0:
        bee->flags |= BeeVisible;
        bee->flightPhase = 0;
        ++bee->phase;
    case 1:
        beeDestination(bee, &target);
        if (!(bee->hive->flags & HiveAttacked)) {
            float distance = distanceSquared(&bee->model.position, &bee->hive->model.position);
            if (bee->hive->radius * bee->hive->radius >= distance) {
                bee->update = flyAroundHive;
                bee->phase = 0;
                return;
            }
            unregisterBee(bee);
        } else {
            registerBee(bee);
        }
        steerBee(bee, &target);
    }
    bee->shape = bee->hive->activeBee == bee->index ? 3 : 0;
    drawBee(bee);
}
