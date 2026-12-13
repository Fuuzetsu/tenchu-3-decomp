#include "firefly_group.h"
#include "stage.h"

void createStage30Particles()
{
    int i;
    for (i = 0; i < 31; ++i)
        createFireflyGroup(&fireflyCenters[i], fireflySpawnRates[i], fireflyInnerRadii[i], fireflyOuterRadii[i]);
}

FireflyGroup *createFireflyGroup(const Vec4 *center, float rate, float inner, float outer)
{
    FireflyGroup *group = (FireflyGroup *)createTask(updateFireflyGroup, 23000, sizeof(FireflyGroup), "FF2_M");
    int j;
    if (group) {
        group->alternate = drawFireflyGroup;
        group->group = 17;
        copyVector(&group->center, center);
        group->color = (int)group->center.w;
        group->center.w = 1;
        group->phase = 0;
        group->active = 0;
        group->spawnRate = FLOAT_COMPONENT(rate);
        group->inner = FLOAT_COMPONENT(inner);
        group->outer = FLOAT_COMPONENT(outer);
        for (j = 0; j < 10; ++j)
            group->flies[j].group = 0;
    }
    return group;
}

void updateFireflyGroup(void *task)
{
    FireflyGroup *site = (FireflyGroup *)task;
    int i, initial, seed;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (site->phase) {
    case 0:
        seed = randomBelow(10);
        for (initial = 0; initial < seed; ++initial)
            addGroupFirefly(site);
        ++site->phase;
        break;
    case 1:
        if (site->active < 10 && randomUnit() < site->spawnRate)
            addGroupFirefly(site);
    }
    for (i = 0; i < 10; ++i) {
        if (site->flies[i].group)
            updateGroupFirefly(&site->flies[i]);
    }
}

void drawFireflyGroup(void *task)
{
    FireflyGroup *group = (FireflyGroup *)task;
    int j;
    for (j = 0; j < 10; ++j) {
        if (group->flies[j].group)
            drawGroupFirefly(&group->flies[j]);
    }
}

int addGroupFirefly(FireflyGroup *group)
{
    FireflyGroup *cloud = group;
    int i;
    for (i = 0; i < 10; ++i) {
        if (!cloud->flies[i].group)
            break;
    }
    cloud->flies[i].group = group;
    cloud->flies[i].phase = 0;
    cloud->flies[i].stop = 0;
    return 0;
}
