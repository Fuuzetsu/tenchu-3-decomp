#pragma once

#include "lighting.h"
#include "task.h"

struct FlyEffect : Task {
    Vec4 target, center, position;
    float angle, turn, rise;
    short frame;
    ModelLighting *source;
    short phase, stop;
};

struct FlyingSprite : Task {
    const Vec4 *target;
    Vec4 center, position;
    float angle, turn, rise, radius, extraRadius;
    short frame, scatter, phase, stop;
};

struct FireflyGlow : Task {
    Vec4 center;
};

FlyEffect *createFly(ModelLighting *model);
void updateFly(void *task);
void drawFly(void *task);

void createMoths();
void createFireflies();
void createBats();
void createMosquitoes();

FlyingSprite *createMoth(const Vec4 *target);
FlyingSprite *createFirefly(const Vec4 *target);
FlyingSprite *createBat(const Vec4 *target);
FlyingSprite *createMosquito(const Vec4 *target);
FireflyGlow *createFireflyGlow(const Vec4 *target);

void updateMoth(void *task);
void updateFirefly(void *task);
void updateFireflyGlow(void *task);
void updateBat(void *task);
void updateMosquito(void *task);

void drawMoth(void *task);
void drawFirefly(void *task);
void drawFireflyGlow(void *task);
void drawBat(void *task);
void drawMosquito(void *task);
