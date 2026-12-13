#pragma once

#include "replay_effects.h"

struct DeathEffect : Task {
    Vec4 position;
    Vec4 center[5], corners[5][4], normal[5];
    float radius[5], growth[5];
    short tile[5];
    unsigned char alpha;
    short expanding, phase, life;
};

int bloodEffectMode();
void startDeathEffect(Vec4 *position);
void updateDeathEffect(void *task);
int showGroundMarks();
void drawDeathEffect(void *task);
void renderDeathEffect(DeathEffect *effect);
