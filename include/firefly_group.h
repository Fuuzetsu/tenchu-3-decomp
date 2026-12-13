#pragma once

#include "game_math.h"
#include "task.h"

struct FireflyGroup;

struct GroupFirefly {
    Task unused;
    FireflyGroup *group;
    Vec4 start, target, center, position;
    float angle, turn, rise, radius, extraRadius;
    short brightness, scatter, phase, stop;
};

struct FireflyGroup : Task {
    Vec4 center;
    int phase, active, color;
    float spawnRate, inner, outer;
    GroupFirefly flies[10];
};

extern Vec4 fireflyCenters[31];
extern float fireflySpawnRates[31], fireflyInnerRadii[31], fireflyOuterRadii[31];

void createStage30Particles();
FireflyGroup *createFireflyGroup(const Vec4 *center, float rate, float inner, float outer);
void updateFireflyGroup(void *task);
void drawFireflyGroup(void *task);
int addGroupFirefly(FireflyGroup *group);
void updateGroupFirefly(void *data);
void drawGroupFirefly(void *data);
