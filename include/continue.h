#pragma once

#include "sprite.h"
#include "stage.h"

struct ContinuePrompt : Task {
    int *result;
    int unknown24, unknown28, choice, step;
    unsigned char unknown34[10];
    short unknown3e, unknown40;
    unsigned char unknown42[22];
    SpritePacket message, unknown98;
};

ContinuePrompt *startContinue(int *result);
void initContinue(void *task);
void updateContinue(void *task);
void restorePlayer(Actor *player);
void setPlayerControlLock(int locked);

extern unsigned stageEffectFlags;
