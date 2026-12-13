#pragma once

#include "stage.h"

struct PackedItem {
    unsigned short model;
    short position[3];
};

struct RotatedItem {
    unsigned short model;
    short position[3], rotation[4];
};

struct ShortEffect {
    unsigned char type, option;
    short value[3];
};

struct LongEffect {
    unsigned char type, option;
    short value[7];
};

extern PackedItem packedItems[32];
extern RotatedItem rotatedItems[32];
extern ShortEffect shortEffects[32];
extern LongEffect longEffects[32];
extern int packedItemCount, rotatedItemCount, shortEffectCount, longEffectCount;

void clearRecordedEffects();
RotatedItem *freeRotatedItem();
PackedItem *freePackedItem();
LongEffect *freeLongEffect();
ShortEffect *freeShortEffect();
void recordEffect(const LongEffect *effect, int extended);
void packEffectPosition(short *out, const Vec4 *position);
void unpackEffectPosition(Vec4 *out, const short *position);
