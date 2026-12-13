#pragma once

#include "stage.h"

Task *createDeathEffect(Vec4 *position);
Task *startBurning(ModelLighting *model);
Task *createBlowEffect(Vec4 *position, ModelLighting *model);
Task *createWireEffect(Vec4 *position, Vec4 *rotation, ModelLighting *model);
void createItemLight(Vec4 *position);
Task *createCharge(int player);
Task *createGEffect(int count, Vec4 *position, Vec4 *color, Vec4 *second);
Task *createGuardCancel(ActorAttachment *attachment, ModelLighting *model, short joint, int option);
Task *createSpecialDamage(ModelLighting *model, short scale, short duration);

void createExplosion(Vec4 *position);
Task *createFuse(ModelLighting *owner, Vec4 *position);
void createSmokeBall(ModelLighting *owner, Vec4 *position);
Task *createSinm(Vec4 *position);
Task *attachSinm(Vec4 *position, ModelLighting *model, int duration, Task **linked);
void createFireBurst(Vec4 *position);
Task *createKaryu(Vec4 *position);
Task *createSpout(Vec4 *position, float size, unsigned first, unsigned second);
Task *createPuppet(ModelLighting *model, float *health, short mode);
Task *createHandle(Vec4 *position);

Task *createWrathOfHeaven(ModelLighting *model, short mode, int option);
Task *createRfsDash(ModelLighting *model);
Task *createRfsCharge(ModelLighting *model);
Task *createRfsPrayer(ModelLighting *model, int *action);
Task *createAfsPrayer(ModelLighting *model, int *action);
Task *createHadou(Vec4 *position);
void createMcGunEffect(Vec4 *position, Vec4 *direction, int option);

void createGunFire(ModelLighting *model, Vec4 *direction);
Task *createNakSpark(ModelLighting *model);
void createGunHit(Vec4 *position);
Task *createOfuda(Vec4 *position, Vec4 *direction, short mode);
Task *createKimTo(ModelLighting *model);
Task *createKWarp(ModelLighting *model);
Task *createMagicGuard(ModelLighting *model, Vec4 *position, float size);
Task *createPoison(ModelLighting *model, int duration);
Task *createRock(Vec4 *position);
Task *createArmSpark(ModelLighting *source, ModelLighting *target);
Task *createEnchant(Vec4 *position);
Task *endEnchant(Vec4 *position);
void createKekkai(Vec4 *position, short duration);
