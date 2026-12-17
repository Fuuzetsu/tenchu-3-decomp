#pragma once

#include "attachment.h"

struct WaveRibbon : Task {
    Vec4 tip[8], inner[8];
    Vec4 velocity;
    short timer;
};

WaveRibbon *createWaveRibbon(EquipmentAttachment *item, const Vec4 *velocity);
void updateWaveRibbon(void *data);
void drawWaveRibbon(void *data);
void renderWaveRibbon(WaveRibbon *ribbon);

void weaponWaveAction(Actor *actor);
void launchWeaponWave(Actor *actor, int option);
void updateWeaponWave(void *data);
