#include "effect_playback.h"
#include "linkage.h"

DATA_SECTION PackedItem packedItems[32] = {};
DATA_SECTION RotatedItem rotatedItems[32] = {};
DATA_SECTION ShortEffect shortEffects[32] = {};
DATA_SECTION LongEffect longEffects[32] = {};
DATA_SECTION int packedItemCount = 0;
DATA_SECTION int rotatedItemCount = 0;
DATA_SECTION int shortEffectCount = 0;
DATA_SECTION int longEffectCount = 0;

void clearRecordedEffects()
{
    int i;
    for (i = 0; i < 32; ++i)
        rotatedItems[i].model = 0xffff;
    for (i = 0; i < 32; ++i)
        packedItems[i].model = 0xffff;
    for (i = 0; i < 32; ++i)
        longEffects[i].type = 0xff;
    for (i = 0; i < 32; ++i)
        shortEffects[i].type = 0xff;
    rotatedItemCount = 0;
    packedItemCount = 0;
    longEffectCount = 0;
    shortEffectCount = 0;
}

RotatedItem *freeRotatedItem()
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (rotatedItems[i].model == 0xffff)
            return &rotatedItems[i];
    }
    return 0;
}

PackedItem *freePackedItem()
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (packedItems[i].model == 0xffff)
            return &packedItems[i];
    }
    return 0;
}

LongEffect *freeLongEffect()
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (longEffects[i].type == 0xff)
            return &longEffects[i];
    }
    return 0;
}

ShortEffect *freeShortEffect()
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (shortEffects[i].type == 0xff)
            return &shortEffects[i];
    }
    return 0;
}

void recordEffect(const LongEffect *effect, int extended)
{
    if (extended == 1) {
        LongEffect *full = freeLongEffect();
        if (full) {
            full->type = effect->type;
            full->option = effect->option;
            full->value[0] = effect->value[0];
            full->value[1] = effect->value[1];
            full->value[2] = effect->value[2];
            full->value[3] = effect->value[3];
            full->value[4] = effect->value[4];
            full->value[5] = effect->value[5];
            full->value[6] = effect->value[6];
            ++longEffectCount;
        }
    } else {
        ShortEffect *brief = freeShortEffect();
        if (brief) {
            brief->type = effect->type;
            brief->option = effect->option;
            brief->value[0] = effect->value[0];
            brief->value[1] = effect->value[1];
            brief->value[2] = effect->value[2];
            ++shortEffectCount;
        }
    }
}

void unpackEffectPosition(Vec4 *out, const short *position)
{
    out->x = position[0];
    out->y = position[1];
    out->z = position[2];
    out->w = 1;
}

void packEffectPosition(short *out, const Vec4 *position)
{
    out[0] = (short)position->x;
    out[1] = (short)position->y;
    out[2] = (short)position->z;
}
