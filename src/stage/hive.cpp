#include "bees.h"
#include "actor_events.h"
#include "attack_target.h"
#include "screen.h"

void updateHive(void *data)
{
    BeeHive *current = (BeeHive *)data;
    int i;
    Bee *bee, *buzz;
    if (stageSignals & EndStage) {
        current->update = releaseHive;
        current->phase = 0;
        releaseHive(data);
        return;
    }
    if (!hiveInRange(current)) {
        current->update = waitForHive;
        unregisterHive(current);
        current->flags |= HiveHidden;
        current->phase = 0;
        current->shakeTime = 0;
        current->alertTime = 0;
        for (i = 0; i < 5; ++i) {
            bee = &current->bees[i];
            unregisterBee(bee);
        }
        return;
    }

    if (current->alertTime > 0) {
        current->alertTime -= gameFlags & Timing50Hz ? 1.2f : 1.0f;
        ++current->activeBee;
        if (current->activeBee >= 5)
            current->activeBee = 0;
    } else {
        current->flags &= ~HiveAttacked;
    }
    if (hitHive(current)) {
        current->flags |= HiveAttacked;
        current->alertTime = 6 * (gameFlags & Timing50Hz ? 50.0f : 60.0f);
        current->target = nearestLivingActor(&current->model.position, 1000000);
        current->shakeTime = 8;
        current->bodyType = 2;
    }

    if (current->shakeTime >= 0) {
        current->model.position.y = sine(current->shakeAngle) * 5 + current->baseHeight;
        current->shakeAngle = wrapAngle(current->shakeAngle + 1.5707964f);
        current->shakeTime -= 1;
    } else {
        current->bodyType = 2;
        current->model.position.y = current->baseHeight;
    }
    if (--current->scaleDelay < 0) {
        current->scale = current->scale == 1 ? 0.96f : 1.0f;
        current->scaleDelay = 4;
    }
    drawHive(current);
    for (i = 0; i < 5; ++i) {
        bee = &current->bees[i];
        bee->update(bee);
        if (i == 0)
            buzz = bee;
    }
    if (current->soundDelay <= 0) {
        if (current->flags & HiveAttacked) {
            playActorSound(0xef5, buzz);
            current->soundDelay = 90;
        }
    } else {
        --current->soundDelay;
    }
}

void waitForHive(void *data)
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
    if (selectHiveSite(current)) {
        current->update = updateHive;
        registerHive(current);
        current->flags &= ~HiveHidden;
        current->phase = 0;
        for (i = 0; i < 5; ++i) {
            bee = &current->bees[i];
            copyVector(&bee->model.position, &current->model.position);
            copyVector(&bee->center, &current->model.position);
            copyVector(&bee->position, &current->model.position);
            bee->flags = BeeReady | BeeVisible;
            bee->flightPhase = 0;
            bee->phase = 0;
        }
    }
}
