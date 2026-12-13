#pragma once

#include "cut_effects.h"
#include "stage.h"

struct CutExplosion : Task {
    Vec4 position, extent;
};

struct Portal : Task {
    Vec4 position;
    float heading;
    unsigned char unknown34[0xa0];
    unsigned color;
    short visible;
};

extern Portal *stagePortal;
extern Task *stage26Waterfall;
extern Task *lastLifeEffect;
Task *createLifeEffect(const Vec4 *position);
void setLifeMode(Task *effect, short mode);
Task *createMysticEffect(const Vec4 *position, int mode);
Task *createHyaBlood(const Vec4 *position);
Task *createHyaDrops(const Vec4 *position);
Task *createCutFlash(const Vec4 *position, int duration);
void createAppearGroup(short cut);
CutExplosion *createCutExplosion(const Vec4 *position, short delay);
Task *createShimmer(const Vec4 *direction);
void scatterFireBursts(const Vec4 *position);
void startCutSphere();
Task *createPulse();
int stage16CutAction();

Portal *createPortal(const Vec4 *position, float heading);
Task *createPortalTrail(const Vec4 *from, const Vec4 *to, short cut);
Task *changePortalColor(int mode);
Task *releasePortalEffect();
Task *createIzuThunder(const Vec4 *position);
Task *createCutWind(const Vec4 *direction, short cut);
Task *createRingDust(const Vec4 *position, float radius, int mode);

Task *createCutEnergy(short cut);
Task *createCutShot();
Task *createCutWave(const Vec4 *position);
Task *createEyeFlare(const Vec4 *position);
Task *createCutDust();
Task *createEnding00aLensFlare();
Task *createEnding00bLensFlare();
Task *createEnding01aLensFlare();
Task *createEnding01bLensFlare();
Task *createCutSpark(const Vec4 *position);
Task *createWindCocoon();
Task *createDischarge();
void createRubbleGroup();

Task *createStage26Waterfall();
Task *createWaterfallSpray();
Task *attachWaterfallSpray(ModelLighting *model);
Task *createStage26RiverFlash();
Task *startStage26Spray(ModelLighting *model, int cut);
Task *startStage26Fall(ModelLighting *model, int cut);
Task *createStage26FallWater();
Task *createWaterPillar(const Vec4 *position);
