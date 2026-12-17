#pragma once

#include "stage.h"

extern AttackWindow em02Type52Windows[], em02Type53Windows[];
extern AttackWindow em04Type98Windows[], em04Type99Windows[];
extern AttackWindow em03Windows[], em28Windows[];
extern AttackWindow em10First, em10Second, em23First, em23Second;

void chooseEm02Type52Combo(Actor *actor);
void chooseEm02Type53Combo(Actor *actor);
void chooseEm04Type98Combo(Actor *actor);
void chooseEm04Type99Combo(Actor *actor);
void chooseEm10Combo(Actor *actor);
void chooseEm23Combo(Actor *actor);
void chooseEm03Combo(Actor *actor);
void chooseEm28Combo(Actor *actor);
void chooseEm07Combo(Actor *actor);
void chooseEm29Combo(Actor *actor);

void chooseEm02Block(Actor *actor);
void chooseEm05Block(Actor *actor);
void chooseEm10Block(Actor *actor);
void chooseEm11Block(Actor *actor);
void chooseEm18Block(Actor *actor);
void chooseEm23Block(Actor *actor);
void chooseEm00Block(Actor *actor);

void em03Combo(Actor *actor);
void em10Combo(Actor *actor);
void em23GuardCombo(Actor *actor);

void advanceGuardWallJump(Actor *actor, int animation);
void guardWallJump(Actor *actor);
void em02Special(Actor *actor);
