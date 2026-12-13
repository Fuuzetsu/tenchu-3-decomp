#pragma once

#include "stage.h"

typedef void (*CutCommand)(Actor *actor, Vec4 *value, unsigned short joint, int type);
extern CutCommand stageCutCommands[28];

struct Enchantment;
extern Enchantment *cutEnchantment;

Task *createMothFlash(ModelLighting *model, short joint);
void sprayJointWater(ModelLighting *model, short joint, short kind);
Task *createRBall(ModelLighting *model, short joint, short mode);
void hideStagePortal();
Task *createHeadFlame(ModelLighting *model, short joint);
Enchantment *createEnchantment(ModelLighting *model, short joint);
void changeEnchantment(Enchantment *effect, short mode);
Task *endEnchantment(ModelLighting *model, short joint);
Task *createDarkAura(ModelLighting *model, short duration);
Task *createCurse(ActorAttachment *item);
