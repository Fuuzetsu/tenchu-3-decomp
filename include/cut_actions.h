#pragma once

#include "cut_effects.h"
#include "cut_explosion.h"
#include "portal.h"
#include "stage.h"
#include "water_pillar.h"

extern Task *lastLifeEffect;
Task *createLifeEffect(const Vec4 *position);
void setLifeMode(Task *effect, short mode);
Task *createMysticEffect(const Vec4 *position, int mode);
Task *createHyaBlood(const Vec4 *position);
Task *createHyaDrops(const Vec4 *position);
Task *createCutFlash(const Vec4 *position, int duration);
void createAppearGroup(short cut);
Task *createShimmer(const Vec4 *direction);
void scatterFireBursts(const Vec4 *position);
void startCutSphere();
Task *createPulse();
int stage16CutAction();

Task *createIzuThunder(const Vec4 *position);
Task *createCutWind(const Vec4 *direction, short cut);
Task *createRingDust(const Vec4 *position, float height, int mode);

Task *createCutEnergy(short cut);
Task *createCutShot();
Task *createCutWave(const Vec4 *position);
Task *createEyeFlare(const Vec4 *position);
Task *createCutDust();
void createEnding00aLensFlare();
void createEnding00bLensFlare();
void createEnding01aLensFlare();
void createEnding01bLensFlare();
Task *createCutSpark(const Vec4 *position);
Task *createWindCocoon();
Task *createDischarge();
void createRubbleGroup();

void createStage26FallWater();
